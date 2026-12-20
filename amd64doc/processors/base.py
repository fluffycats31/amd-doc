import os
import tempfile

from ..doc import *
from ..options import DocProcessorOptionsStack


class DocIndent(object):
    def __init__(self, ctx: DocProcessorOptionsStack):
        self.ctx = ctx

        self.indent = 0
        self.indent_next = self.ctx.indent
        self.indent_stack = []

    def __enter__(self):
        self.indent += self.indent_next

        self.indent_stack.append(self.indent_next)
        self.indent_next = self.ctx.indent

    def __exit__(self, type, value, traceback):
        self.indent -= self.indent_stack.pop()

    def __str__(self):
        return ' ' * self.indent

    def __call__(self, text, indent_only=True):
        indent = ' ' * (self.indent - text) \
                 if len(text) < self.indent \
                 else ' '

        return indent if indent_only else f'{text}{indent}'


class DocProcessor(object):
    def __init__(self):
        self.opt = DocProcessorOptionsStack()
        self.indent = DocIndent(self.opt)
        self.last_new_line_count = 0

    def run(self, doc_list: List[DocBase]) -> None:
        from contextlib import redirect_stdout

        output_filename = self.opt.output_filename
        output_dir = os.path.dirname(output_filename) or '.'

        if output_dir != '.':
            os.makedirs(output_dir, exist_ok=True)

        fd, temp_filename = tempfile.mkstemp(dir=output_dir, prefix='.tmp-', suffix='.h')
        try:
            with os.fdopen(fd, 'w', encoding='utf-8', newline='\n') as f:
                with redirect_stdout(f):
                    print(self.opt.output_prepend)
                    self.process(doc_list)
                    print(self.opt.output_append)
            os.replace(temp_filename, output_filename)
        except BaseException:
            try:
                os.unlink(temp_filename)
            except OSError:
                pass
            raise

    def print(self, text: str) -> None:
        if text:
            for line in text.splitlines():
                if line:
                    if line.startswith('#') and self.opt.definition_no_indent and self.indent.indent > 0:
                        keyword = re.match(r'(#\w*)\s*(.*)', line).group(1)
                        line = re.sub(r'(#\w*)\s*(.*)', rf'\1{self.indent(keyword)}\2', line)
                        print(f'{self._fix_text(line)}')
                    else:
                        print(f'{self.indent}{self._fix_text(line)}')

                    self.last_new_line_count = 0
                else:
                    #
                    # Empty line? Just print new line.
                    #
                    print()
                    self.last_new_line_count += 1
        else:
            #
            # Empty text? Just print new line.
            #
            print()
            self.last_new_line_count += 1

    def process(self, doc_list: List[DocBase]) -> None:
        for doc in doc_list:
            assert doc.type in [ DOC_GROUP, DOC_DEFINITION, DOC_ENUM, DOC_STRUCT, DOC_BITFIELD, DOC_INSTRUCTION ]
            getattr(self, f'process_{doc.type}')(doc)

    def process_group(self, doc: DocGroup) -> None:
        pass

    def process_definition(self, doc: DocDefinition) -> None:
        pass

    def process_enum(self, doc: DocEnum) -> None:
        pass

    def process_enum_field(self, doc: DocEnumField) -> None:
        pass

    def process_struct(self, doc: DocStruct) -> None:
        pass

    def process_struct_field(self, doc: DocStructField) -> None:
        pass

    def process_bitfield(self, doc: DocBitfield) -> None:
        pass

    def process_bitfield_field(self, doc: DocBitfieldField) -> None:
        pass

    def process_instruction(self, doc: DocInstruction) -> None:
        pass

    @staticmethod
    def _fix_text(text: str) -> str:
        text = text.replace('“', '"')
        text = text.replace('”', '"')
        text = text.replace('—', '-')
        text = text.replace('–', '-')
        text = text.replace('®', '(R)')
        text = text.replace('’', '\'')
        text = text.replace('•', '*')
        text = text.replace('∙', '*')
        text = text.replace('·', '*')
        text = text.replace('▪', '*')
        text = text.replace('■', '*')
        text = text.replace('≥', '>=')
        text = text.replace('≤', '<=')
        text = text.replace('\uf0a3', '<=')
        text = text.replace('²', '2')
        text = text.replace('³', '3')
        text = text.replace('¹', '1')
        text = text.replace('™', '(TM)')
        text = text.replace('←', '<-')
        text = text.replace('→', '->')
        text = text.replace('↔', '<->')
        text = text.replace('⇐', '<=')
        text = text.replace('⇒', '=>')
        text = text.replace('↑', '^')
        text = text.replace('↓', 'v')
        text = text.replace('∗', '*')
        text = text.replace('\u00a0', ' ')

        return text
