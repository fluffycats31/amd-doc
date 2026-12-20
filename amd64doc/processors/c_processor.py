import re
from typing import Union, Tuple

from .base import DocProcessor

from ..doc import DocBase, DocGroup, DocDefinition, DocEnum, DocEnumField,\
    DocBitfield, DocBitfieldField, DocStruct, DocStructField, DocInstruction
from ..doc import DOC_DEFINITION, DOC_STRUCT, DOC_BITFIELD, DOC_STRUCT_FIELD, DOC_ENUM_FIELD
from ..text import DocText

# C, C23, and C++ keywords plus alternative tokens. A generated field, enum
# constant, or typedef whose snake_case form matches one of these would not
# compile; append '_' to escape it.
C_KEYWORDS = frozenset({
    'alignas', 'alignof', 'and', 'and_eq', 'asm', 'atomic_cancel',
    'atomic_commit', 'atomic_noexcept', 'auto', 'bitand', 'bitor', 'bool',
    'break', 'case', 'catch', 'char', 'char8_t', 'char16_t', 'char32_t',
    'class', 'co_await', 'co_return', 'co_yield', 'compl', 'concept', 'const',
    'consteval', 'constexpr', 'constinit', 'const_cast', 'continue',
    'decltype', 'default', 'delete', 'do', 'double', 'dynamic_cast', 'else',
    'enum', 'explicit', 'export', 'extern', 'false', 'float', 'for', 'friend',
    'goto', 'if', 'inline', 'int', 'long', 'mutable', 'namespace', 'new',
    'noexcept', 'not', 'not_eq', 'nullptr', 'operator', 'or', 'or_eq',
    'private', 'protected', 'public', 'reflexpr', 'register',
    'reinterpret_cast', 'requires', 'return', 'short', 'signed', 'sizeof',
    'static', 'static_assert', 'static_cast', 'struct', 'switch', 'synchronized',
    'template', 'this', 'thread_local', 'throw', 'true', 'try', 'typedef',
    'typeid', 'typename', 'typeof', 'typeof_unqual', 'union', 'unsigned',
    'using', 'virtual', 'void', 'volatile', 'wchar_t', 'while', 'xor', 'xor_eq',
    '_Alignas', '_Alignof', '_Atomic', '_BitInt', '_Bool', '_Complex',
    '_Decimal32', '_Decimal64', '_Decimal128', '_Generic', '_Imaginary',
    '_Noreturn', '_Static_assert', '_Thread_local',
})


class DocCProcessor(DocProcessor):
    def __init__(self):
        super().__init__()

        #
        # Nesting level of union/struct typedefs.
        #
        self._typedef_nesting = 0

        #
        # Global-name collision tracking for generated C identifiers and macros.
        #
        self._macro_names = set()
        self._reserved_c_names = set()
        self._prefixed_enum_fields = set()
        self._type_refs = {}
        self._ambiguous_type_refs = set()
        self._resolved_type_refs = {}
        self._doc_order = {}

    def run(self, doc_list) -> None:
        self._macro_names = set()
        self._reserved_c_names = set()
        self._prefixed_enum_fields = set()
        self._type_refs = {}
        self._ambiguous_type_refs = set()
        self._resolved_type_refs = {}
        self._doc_order = {}
        self._prepare_names(doc_list)
        super().run(doc_list)

    @staticmethod
    def _walk_docs(doc_list):
        for doc in doc_list:
            yield doc
            fields = getattr(doc, 'fields', None)
            if fields:
                yield from DocCProcessor._walk_docs(fields)

    def _prepare_names(self, doc_list) -> None:
        docs = list(self._walk_docs(doc_list))
        self._doc_order = {id(doc): index for index, doc in enumerate(docs)}

        #
        # Collect typedef names first: enums, structs, and bitfields not
        # nested inside a struct are emitted as file-scope typedefs.
        #
        for doc in docs:
            if isinstance(doc, (DocEnum, DocStruct, DocBitfield)):
                if isinstance(doc.parent, DocStruct):
                    continue
                emitted_name = self.make_name(doc)
                self._reserved_c_names.add(emitted_name)

                if isinstance(doc, (DocStruct, DocBitfield)):
                    self._register_type_ref_target(doc, emitted_name)

        #
        # Validate every struct layout and resolve struct fields that embed a
        # named struct/bitfield type. Referenced types must have a matching
        # declared bit size and be emitted before the containing struct.
        #
        self._validate_struct_layouts(docs)
        self._resolve_type_refs(docs)

        #
        # Collect enum constants. C enum constants share the ordinary
        # identifier namespace with typedefs and each other, so prefix
        # colliding constants with their enum name.
        #
        if not self.opt.enum_as_define:
            for doc in docs:
                if isinstance(doc, DocEnumField):
                    name = self.make_name(doc)
                    if name in self._reserved_c_names:
                        self._prefixed_enum_fields.add(id(doc))
                        name = self.make_name(doc)
                    self._reserved_c_names.add(name)

        #
        # Seed macro names with all definitions (including enum fields when
        # enums are emitted as defines) so bitfield macros avoid collisions.
        #
        for doc in docs:
            if isinstance(doc, DocDefinition):
                self._macro_names.add(
                    self.make_name(doc, override_name_letter_case=self.opt.definition_name_letter_case)
                )
            elif isinstance(doc, DocEnumField) and self.opt.enum_as_define:
                self._macro_names.add(
                    self.make_name(doc, override_name_letter_case=self.opt.definition_name_letter_case)
                )

    def _register_type_ref_target(self, doc, emitted_name: str) -> None:
        keys = [
            doc._doc.get('name'),
            doc._doc.get('short_name'),
            doc._doc.get('long_name'),
            doc.short_name_original_standalone,
            doc.long_name_original_standalone,
            emitted_name,
        ]
        for key in keys:
            if not isinstance(key, str) or not key:
                continue
            if key in self._ambiguous_type_refs:
                continue
            existing = self._type_refs.get(key)
            if existing is None:
                self._type_refs[key] = (doc, emitted_name)
            elif existing[0] is not doc:
                del self._type_refs[key]
                self._ambiguous_type_refs.add(key)

    def _validate_struct_layouts(self, docs) -> None:
        for doc in docs:
            if not isinstance(doc, DocStruct):
                continue

            total_size = 0
            for field in doc.fields:
                if isinstance(field, DocStructField):
                    total_size += field.size
                elif isinstance(field, (DocStruct, DocBitfield)):
                    field_size = getattr(field, 'size', None)
                    if not isinstance(field_size, int) or field_size <= 0:
                        raise Exception(
                            f'Struct "{doc.short_name_raw_original}" in "{doc.path}" '
                            f'has a nested field without a valid bit size'
                        )
                    total_size += field_size
                else:
                    raise Exception(
                        f'Struct "{doc.short_name_raw_original}" in "{doc.path}" '
                        f'contains unsupported field type "{field.type}"'
                    )

            declared_size = doc.size
            if declared_size <= 0 or total_size != declared_size:
                raise Exception(
                    f'Struct "{doc.short_name_raw_original}" in "{doc.path}" size mismatch: '
                    f'declared {declared_size} bits, fields total {total_size} bits'
                )

    def _resolve_type_refs(self, docs) -> None:
        for doc in docs:
            if not isinstance(doc, DocStructField):
                continue
            type_ref = doc.type_ref
            if not type_ref:
                continue

            target = self._type_refs.get(type_ref)
            if target is None:
                if type_ref in self._ambiguous_type_refs:
                    raise Exception(
                        f'Ambiguous type_ref "{type_ref}" on field '
                        f'"{doc.short_name_raw_original}" in "{doc.path}"'
                    )
                raise Exception(
                    f'Unknown type_ref "{type_ref}" on field "{doc.short_name_raw_original}" '
                    f'in "{doc.path}"'
                )

            target_doc, target_name = target
            if target_doc is doc.parent:
                raise Exception(
                    f'type_ref "{type_ref}" on field "{doc.short_name_raw_original}" '
                    f'in "{doc.path}" cannot reference its containing struct'
                )

            target_order = self._doc_order.get(id(target_doc))
            parent_order = self._doc_order.get(id(doc.parent))
            if target_order is not None and parent_order is not None and target_order >= parent_order:
                raise Exception(
                    f'type_ref "{type_ref}" on field "{doc.short_name_raw_original}" '
                    f'in "{doc.path}" must be declared before the containing struct'
                )

            field_size = doc.size
            target_size = getattr(target_doc, 'size', None)
            if not isinstance(target_size, int) or target_size <= 0:
                raise Exception(
                    f'type_ref "{type_ref}" on field "{doc.short_name_raw_original}" '
                    f'in "{doc.path}" references a type without a valid bit size'
                )
            if field_size != target_size:
                raise Exception(
                    f'type_ref "{type_ref}" size mismatch on field "{doc.short_name_raw_original}" '
                    f'in "{doc.path}": field declares {field_size} bits, '
                    f'referenced type declares {target_size} bits'
                )

            self._resolved_type_refs[id(doc)] = target_name

    def _unique_macro_name(self, name: str, getter: bool=False) -> str:
        collision = name in self._macro_names
        if not getter and name in self._reserved_c_names:
            collision = True
        if not collision:
            self._macro_names.add(name)
            return name

        base = f'{name}_GET' if getter else f'{name}_ALT'
        candidate = base
        index = 2
        while candidate in self._macro_names or (
            not getter and candidate in self._reserved_c_names
        ):
            candidate = f'{base}_{index}'
            index += 1
        self._macro_names.add(candidate)
        return candidate

    def _emit_define(self, name: str, value, align: int, disambiguate: bool=True) -> None:
        if disambiguate:
            name = self._unique_macro_name(name)
        else:
            self._macro_names.add(name)
        self.print(f'#define {name:<{align}} {value}')

    def process_group(self, doc: DocGroup) -> None:
        # The instruction catalog is YAML-only; it has no C declarations.
        if doc.fields and all(isinstance(field, DocInstruction) for field in doc.fields):
            return

        if self.opt.group_comments and doc.long_description or self.opt.group_defgroup:
            self.print(f'/**')
            self.print_details(doc)

            if self.opt.group_defgroup:
                self.print(f' * @{{')
            self.print(f' */')

        self.process(doc.fields)

        if self.opt.group_defgroup:
            self.print(f'/**')
            self.print(f' * @}}')
            self.print(f' */')

        self.print(f'')

    def process_definition(self, doc: DocDefinition) -> None:
        #
        # We need to set "override_name_letter_case" explicitly,
        # because this method is also shared for DocEnumField.
        #
        name = self.make_name(doc, override_name_letter_case=self.opt.definition_name_letter_case)

        if self.opt.definition_comments and doc.long_description:
            #
            # Do not print empty line for the first element.
            #
            if not self._is_first_sibling(doc):
                self.print(f'')
            self.print(f'/**')
            self.print_details(doc)
            self.print(f' */')

        align = self.opt.align if self.opt.definition_no_indent else \
                self.align_indent_adjusted

        value = self._format_definition_value(doc.value)

        self._emit_define(name, value, align, disambiguate=False)

        self.process(doc.fields)

    def process_enum(self, doc: DocEnum) -> None:
        if self.opt.enum_as_define:
            group_open = False

            if self.opt.enum_comments and doc.long_description:
                self.print(f'/**')
                self.print_details(doc)

                #
                # Create defgroup for this group of definitions (enum).
                #
                if self.opt.group_defgroup:
                    self.print(f' * @{{')
                    group_open = True
                self.print(f' */')

            for field in doc.fields:
                assert field.type in [ DOC_DEFINITION, DOC_ENUM_FIELD ]
                definition_field: DocDefinition = field

                #
                # DocDefinition and DocEnumField has the same interface,
                # so it can be hacked this way.
                #
                self.process_definition(definition_field)

            if group_open:
                self.print(f'/**')
                self.print(f' * @}}')
                self.print(f' */')
        else:
            self._typedef_nesting += 1

            if self.opt.enum_comments and doc.long_description:
                self.print(f'/**')
                self.print_details(doc, treat_description_as_short=True)
                self.print(f' */')

            optional_curly_brace = ' {' if not self.opt.brace_on_next_line else ''
            optional_typedef = 'typedef ' if self._typedef_nesting == 1 else ''
            optional_name_end = f' {self.make_name(doc)}'

            self.print(f'{optional_typedef}enum{optional_curly_brace}')
            if self.opt.brace_on_next_line:
                self.print(f'{{')

            with self.indent:
                for field in doc.fields:
                    assert field.type in [ DOC_DEFINITION, DOC_ENUM_FIELD ]
                    getattr(self, f'process_{field.type}')(field)

            if self._typedef_nesting == 1:
                self.print(f'}}{optional_name_end};')
            else:
                name = self.make_name(
                    doc,
                    standalone=True,
                    override_name_letter_case=self.opt.enum_field_name_letter_case
                )
                self.print(f'}} {name};')

            self._typedef_nesting -= 1

        self.print(f'')

    def process_enum_field(self, doc: DocEnumField) -> None:
        name = self.make_name(doc)

        if self.opt.enum_field_comments and doc.long_description:
            #
            # Do not print empty line for the first element.
            #
            if not self._is_first_sibling(doc):
                self.print(f'')
            self.print(f'/**')
            self.print_details(doc)
            self.print(f' */')

        value = self._format_definition_value(doc.value)

        self.print(f'{name:<{self.opt.align}} = {value},')

        self.process(doc.fields)

    def process_struct(self, doc: DocStruct) -> None:
        self._typedef_nesting += 1

        if self.opt.struct_comments and doc.long_description:
            self.print(f'/**')
            self.print_details(doc, treat_description_as_short=True)
            self.print(f' */')

        if doc.tag == 'Packed':
            self.print(f'#pragma pack(push, 1)')

        has_name = doc.short_name or doc.long_name
        optional_curly_brace = ' {' if not self.opt.brace_on_next_line else ''
        optional_typedef = 'typedef ' if self._typedef_nesting == 1 else ''
        optional_name_end = f' {self.make_name(doc)}'

        self.print(f'{optional_typedef}struct{optional_curly_brace}')
        if self.opt.brace_on_next_line:
            self.print(f'{{')

        with self.indent:
            for field in doc.fields:
                assert field.type in [ DOC_STRUCT, DOC_BITFIELD, DOC_STRUCT_FIELD ]

                if isinstance(field, DocBitfield) and not self.opt.bitfield_create_struct:
                    self.print(f'{self.make_size_type(field.size)[0]} {self.make_name(field, standalone=True)};')
                else:
                    getattr(self, f'process_{field.type}')(field)

        if self._typedef_nesting == 1:
            assert has_name
            self.print(f'}}{optional_name_end};')
        else:
            if has_name:
                name = self.make_name(
                    doc,
                    standalone=True,
                    override_name_letter_case=self.opt.struct_field_name_letter_case
                )
                self.print(f'}} {name};')
            else:
                self.print(f'}};')

        if doc.tag == 'Packed':
            self.print(f'#pragma pack(pop)')

        self.print(f'')

        self._typedef_nesting -= 1

    def process_struct_field(self, doc: DocStructField) -> None:
        if self.opt.struct_field_comments and doc.long_description:
            #
            # Do not print empty line for the first element.
            #
            if next(iter(doc.parent.fields)) != doc:
                self.print(f'')
            self.print(f'/**')
            self.print_details(doc)
            self.print(f' */')

        if doc.type_ref:
            type_name = self._resolved_type_refs.get(id(doc))
            if type_name is None:
                raise Exception(
                    f'Unresolved type_ref "{doc.type_ref}" on field '
                    f'"{doc.short_name_raw_original}" in "{doc.path}"'
                )
            self.print(f'{type_name} {self.make_name(doc)};')
        else:
            size_type, size_type_array = self.make_size_type(doc.size)
            self.print(f'{size_type} {self.make_name(doc)}{size_type_array};')

        if doc.fields:
            self.print(f'')
            self.process(doc.fields)

    def process_bitfield(self, doc: DocBitfield) -> None:
        if self.opt.bitfield_create_struct:
            fields = self._sorted_bitfield_fields(doc)
            self._validate_bitfield(doc, fields)

            has_name = bool(doc.short_name or doc.long_name)
            split = self._bitfield_split_enabled(doc, has_name)
            if split:
                self._validate_bitfield_split_names(doc, fields)

            self._typedef_nesting += 1

            if self.opt.bitfield_comments and doc.long_description:
                self.print(f'/**')
                self.print_details(doc, treat_description_as_short=True)
                self.print(f' */')

            optional_curly_brace = ' {' if not self.opt.brace_on_next_line else ''
            optional_typedef = 'typedef ' if self._typedef_nesting == 1 else ''
            optional_name_end = f' {self.make_name(doc)}' if has_name else ''

            #
            # Bitfields at root level MUST have name.
            #
            if self._typedef_nesting == 1:
                assert has_name

            #
            # Create union (only for named bitfields).
            #
            if has_name:
                self.print(f'{optional_typedef}union{optional_curly_brace}')
                if self.opt.brace_on_next_line:
                    self.print(f'{{')
            else:
                #
                # If the bitfield is unnamed, do not double-indent the struct.
                #
                self.indent.indent_next = 0

            with self.indent:
                self.print(f'struct{optional_curly_brace}')
                if self.opt.brace_on_next_line:
                    self.print(f'{{')

                with self.indent:
                    self._print_bitfield_struct_fields(
                        doc, fields,
                        view_size=doc.size,
                        bit_offset=0,
                        type_size=doc.size,
                        emit_comments=True,
                        emit_defines=True,
                    )

                self.print(f'}};')

                if split:
                    self.print(f'')
                    self._print_bitfield_split_views(doc, fields)

                #
                # Print "Flags" member (only for named bitfields).
                #
                if has_name:
                    self.print(f'')
                    self.print(f'{self.make_size_type(doc.size)[0]} {self.opt.bitfield_field_flags_name};')

            #
            # End of the union (only for named bitfields).
            #
            if has_name:
                if self._typedef_nesting == 1:
                    self.print(f'}}{optional_name_end};')
                else:
                    name = self.make_name(
                        doc,
                        standalone=True,
                        override_name_letter_case=self.opt.bitfield_field_name_letter_case
                    )
                    self.print(f'}} {name};')

            self._typedef_nesting -= 1
        else:
            #
            # Do not create unions; emit sorted macros only.
            #
            for field in self._sorted_bitfield_fields(doc):
                self.process_bitfield_field(field)

        self.print(f'')

    @staticmethod
    def _sorted_bitfield_fields(doc: DocBitfield):
        fields = [field for field in doc.fields if isinstance(field, DocBitfieldField)]
        fields.sort(key=lambda field: field.bit[0])
        return fields

    @staticmethod
    def _doc_display_name(doc) -> str:
        for attribute in ('short_name', 'long_name'):
            try:
                value = getattr(doc, attribute)
            except Exception:
                value = ''
            if value:
                return value
        return '<unnamed>'

    @staticmethod
    def _doc_path(doc) -> str:
        current = doc
        while current is not None:
            if 'path' in current._doc:
                return current._doc['path']
            current = current.parent
        return '<unknown>'

    @staticmethod
    def _is_first_sibling(doc) -> bool:
        if doc.parent is None or not doc.parent.fields:
            return True
        return doc.parent.fields[0] is doc

    def _validate_bitfield(self, doc: DocBitfield, fields) -> None:
        label = self._doc_display_name(doc)
        path = self._doc_path(doc)

        if doc.size not in (8, 16, 32, 64):
            raise Exception(
                f'Invalid size {doc.size} for bitfield "{label}" ({path}); '
                f'expected 8, 16, 32, or 64'
            )

        previous_field = None
        previous_label = None
        seen_names = {}

        for field in fields:
            field_label = self._doc_display_name(field)
            field_path = self._doc_path(field)
            bit_from, bit_to = field.bit

            if bit_from < 0 or bit_from >= bit_to or bit_to > doc.size:
                raise Exception(
                    f'Invalid bit range [{bit_from}:{bit_to}] for field "{field_label}" '
                    f'in bitfield "{label}" ({field_path}); bitfield size is {doc.size}'
                )

            if previous_field is not None:
                previous_from, previous_to = previous_field.bit
                if bit_from < previous_to:
                    raise Exception(
                        f'Overlapping bitfield fields "{previous_label}" [{previous_from}:{previous_to}] '
                        f'and "{field_label}" [{bit_from}:{bit_to}] '
                        f'in bitfield "{label}" ({path})'
                    )

            name = self.make_name(field)
            if name in seen_names:
                raise Exception(
                    f'Duplicate bitfield field name "{name}" for fields '
                    f'"{seen_names[name]}" and "{field_label}" '
                    f'in bitfield "{label}" ({path})'
                )
            seen_names[name] = field_label

            previous_field = field
            previous_label = field_label

    def _bitfield_split_enabled(self, doc: DocBitfield, has_name: bool) -> bool:
        explicit = doc.split_32bit
        effective = explicit if explicit is not None else self.opt.bitfield_split_32bit
        return bool(effective) and doc.size == 64 and has_name

    def _validate_bitfield_split_names(self, doc: DocBitfield, fields) -> None:
        label = self._doc_display_name(doc)
        path = self._doc_path(doc)
        low_name = self.opt.bitfield_field_32bit_low_name
        high_name = self.opt.bitfield_field_32bit_high_name
        flags_name = self.opt.bitfield_field_flags_name

        if low_name == high_name:
            raise Exception(
                f'Bitfield "{label}" ({path}): low and high 32-bit member names '
                f'must be distinct (both are "{low_name}")'
            )

        emitted_names = {self.make_name(field) for field in fields}

        #
        # Account for generated Reserved fields in the full 64-bit view.
        #
        position = 0
        reserved_count = 0
        last_bit_to = 0
        for field in fields:
            bit_from, bit_to = field.bit
            if bit_from > position:
                reserved_count += 1
                emitted_names.add(
                    f'{self.opt.bitfield_field_reserved_prefix}{reserved_count}'
                )
            position = bit_to
            last_bit_to = bit_to
        if last_bit_to < doc.size and self.opt.bitfield_field_fill_with_reserved:
            reserved_count += 1
            emitted_names.add(
                f'{self.opt.bitfield_field_reserved_prefix}{reserved_count}'
            )

        for option_name, name in (('low', low_name), ('high', high_name)):
            if name == flags_name:
                raise Exception(
                    f'Bitfield "{label}" ({path}): 32-bit {option_name} member name '
                    f'"{name}" collides with flags member name "{flags_name}"'
                )
            if name in emitted_names:
                raise Exception(
                    f'Bitfield "{label}" ({path}): 32-bit {option_name} member name '
                    f'"{name}" collides with a bitfield field name'
                )

    def _print_bitfield_struct_fields(self, doc: DocBitfield, fields,
                                      view_size: int, bit_offset: int,
                                      type_size: int,
                                      emit_comments: bool,
                                      emit_defines: bool) -> None:
        size_type = self.make_size_type(type_size)[0]
        view_end = bit_offset + view_size
        position = bit_offset
        reserved_count = 0
        last_bit_to = bit_offset

        for field in fields:
            bit_from, bit_to = field.bit

            if bit_from > position:
                reserved_count += 1
                bit_length = bit_from - position
                reserved_name = f'{self.opt.bitfield_field_reserved_prefix}{reserved_count}'
                self.print(
                    f'{size_type} {reserved_name:<{self.align_indent_adjusted}}: '
                    f'{bit_length};'
                )
                position = bit_from

            if bit_from < position:
                raise Exception(
                    f'Overlapping bitfield field "{self._doc_display_name(field)}" '
                    f'in bitfield "{self._doc_display_name(doc)}" ({self._doc_path(field)})'
                )

            bit_length = bit_to - position
            if emit_comments and self.opt.bitfield_field_comments and field.long_description:
                if position > 0:
                    self.print(f'')

                self.print(f'/**')
                self.print_details(field)
                self.print(f' */')

            self.print(
                f'{size_type} {self.make_name(field):<{self.align_indent_adjusted}}: '
                f'{bit_length};'
            )

            if emit_defines:
                self._emit_bitfield_field_defines(doc, field)

            if field.fields:
                self.process(field.fields)

            position = bit_to
            last_bit_to = bit_to

        #
        # Fill the remaining bits with a final "Reserved" field.
        #
        if last_bit_to < view_end and self.opt.bitfield_field_fill_with_reserved:
            reserved_count += 1
            bit_length = view_end - position
            reserved_name = f'{self.opt.bitfield_field_reserved_prefix}{reserved_count}'
            self.print(
                f'{size_type} {reserved_name:<{self.align_indent_adjusted}}: '
                f'{bit_length};'
            )

    def _print_bitfield_split_views(self, doc: DocBitfield, fields) -> None:
        optional_curly_brace = ' {' if not self.opt.brace_on_next_line else ''
        low_name = self.opt.bitfield_field_32bit_low_name
        high_name = self.opt.bitfield_field_32bit_high_name

        self.print(f'struct{optional_curly_brace}')
        if self.opt.brace_on_next_line:
            self.print(f'{{')

        with self.indent:
            for name, half_start in ((low_name, 0), (high_name, 32)):
                half_end = half_start + 32
                half_fields = [
                    field for field in fields
                    if field.bit[0] >= half_start and field.bit[1] <= half_end
                ]

                self.print(f'union{optional_curly_brace}')
                if self.opt.brace_on_next_line:
                    self.print(f'{{')

                with self.indent:
                    if half_fields:
                        self.print(f'struct{optional_curly_brace}')
                        if self.opt.brace_on_next_line:
                            self.print(f'{{')

                        with self.indent:
                            self._print_bitfield_struct_fields(
                                doc, half_fields,
                                view_size=32,
                                bit_offset=half_start,
                                type_size=32,
                                emit_comments=False,
                                emit_defines=False,
                            )

                        self.print(f'}};')

                    self.print(f'{self.make_size_type(32)[0]} {self.opt.bitfield_field_flags_name};')

                self.print(f'}} {name};')

        self.print(f'}};')

    def _emit_bitfield_field_defines(self, doc: DocBitfield,
                                     field: DocBitfieldField) -> None:
        bit_from, bit_to = field.bit
        bit_shift = bit_to - bit_from

        #
        # Print definitions only for NAMED bitfields.
        #
        if not (doc.short_name or doc.long_name):
            return

        bitfield_field_with_define_any = any([
            self.opt.bitfield_field_with_define_bit,
            self.opt.bitfield_field_with_define_flag,
            self.opt.bitfield_field_with_define_mask,
            self.opt.bitfield_field_with_define_get
        ])
        if not bitfield_field_with_define_any:
            return

        if 'name_with_suffix' in doc._doc and doc.parent is not None:
            part1 = self.make_name(
                doc.parent,
                override_name_letter_case=self.opt.definition_name_letter_case
            )
        else:
            part1 = self.make_name(
                doc,
                override_name_letter_case=self.opt.definition_name_letter_case
            )
        part2 = self.make_name(field, override_name_letter_case=self.opt.definition_name_letter_case)
        align = self.opt.align if self.opt.definition_no_indent else \
                self.align_indent_adjusted

        if self.opt.bitfield_field_with_define_bit:
            definition = f'{part1}_{part2}{self.opt.bitfield_field_with_define_bit_suffix}'
            self._emit_define(definition, bit_from, align)

        if self.opt.bitfield_field_with_define_flag:
            definition = f'{part1}_{part2}{self.opt.bitfield_field_with_define_flag_suffix}'
            self._emit_define(
                definition,
                f'0x{(((1 << bit_shift) - 1) << bit_from):02X}',
                align,
            )

        if self.opt.bitfield_field_with_define_mask:
            definition = f'{part1}_{part2}{self.opt.bitfield_field_with_define_mask_suffix}'
            self._emit_define(
                definition,
                f'0x{((1 << bit_shift) - 1):02X}',
                align,
            )

        if self.opt.bitfield_field_with_define_get:
            name = self._unique_macro_name(f'{part1}_{part2}', getter=True)
            arg = self.opt.bitfield_field_with_define_get_macro_argument_name
            definition = f'{name}({arg})'
            mask = f'0x{((1 << bit_shift) - 1):02X}'
            if bit_to > 32:
                expression = f'((({self.opt.int_type_64})({arg}) >> {bit_from}) & {mask})'
            else:
                expression = f'((({arg}) >> {bit_from}) & {mask})'
            self.print(f'#define {definition:<{align}} {expression}')

    def process_bitfield_field(self, doc: DocBitfieldField) -> None:
        if isinstance(doc.parent, DocBitfield):
            self._emit_bitfield_field_defines(doc.parent, doc)

        self.process(doc.fields)

    #                                                                                                                  #
    # ================================================================================================================ #
    #                                                                                                                  #

    def print_details(self, doc: DocBase, treat_description_as_short=False) -> None:
        print_defgroup = False
        group_title_printed = False

        #
        # Handle short/long descriptions.
        # -------------------------------
        #
        print_short_description = getattr(self.opt, f'{doc.type}_short_description') and doc.short_description
        print_long_description = getattr(self.opt, f'{doc.type}_long_description') and doc.long_description
        print_access = getattr(self.opt, f'{doc.type}_access') and doc.access
        access_suffix = f' <b>({doc.access})</b>' if print_access else ''
        access_rendered = False

        #
        # Handle group-related comments.
        # ------------------------------
        #
        if isinstance(doc, DocGroup):
            print_defgroup = self.opt.group_defgroup

            if print_defgroup and doc.short_name:
                group_id   = self.make_name(doc, long=False, raw=True)
                group_name = self.make_multiline_comment(doc.short_description, '          ')

                title_access = ''
                if doc.short_description and print_access and not access_rendered:
                    if self._description_mentions_access(doc.short_description, doc.access):
                        access_rendered = True
                    else:
                        title_access = access_suffix
                        access_rendered = True

                self.print(f' * @defgroup {group_id} \\')
                self.print(f' * {group_name}{title_access}')
                if doc.short_description:
                    group_title_printed = True

        if doc.short_description_raw == doc.long_description_raw:
            if treat_description_as_short:
                print_long_description = False
            else:
                print_short_description = False

        #
        # @defgroup already printed the short description as the group title;
        # avoid repeating an identical long description.
        #
        if group_title_printed and print_long_description:
            if doc.long_description.rstrip('.') == doc.short_description:
                print_long_description = False

        #
        # Do not print @brief when @defgroup has been printed.
        #
        if print_short_description and not print_defgroup:
            short_access = ''
            if print_access and not access_rendered:
                if self._description_mentions_access(doc.short_description, doc.access):
                    access_rendered = True
                else:
                    short_access = access_suffix
                    access_rendered = True

            short_description = self.make_multiline_comment(doc.short_description, '@brief ')
            self.print(f' * {short_description}{short_access}')

        if print_long_description:
            #
            # Delimit short_description and long_description with empty line.
            # Delimit @defgroup and long_description with empty line.
            #
            if print_short_description or print_defgroup:
                self.print(f' *')

            if isinstance(doc, DocBitfieldField) and self.opt.bitfield_field_long_description_with_bit_range:
                bit_from, bit_to = doc.bit
                bit_to -= 1

                bit = f'[Bit {bit_from}] ' if bit_from == bit_to else \
                      f'[Bits {bit_to}:{bit_from}] '

                long_description = self.make_multiline_comment(f'{bit}{doc.long_description}')
            else:
                long_description = self.make_multiline_comment(doc.long_description)

            long_access = ''
            if print_access and not access_rendered:
                if self._description_mentions_access(doc.long_description, doc.access):
                    access_rendered = True
                else:
                    long_access = access_suffix
                    access_rendered = True

            self.print(f' * {long_description}{long_access}')

        #
        # Handle detailed comments.
        # -------------------------
        #
        print_note      = getattr(self.opt, f'{doc.type}_note') and doc.note
        print_remarks   = getattr(self.opt, f'{doc.type}_remarks') and doc.remarks
        print_see       = getattr(self.opt, f'{doc.type}_see') and doc.see
        print_reference = getattr(self.opt, f'{doc.type}_reference') and doc.reference

        #
        # Delimit description (above) from details with empty line.
        #
        if any([print_note, print_remarks, print_see, print_reference]):
            self.print(f' *')

        if print_note:
            note = self.make_multiline_comment(doc.note, '@note ')
            self.print(f' * {note}')

        if print_remarks:
            remarks = self.make_multiline_comment(doc.remarks, '@remarks ')
            self.print(f' * {remarks}')

        #
        # see and reference can be either list (of strings) or string.
        #
        if print_see:
            if isinstance(doc.see, list):
                for see in doc.see:
                    self.print(f' * @see {see}')
            else:
                self.print(f' * @see {doc.see}')

        if print_reference:
            if isinstance(doc.reference, list):
                for reference in doc.reference:
                    self.print(f' * @see {reference} (reference)')
            else:
                self.print(f' * @see {doc.reference} (reference)')

    def make_name(self, doc: DocBase,
                  long: bool=None, raw: bool=False, standalone: bool=False,
                  override_name_letter_case: str=None) -> str:
        assert not (raw and standalone)  # invalid combination

        if long is None:
            long = getattr(self.opt, f'{doc.type}_prefer_long_names')

        if getattr(self.opt, f'{doc.type}_prefer_alternative_names') and doc.alternative_name_original:
            result = doc.alternative_name_original
        else:
            if raw:
                result = doc.long_name_raw_original if long else doc.short_name_raw_original
            elif standalone:
                result = doc.long_name_original_standalone if long else doc.short_name_original_standalone
            else:
                result = doc.long_name_original if long else doc.short_name_original

        if override_name_letter_case is not None:
            letter_case = override_name_letter_case
        else:
            letter_case = getattr(self.opt, f'{doc.type}_name_letter_case')

        if letter_case != 'original':
            result = DocText.convert_case(result, letter_case)
        if doc.type == 'enum_field' and id(doc) in self._prefixed_enum_fields:
            parent_name = self.make_name(doc.parent, override_name_letter_case=letter_case)
            result = f'{parent_name}_{result}'
        if result in C_KEYWORDS:
            result += '_'
        return result

    def make_size_type(self, size) -> Union[str, Tuple[str, str]]:
        try:
            if size in [ 8, 16, 32, 64 ]:
                return getattr(self.opt, f'int_type_{size}'), ''
            elif size % 8 == 0:
                size_in_bytes = size // 8
                return self.opt.int_type_8, f'[{size_in_bytes}]'
            else:
                raise Exception('Cannot represent size as type')
        except:
            import sys
            print(size, file=sys.stderr)
            raise

    @staticmethod
    def make_multiline_comment(text: str, prefix: str='', indent: int=1) -> str:
        #
        # Compute indent from the prefix (if provided).
        #
        if prefix:
            indent = len(prefix) + 1    # + 1 space ' * {...}'
                                        # ~~~~~~~~~~~~ ^ here
            text = prefix + text

        indent_text = ' ' * indent
        lines = DocText.wrap(text, 120)

        result = lines[0]

        if len(lines) > 1:
            result += f'\n'
            stripped_prefix = prefix if prefix and prefix.isspace() else ''
            continuation = []
            for line in lines[1:]:
                if stripped_prefix and line.startswith(stripped_prefix):
                    line = line[len(stripped_prefix):]
                continuation.append(f' *{indent_text}{line}')
            result += f'\n'.join(continuation)

        return result

    @staticmethod
    def _description_mentions_access(description: str, access: str) -> bool:
        if not description or not access:
            return False
        pattern = rf'\baccess:\s*{re.escape(access)}(?![A-Za-z0-9_/])'
        return re.search(pattern, description, re.IGNORECASE) is not None

    @staticmethod
    def _format_definition_value(value) -> str:
        if isinstance(value, int):
            if value < 0:
                width = 16 if -value > 0xFFFFFFFF else 8
                return f'-0x{-value:0{width}X}'
            width = 16 if value > 0xFFFFFFFF else 8
            return f'0x{value:0{width}X}'
        return f'{value}'

    @property
    def align_indent_adjusted(self) -> int:
        return max(0, self.opt.align - self.indent.indent)
