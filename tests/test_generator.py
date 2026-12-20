import os
import re
import sys
import tempfile
import unittest

import yaml

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if REPO_ROOT not in sys.path:
    sys.path.insert(0, REPO_ROOT)

from amd64doc.doc import Doc, DocDefinition
from amd64doc.options import DocProcessorOptions
from amd64doc.processors.c_processor import DocCProcessor
from amd64doc.text import DocText, DocTextCase, DocTextWrapper


def _write_yaml(root, relpath, data):
    path = os.path.join(root, relpath)
    parent = os.path.dirname(path)
    if parent:
        os.makedirs(parent, exist_ok=True)
    with open(path, 'w', encoding='utf-8') as f:
        yaml.safe_dump(data, f, sort_keys=False, allow_unicode=True)
    return path


def _run_generator(testcase, docs, options=None):
    tmp = tempfile.TemporaryDirectory()
    testcase.addCleanup(tmp.cleanup)
    root = tmp.name
    source = _write_yaml(root, 'fixture.yml', docs)
    out_path = os.path.join(root, 'generated.h')
    opts = dict(options or {})
    opts['output_filename'] = out_path
    config = _write_yaml(root, 'config.yml', opts)

    processor = DocCProcessor()
    proc_opts = DocProcessorOptions(file=config)
    with processor.opt.push(proc_opts):
        processor.run(Doc.parse(source))

    with open(out_path, encoding='utf-8') as f:
        return f.read()


def _matching_open_brace(text, close_index):
    depth = 0
    for index in range(close_index, -1, -1):
        ch = text[index]
        if ch == '}':
            depth += 1
        elif ch == '{':
            depth -= 1
            if depth == 0:
                return index
    raise AssertionError('Unbalanced closing brace')


def _matching_close_brace(text, open_index):
    depth = 0
    for index in range(open_index, len(text)):
        ch = text[index]
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
            if depth == 0:
                return index
    raise AssertionError('Unbalanced opening brace')


def _named_union_block(testcase, text, name):
    match = re.search(r'\}\s*' + re.escape(name) + r'\s*;', text)
    if match is not None:
        close_index = match.start()
        open_index = _matching_open_brace(text, close_index)
        before = text[:open_index].rstrip()
        testcase.assertTrue(
            before.endswith('union'),
            f'Brace before {name!r} is not a union opening:\n{text}',
        )
        union_keyword_index = before.rfind('union')
        return text[open_index + 1:close_index], union_keyword_index, close_index

    match = re.search(r'\bunion\s+' + re.escape(name) + r'\s*\{', text)
    testcase.assertIsNotNone(match, f'Named union {name!r} not found in:\n{text}')
    open_index = text.index('{', match.start())
    close_index = _matching_close_brace(text, open_index)
    return text[open_index + 1:close_index], match.start(), close_index


def _named_union_count(text, name):
    return (
        len(re.findall(r'\}\s*' + re.escape(name) + r'\s*;', text))
        + len(re.findall(r'\bunion\s+' + re.escape(name) + r'\s*\{', text))
    )


def _outer_struct_span(testcase, text, low_union_keyword_index, high_union_close_index):
    before = text[:low_union_keyword_index].rstrip()
    testcase.assertTrue(before.endswith('{'), f'Low union is not inside a block:\n{text}')
    outer_open_index = len(before) - 1
    before_struct = text[:outer_open_index].rstrip()
    testcase.assertTrue(
        before_struct.endswith('struct'),
        f'Split union wrapper is not an anonymous struct:\n{text}',
    )
    outer_close_index = _matching_close_brace(text, outer_open_index)
    testcase.assertGreater(outer_close_index, high_union_close_index)
    return outer_open_index, outer_close_index


def _macro_value_once(testcase, output, macro_name):
    matches = re.findall(
        r'^\s*#define\s+' + re.escape(macro_name) + r'\s+(.+?)\s*$',
        output,
        re.M,
    )
    testcase.assertEqual(
        len(matches),
        1,
        f'Expected exactly one definition of {macro_name}, found {matches!r}',
    )
    return matches[0]


def _macro_count(output, macro_name):
    return len(re.findall(
        r'^\s*#define\s+' + re.escape(macro_name) + r'(?:\s|\()',
        output,
        re.M,
    ))


def _reserved_fields(body, type_name='UINT32'):
    found = re.findall(
        re.escape(type_name) + r'\s+(Reserved\d+)\s*:\s*(\d+)\s*;',
        body,
    )
    return [(name, int(width)) for name, width in found]


def _case_docs():
    return [
        {
            'name': 'CaseGroup',
            'type': 'group',
            'short_description': 'Case group',
            'fields': [
                {
                    'name': 'CaseStruct',
                    'type': 'struct',
                    'size': 64,
                    'fields': [
                        {'name': 'BIOS', 'type': 'struct_field', 'size': 8},
                        {'name': 'ToPA', 'type': 'struct_field', 'size': 8},
                        {'name': 'x2APIC', 'type': 'struct_field', 'size': 8},
                        {'name': 'IbsFetchMaxCnt', 'type': 'struct_field', 'size': 8},
                        {'name': 'PROTECTION_ENABLE', 'type': 'struct_field', 'size': 8},
                        {'name': 'int', 'type': 'struct_field', 'size': 8},
                        {'name': 'LwpVAL', 'type': 'struct_field', 'size': 8},
                        {'name': 'LocalApicId', 'type': 'struct_field', 'size': 8},
                    ],
                },
                {
                    'name': 'CaseEnum',
                    'type': 'enum',
                    'fields': [
                        {'name': 'BIOS', 'value': 0},
                        {'name': 'ToPA', 'value': 1},
                        {'name': 'x2APIC', 'value': 2},
                        {'name': 'IbsFetchMaxCnt', 'value': 3},
                        {'name': 'int', 'value': 4},
                    ],
                },
                {
                    'name': 'CaseBitfield',
                    'type': 'bitfield',
                    'size': 32,
                    'fields': [
                        {'name': 'BIOS', 'type': 'bitfield_field', 'bit': 0},
                        {'name': 'ToPA', 'type': 'bitfield_field', 'bit': 1},
                        {'name': 'x2APIC', 'type': 'bitfield_field', 'bit': 2},
                        {'name': 'IbsFetchMaxCnt', 'type': 'bitfield_field', 'bit': 3},
                    ],
                },
            ],
        },
    ]


def _affix_docs():
    return [
        {
            'name': 'AffixParent',
            'type': 'group',
            'children_name_with_prefix': 'PreFix',
            'children_name_with_suffix': 'SufFix',
            'fields': [
                {
                    'name': 'AffixEnum',
                    'type': 'enum',
                    'fields': [
                        {'name': 'IbsFetchMaxCnt', 'value': 1},
                    ],
                },
                {
                    'name': 'AffixDef',
                    'type': 'definition',
                    'value': 2,
                },
            ],
        },
    ]


def _split_fields():
    return [
        {'name': 'LOW_FIELD', 'type': 'bitfield_field', 'bit': 0},
        {'name': 'LOW_MID', 'type': 'bitfield_field', 'bit': '4-7'},
        {'name': 'CROSSING_FIELD', 'type': 'bitfield_field', 'bit': '12-51'},
        {'name': 'HIGH_FIELD', 'type': 'bitfield_field', 'bit': '52-55'},
    ]


def _bitfield_docs(size=64, split=None, fields=None, name='SPLIT_REG'):
    bitfield = {
        'name': name,
        'type': 'bitfield',
        'size': size,
        'fields': _split_fields() if fields is None else fields,
    }
    if split is not None:
        bitfield['split_32bit'] = split
    return [bitfield]


def _clean_opts(**overrides):
    options = {
        'comments': False,
        'group_defgroup': False,
    }
    options.update(overrides)
    return options


class _GeneratorTestCase(unittest.TestCase):
    def setUp(self):
        Doc.doc_cache.clear()

    def tearDown(self):
        Doc.doc_cache.clear()


class TestDocText(unittest.TestCase):
    def test_convert_case_modes(self):
        self.assertEqual(DocText.convert_case('IbsFetchMaxCnt', 'original'), 'IbsFetchMaxCnt')
        self.assertEqual(DocText.convert_case('ToPA', 'original'), 'ToPA')
        self.assertEqual(DocText.convert_case('BIOS', 'original'), 'BIOS')
        self.assertEqual(DocText.convert_case('IbsFetchMaxCnt', 'snake_case'), 'ibs_fetch_max_cnt')
        self.assertEqual(DocText.convert_case('LocalApicId', 'snake_case'), 'local_apic_id')
        self.assertEqual(DocText.convert_case('IbsFetchMaxCnt', 'snake_case_upper'), 'IBS_FETCH_MAX_CNT')
        self.assertEqual(DocText.convert_case('PROTECTION_ENABLE', 'snake_case_upper'), 'PROTECTION_ENABLE')
        self.assertEqual(DocText.convert_case('IbsFetchMaxCnt', 'camel_case'), 'IbsFetchMaxCnt')
        self.assertEqual(DocText.convert_case('PROTECTION_ENABLE', 'camel_case'), 'ProtectionEnable')
        with self.assertRaises(ValueError):
            DocText.convert_case('IbsFetchMaxCnt', 'unknown_case')

    def test_camel_preserves_mixed_case_words(self):
        for name in ['IbsFetchMaxCnt', 'x2APIC', 'ToPA', 'LwpVAL']:
            with self.subTest(name=name):
                self.assertEqual(DocTextCase.to_camel_case(name), name)
                self.assertEqual(DocText.convert_case(name, 'camel_case'), name)
        self.assertEqual(DocTextCase.to_camel_case('PROTECTION_ENABLE'), 'ProtectionEnable')
        self.assertEqual(DocTextCase.to_camel_case('IBRS'), 'Ibrs')

    def test_snake_case_inserts_boundaries(self):
        self.assertEqual(DocTextCase.to_snake_case_lower('IbsFetchMaxCnt'), 'ibs_fetch_max_cnt')
        self.assertEqual(DocTextCase.to_snake_case_lower('LocalApicId'), 'local_apic_id')
        self.assertEqual(DocTextCase.to_snake_case_upper('IbsFetchMaxCnt'), 'IBS_FETCH_MAX_CNT')

    def test_wrap_paragraph_overlong_word_appears_once(self):
        word = 'CONSTANT_' * 12
        lines = DocTextWrapper.wrap_paragraph('prefix ' + word + ' suffix', width=24)
        joined = '\n'.join(lines)
        self.assertEqual(joined.count(word), 1)
        self.assertIn('prefix', joined)
        self.assertIn('suffix', joined)


class TestOriginalNames(_GeneratorTestCase):
    def test_original_names_preserves_authored_case(self):
        output = _run_generator(self, _case_docs(), {'original_names': True})

        self.assertIn('@defgroup CaseGroup', output)
        self.assertRegex(output, r'\}\s*CaseStruct\s*;')
        self.assertRegex(output, r'\}\s*CaseEnum\s*;')
        self.assertRegex(output, r'\}\s*CaseBitfield\s*;')

        for name in ['BIOS', 'ToPA', 'x2APIC', 'IbsFetchMaxCnt',
                     'PROTECTION_ENABLE', 'LwpVAL', 'LocalApicId']:
            with self.subTest(struct_field=name):
                self.assertRegex(output, r'UINT8\s+' + re.escape(name) + r'\s*;')
        self.assertRegex(output, r'UINT8\s+int_\s*;')

        for name in ['BIOS', 'ToPA', 'x2APIC', 'IbsFetchMaxCnt']:
            with self.subTest(enum_field=name):
                self.assertRegex(output, re.escape(name) + r'\s*=\s*0x')
                self.assertRegex(output, r'UINT32\s+' + re.escape(name) + r'\s*:\s*1\s*;')
        self.assertRegex(output, r'\bint_\s*=\s*0x')

        self.assertIn('CaseBitfield_BIOS_BIT', output)
        self.assertNotIn('UINT8 Bios;', output)

    def test_per_category_original_letter_case(self):
        output = _run_generator(self, _case_docs(), {
            'struct_field_name_letter_case': 'original',
        })

        for name in ['BIOS', 'ToPA', 'x2APIC', 'IbsFetchMaxCnt']:
            self.assertRegex(output, r'UINT8\s+' + re.escape(name) + r'\s*;')
        self.assertRegex(output, r'UINT8\s+int_\s*;')
        # Enum fields keep the default camel_case normalization.
        self.assertRegex(output, r'\bBios\s*=\s*0x')

    def test_default_camel_preserves_mixed_case_tokens_end_to_end(self):
        output = _run_generator(self, _case_docs())

        for expected in ['Bios;', 'ToPA;', 'x2APIC;', 'IbsFetchMaxCnt;',
                         'ProtectionEnable;', 'Int;', 'LwpVAL;', 'LocalApicId;']:
            with self.subTest(struct_field=expected):
                self.assertRegex(output, r'UINT8\s+' + re.escape(expected))
        self.assertRegex(output, r'\bBios\s*=\s*0x')
        self.assertRegex(output, r'UINT32\s+ToPA\s*:\s*1\s*;')
        self.assertRegex(output, r'UINT32\s+x2APIC\s*:\s*1\s*;')
        self.assertRegex(output, r'UINT32\s+IbsFetchMaxCnt\s*:\s*1\s*;')

    def test_compact_snake_lowercases_and_escapes_keywords(self):
        output = _run_generator(self, _case_docs(), {
            'group_name_letter_case': 'snake_case',
            'enum_name_letter_case': 'snake_case',
            'enum_field_name_letter_case': 'snake_case',
            'struct_name_letter_case': 'snake_case',
            'struct_field_name_letter_case': 'snake_case',
            'bitfield_name_letter_case': 'snake_case',
            'bitfield_field_name_letter_case': 'snake_case',
        })

        for expected in ['ibs_fetch_max_cnt;', 'protection_enable;',
                         'int_;', 'local_apic_id;']:
            with self.subTest(struct_field=expected):
                self.assertRegex(output, r'UINT8\s+' + re.escape(expected))
        self.assertRegex(output, r'\bibs_fetch_max_cnt\s*=\s*0x')
        self.assertRegex(output, r'\bint_\s*=\s*0x')
        self.assertRegex(output, r'UINT32\s+ibs_fetch_max_cnt\s*:\s*1\s*;')

    def test_parent_prefix_and_suffix_use_original_case(self):
        output = _run_generator(self, _affix_docs(), {'original_names': True})

        self.assertIn('PreFix_AffixEnum_SufFix', output)
        self.assertIn('PreFix_IbsFetchMaxCnt_SufFix', output)
        self.assertIn('PreFix_AffixDef_SufFix', output)


class TestBitfieldSplit(_GeneratorTestCase):
    def test_split_views_structure_and_absolute_macros(self):
        output = _run_generator(self, _bitfield_docs(split=True), _clean_opts())

        full_match = re.search(
            r'typedef\s+union\s*\{\s*struct\s*\{([^{}]*)\}\s*;',
            output,
            re.S,
        )
        self.assertIsNotNone(full_match)
        full_body = full_match.group(1)
        self.assertRegex(full_body, r'UINT64\s+LowField\s*:\s*1\s*;')
        self.assertRegex(full_body, r'UINT64\s+LowMid\s*:\s*4\s*;')
        self.assertRegex(full_body, r'UINT64\s+CrossingField\s*:\s*40\s*;')
        self.assertRegex(full_body, r'UINT64\s+HighField\s*:\s*4\s*;')
        self.assertNotIn('UINT32', full_body)

        low_body, low_keyword, low_close = _named_union_block(self, output, 'Low')
        high_body, high_keyword, high_close = _named_union_block(self, output, 'High')
        self.assertLess(low_keyword, high_keyword)
        self.assertLess(low_close, high_keyword)

        outer_open, outer_close = _outer_struct_span(self, output, low_keyword, high_close)
        self.assertGreater(outer_open, full_match.end())
        outer_body = output[outer_open + 1:outer_close]
        self.assertLess(outer_body.index('Low'), outer_body.index('High'))

        self.assertRegex(low_body, r'struct\s*\{')
        self.assertRegex(low_body, r'UINT32\s+LowField\s*:\s*1\s*;')
        self.assertRegex(low_body, r'UINT32\s+LowMid\s*:\s*4\s*;')
        self.assertNotIn('HighField', low_body)
        self.assertNotIn('CrossingField', low_body)
        self.assertRegex(low_body, r'UINT32\s+Flags\s*;')

        self.assertRegex(high_body, r'struct\s*\{')
        self.assertRegex(high_body, r'UINT32\s+HighField\s*:\s*4\s*;')
        self.assertNotIn('LowField', high_body)
        self.assertNotIn('LowMid', high_body)
        self.assertNotIn('CrossingField', high_body)
        self.assertRegex(high_body, r'UINT32\s+Flags\s*;')

        tail = output[outer_close + 1:]
        self.assertRegex(tail, r'^\s*;\s*UINT64\s+Flags\s*;')
        self.assertEqual(len(re.findall(r'UINT64\s+Flags\s*;', output)), 1)
        self.assertEqual(len(re.findall(r'UINT32\s+Flags\s*;', output)), 2)

        expected_fields = {
            'LOW_FIELD': (0, 0x01, 0x01),
            'LOW_MID': (4, 0xF0, 0x0F),
            'CROSSING_FIELD': (12, (((1 << 40) - 1) << 12), (1 << 40) - 1),
            'HIGH_FIELD': (52, 0x0F << 52, 0x0F),
        }
        for field_name, (bit, flag, mask) in expected_fields.items():
            prefix = 'SPLIT_REG_' + field_name
            with self.subTest(field=field_name):
                self.assertEqual(_macro_count(output, prefix + '_BIT'), 1)
                self.assertEqual(_macro_count(output, prefix + '_FLAG'), 1)
                self.assertEqual(_macro_count(output, prefix + '_MASK'), 1)
                self.assertEqual(
                    int(_macro_value_once(self, output, prefix + '_BIT'), 0),
                    bit,
                )
                self.assertEqual(
                    int(_macro_value_once(self, output, prefix + '_FLAG'), 0),
                    flag,
                )
                self.assertEqual(
                    int(_macro_value_once(self, output, prefix + '_MASK'), 0),
                    mask,
                )
                _macro_value_once(self, output, prefix + '(_)')

        low_getter = _macro_value_once(self, output, 'SPLIT_REG_LOW_FIELD(_)')
        self.assertNotIn('UINT64', low_getter)
        self.assertRegex(low_getter, r'>>\s*0')
        self.assertRegex(low_getter, r'0x01')

        low_mid_getter = _macro_value_once(self, output, 'SPLIT_REG_LOW_MID(_)')
        self.assertNotIn('UINT64', low_mid_getter)
        self.assertRegex(low_mid_getter, r'>>\s*4')
        self.assertRegex(low_mid_getter, r'0x0F')

        crossing_getter = _macro_value_once(self, output, 'SPLIT_REG_CROSSING_FIELD(_)')
        self.assertIn('(UINT64)', crossing_getter)
        self.assertRegex(crossing_getter, r'>>\s*12')
        self.assertRegex(crossing_getter, r'0xFFFFFFFFFF')

        high_getter = _macro_value_once(self, output, 'SPLIT_REG_HIGH_FIELD(_)')
        self.assertIn('(UINT64)', high_getter)
        self.assertRegex(high_getter, r'>>\s*52')
        self.assertRegex(high_getter, r'0x0F')

    def test_split_via_config_option(self):
        output = _run_generator(
            self,
            _bitfield_docs(split=None),
            _clean_opts(bitfield_split_32bit=True),
        )
        low_body, _, _ = _named_union_block(self, output, 'Low')
        high_body, _, _ = _named_union_block(self, output, 'High')
        self.assertRegex(low_body, r'UINT32\s+LowField\s*:\s*1\s*;')
        self.assertRegex(high_body, r'UINT32\s+HighField\s*:\s*4\s*;')
        self.assertRegex(output, r'UINT64\s+CrossingField\s*:\s*40\s*;')

    def test_per_bitfield_false_overrides_split_config_option(self):
        output = _run_generator(
            self,
            _bitfield_docs(split=False),
            _clean_opts(bitfield_split_32bit=True),
        )
        self.assertNotRegex(output, r'\}\s*Low\s*;')
        self.assertNotRegex(output, r'\}\s*High\s*;')
        self.assertNotIn('UINT32', output)
        self.assertRegex(output, r'UINT64\s+CrossingField\s*:\s*40\s*;')

    def test_split_ancestor_and_nearest_override(self):
        docs = [
            {
                'name': 'AncestorGroup',
                'type': 'group',
                'split_32bit': True,
                'fields': [
                    {
                        'name': 'INHERITED_REG',
                        'type': 'bitfield',
                        'size': 64,
                        'fields': [
                            {'name': 'LOW_A', 'type': 'bitfield_field', 'bit': 0},
                            {'name': 'HIGH_A', 'type': 'bitfield_field', 'bit': 32},
                        ],
                    },
                    {
                        'name': 'DISABLED_REG',
                        'type': 'bitfield',
                        'size': 64,
                        'split_32bit': False,
                        'fields': [
                            {'name': 'LOW_B', 'type': 'bitfield_field', 'bit': 0},
                            {'name': 'HIGH_B', 'type': 'bitfield_field', 'bit': 32},
                        ],
                    },
                ],
            },
        ]
        output = _run_generator(self, docs, _clean_opts())

        self.assertRegex(output, r'UINT32\s+LowA\s*:')
        self.assertRegex(output, r'UINT32\s+HighA\s*:')
        self.assertNotRegex(output, r'UINT32\s+LowB\s*:')
        self.assertNotRegex(output, r'UINT32\s+HighB\s*:')
        self.assertRegex(output, r'UINT64\s+LowB\s*:')
        self.assertRegex(output, r'UINT64\s+HighB\s*:')
        self.assertEqual(_named_union_count(output, 'Low'), 1)
        self.assertEqual(_named_union_count(output, 'High'), 1)

    def test_split_fill_with_reserved_true_and_false(self):
        cases = [
            (
                True,
                [('Reserved1', 3), ('Reserved2', 4), ('Reserved3', 8)],
                [('Reserved1', 3), ('Reserved2', 24)],
                [('Reserved1', 20), ('Reserved2', 8)],
            ),
            (
                False,
                [('Reserved1', 3), ('Reserved2', 4)],
                [('Reserved1', 3)],
                [('Reserved1', 20)],
            ),
        ]
        for fill, full_reserved, low_reserved, high_reserved in cases:
            with self.subTest(fill=fill):
                output = _run_generator(
                    self,
                    _bitfield_docs(split=True),
                    _clean_opts(bitfield_field_fill_with_reserved=fill),
                )
                full_match = re.search(
                    r'typedef\s+union\s*\{\s*struct\s*\{([^{}]*)\}\s*;',
                    output,
                    re.S,
                )
                self.assertIsNotNone(full_match)
                full_body = full_match.group(1)
                low_body, _, _ = _named_union_block(self, output, 'Low')
                high_body, _, _ = _named_union_block(self, output, 'High')

                self.assertEqual(_reserved_fields(full_body, 'UINT64'), full_reserved)
                self.assertEqual(_reserved_fields(low_body, 'UINT32'), low_reserved)
                self.assertEqual(_reserved_fields(high_body, 'UINT32'), high_reserved)
                self.assertLess(
                    high_body.index('Reserved1'),
                    high_body.index('HighField'),
                )

    def test_split_empty_half_has_no_empty_struct(self):
        low_only = _run_generator(
            self,
            _bitfield_docs(split=True, fields=[
                {'name': 'LOW_ONLY', 'type': 'bitfield_field', 'bit': '0-15'},
            ]),
            _clean_opts(),
        )
        low_body, _, _ = _named_union_block(self, low_only, 'Low')
        high_body, _, _ = _named_union_block(self, low_only, 'High')
        self.assertIn('struct', low_body)
        self.assertRegex(low_body, r'UINT32\s+LowOnly\s*:\s*16\s*;')
        self.assertNotIn('struct', high_body)
        self.assertRegex(high_body, r'UINT32\s+Flags\s*;')
        self.assertNotRegex(high_body, r'\w+\s*:\s*\d+\s*;')

        high_only = _run_generator(
            self,
            _bitfield_docs(split=True, fields=[
                {'name': 'HIGH_ONLY', 'type': 'bitfield_field', 'bit': '40-47'},
            ]),
            _clean_opts(),
        )
        low_body, _, _ = _named_union_block(self, high_only, 'Low')
        high_body, _, _ = _named_union_block(self, high_only, 'High')
        self.assertNotIn('struct', low_body)
        self.assertRegex(low_body, r'UINT32\s+Flags\s*;')
        self.assertIn('struct', high_body)
        self.assertRegex(high_body, r'UINT32\s+Reserved1\s*:\s*8\s*;')
        self.assertRegex(high_body, r'UINT32\s+HighOnly\s*:\s*8\s*;')

    def test_32bit_bitfield_never_split(self):
        docs = [{
            'name': 'REG32',
            'type': 'bitfield',
            'size': 32,
            'split_32bit': True,
            'fields': [
                {'name': 'BIT_A', 'type': 'bitfield_field', 'bit': 0},
                {'name': 'BIT_B', 'type': 'bitfield_field', 'bit': 16},
            ],
        }]
        output = _run_generator(self, docs, _clean_opts())
        self.assertNotRegex(output, r'\}\s*Low\s*;')
        self.assertNotRegex(output, r'\}\s*High\s*;')
        self.assertNotIn('UINT64', output)
        self.assertEqual(len(re.findall(r'UINT32\s+Flags\s*;', output)), 1)

    def test_unnamed_bitfield_never_split(self):
        docs = [{
            'name': 'CONTAINER',
            'type': 'struct',
            'size': 64,
            'fields': [
                {
                    'type': 'bitfield',
                    'size': 64,
                    'split_32bit': True,
                    'fields': [
                        {'name': 'LOW_UNNAMED', 'type': 'bitfield_field', 'bit': 0},
                        {'name': 'HIGH_UNNAMED', 'type': 'bitfield_field', 'bit': 32},
                    ],
                },
            ],
        }]
        output = _run_generator(self, docs, _clean_opts())
        self.assertNotRegex(output, r'\}\s*Low\s*;')
        self.assertNotRegex(output, r'\}\s*High\s*;')
        self.assertNotIn('UINT32', output)
        self.assertRegex(output, r'UINT64\s+LowUnnamed\s*:\s*1\s*;')
        self.assertRegex(output, r'UINT64\s+HighUnnamed\s*:\s*1\s*;')

    def test_compact_split_names_and_integer_types(self):
        options = _clean_opts(
            brace_on_next_line=False,
            int_type_8='uint8_t',
            int_type_16='uint16_t',
            int_type_32='uint32_t',
            int_type_64='uint64_t',
            bitfield_split_32bit=True,
            bitfield_field_32bit_low_name='low',
            bitfield_field_32bit_high_name='high',
            bitfield_field_flags_name='flags',
            bitfield_field_fill_with_reserved=False,
            bitfield_field_reserved_prefix='reserved_',
            bitfield_field_name_letter_case='snake_case',
            bitfield_name_letter_case='snake_case',
        )
        output = _run_generator(self, _bitfield_docs(split=None), options)

        self.assertNotIn('UINT32', output)
        self.assertNotIn('UINT64', output)

        full_match = re.search(
            r'typedef\s+union\s*\{\s*struct\s*\{([^{}]*)\}\s*;',
            output,
            re.S,
        )
        self.assertIsNotNone(full_match)
        full_body = full_match.group(1)
        self.assertRegex(full_body, r'uint64_t\s+low_field\s*:\s*1\s*;')
        self.assertRegex(full_body, r'uint64_t\s+high_field\s*:\s*4\s*;')

        low_body, low_keyword, _ = _named_union_block(self, output, 'low')
        high_body, high_keyword, high_close = _named_union_block(self, output, 'high')
        self.assertLess(low_keyword, high_keyword)
        self.assertRegex(low_body, r'uint32_t\s+low_field\s*:\s*1\s*;')
        self.assertRegex(low_body, r'uint32_t\s+flags\s*;')
        self.assertRegex(high_body, r'uint32_t\s+high_field\s*:\s*4\s*;')
        self.assertRegex(high_body, r'uint32_t\s+flags\s*;')

        _, outer_close = _outer_struct_span(self, output, low_keyword, high_close)
        tail = output[outer_close + 1:]
        self.assertRegex(tail, r'^\s*;\s*uint64_t\s+flags\s*;')
        self.assertEqual(len(re.findall(r'uint64_t\s+flags\s*;', output)), 1)
        self.assertEqual(len(re.findall(r'uint32_t\s+flags\s*;', output)), 2)
        self.assertEqual(_named_union_count(output, 'low'), 1)
        self.assertEqual(_named_union_count(output, 'high'), 1)

        high_getter = _macro_value_once(self, output, 'SPLIT_REG_HIGH_FIELD(_)')
        self.assertIn('uint64_t', high_getter)
        self.assertRegex(high_getter, r'>>\s*52')
        low_getter = _macro_value_once(self, output, 'SPLIT_REG_LOW_FIELD(_)')
        self.assertNotIn('uint64_t', low_getter)
        self.assertRegex(low_getter, r'>>\s*0')

    def test_invalid_bitfields_raise(self):
        invalid_cases = [
            (
                'invalid size',
                [{
                    'name': 'BAD_SIZE',
                    'type': 'bitfield',
                    'size': 24,
                    'fields': [{'name': 'A', 'type': 'bitfield_field', 'bit': 0}],
                }],
                _clean_opts(),
            ),
            (
                'out of range',
                _bitfield_docs(fields=[
                    {'name': 'TOO_HIGH', 'type': 'bitfield_field', 'bit': '60-64'},
                ]),
                _clean_opts(),
            ),
            (
                'overlap',
                _bitfield_docs(fields=[
                    {'name': 'FIRST', 'type': 'bitfield_field', 'bit': '0-3'},
                    {'name': 'SECOND', 'type': 'bitfield_field', 'bit': '3-7'},
                ]),
                _clean_opts(),
            ),
            (
                'duplicate field names',
                _bitfield_docs(fields=[
                    {'name': 'DUP', 'type': 'bitfield_field', 'bit': 0},
                    {'name': 'DUP', 'type': 'bitfield_field', 'bit': 1},
                ]),
                _clean_opts(),
            ),
            (
                'non-bool split_32bit',
                _bitfield_docs(split='yes'),
                _clean_opts(),
            ),
        ]
        for label, docs, options in invalid_cases:
            with self.subTest(case=label):
                with self.assertRaises(Exception):
                    _run_generator(self, docs, options)

        valid_split_fields = [
            {'name': 'LOW_FIELD', 'type': 'bitfield_field', 'bit': 0},
            {'name': 'HIGH_FIELD', 'type': 'bitfield_field', 'bit': 32},
        ]
        collision_cases = [
            (
                'low and high names equal',
                {'bitfield_field_32bit_low_name': 'Part',
                 'bitfield_field_32bit_high_name': 'Part'},
            ),
            (
                'low name collides with field name',
                {'bitfield_field_32bit_low_name': 'LowField'},
            ),
            (
                'high name collides with flags name',
                {'bitfield_field_32bit_high_name': 'Flags'},
            ),
            (
                'low name collides with flags name',
                {'bitfield_field_32bit_low_name': 'Flags'},
            ),
        ]
        for label, overrides in collision_cases:
            with self.subTest(case=label):
                docs = _bitfield_docs(split=True, fields=valid_split_fields)
                with self.assertRaises(Exception):
                    _run_generator(self, docs, _clean_opts(**overrides))


class TestDocLoading(_GeneratorTestCase):
    def test_missing_include_raises_file_not_found_with_path(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = _write_yaml(tmp, 'fixture.yml', [{
                'name': 'RootGroup',
                'type': 'group',
                'include': ['MissingThing'],
            }])
            with self.assertRaises(FileNotFoundError) as ctx:
                Doc.parse(path)
            message = str(ctx.exception)
            self.assertIn('MissingThing', message)
            self.assertIn(path, message)

    def test_missing_instruction_file_raises(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = _write_yaml(tmp, 'fixture.yml', [{
                'name': 'InstructionRoot',
                'type': 'group',
                'instructions': [
                    {'name': 'MISSING', 'file': 'Instructions/MISSING.yml'},
                ],
            }])
            with self.assertRaises(FileNotFoundError) as ctx:
                Doc.parse(path)
            message = str(ctx.exception)
            self.assertIn('Instructions/MISSING.yml', message)
            self.assertIn(path, message)

    def test_instruction_count_mismatch_raises(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write_yaml(tmp, 'Instructions/OK.yml', [{
                'name': 'OK',
                'type': 'instruction',
                'short_description': 'OK',
                'description': 'OK instruction.',
            }])
            path = _write_yaml(tmp, 'fixture.yml', [{
                'name': 'InstructionRoot',
                'type': 'group',
                'count': 2,
                'instructions': [
                    {'name': 'OK', 'file': 'Instructions/OK.yml'},
                ],
            }])
            with self.assertRaises(Exception) as ctx:
                Doc.parse(path)
            self.assertIn('count', str(ctx.exception).lower())

    def test_map_class_basic_construction(self):
        doc = Doc.map_class({
            'name': 'MAP_TEST',
            'type': 'definition',
            'value': 1,
        })
        self.assertIsInstance(doc, DocDefinition)
        self.assertEqual(doc.type, 'definition')
        self.assertEqual(doc.value, 1)


class TestGeneratorRegressions(_GeneratorTestCase):
    def test_enum_as_define_with_comments_does_not_raise_and_doxygen_balanced(self):
        docs = [{
            'name': 'ENUM_GROUP',
            'type': 'group',
            'short_description': 'Enum group',
            'description': 'Enum group long description.',
            'fields': [
                {
                    'name': 'FIRST_ENUM',
                    'type': 'enum',
                    'short_description': 'First enum',
                    'description': 'First enum description.',
                    'fields': [
                        {'name': 'VALUE_A', 'value': 0,
                         'description': 'Value A description.'},
                        {'name': 'VALUE_B', 'value': 1,
                         'description': 'Value B description.', 'access': 'R/W'},
                    ],
                },
                {
                    'name': 'SECOND_ENUM',
                    'type': 'enum',
                    'fields': [
                        {'name': 'ONE', 'value': 1},
                    ],
                },
            ],
        }]
        output = _run_generator(self, docs, {
            'comments': True,
            'group_defgroup': True,
            'enum_as_define': True,
        })

        self.assertIn('#define VALUE_A', output)
        self.assertIn('#define VALUE_B', output)
        self.assertIn('#define ONE', output)
        self.assertEqual(output.count('@{'), output.count('@}'))
        self.assertGreater(output.count('@{'), 0)

    def test_access_metadata_in_comments(self):
        docs = [
            {
                'name': 'ACCESS_SHORT_LONG',
                'type': 'definition',
                'value': 1,
                'short_description': 'Short access',
                'description': 'Long access description.',
                'access': 'R/W',
            },
            {
                'name': 'ACCESS_LONG_ONLY',
                'type': 'definition',
                'value': 2,
                'description': 'Only long description.',
                'access': 'RO',
            },
        ]
        output = _run_generator(self, docs, {'comments': True})

        self.assertEqual(output.count('<b>(R/W)</b>'), 1)
        self.assertEqual(output.count('<b>(RO)</b>'), 1)
        self.assertRegex(output, r'\*.*<b>\(R/W\)</b>')
        self.assertRegex(output, r'\*.*<b>\(RO\)</b>')

    def test_group_duplicate_description_suppressed(self):
        docs = [
            {
                'name': 'DUP_GROUP',
                'type': 'group',
                'short_description': 'Duplicate Title',
                'description': 'Duplicate Title',
                'fields': [
                    {'name': 'DEF_ONE', 'type': 'definition', 'value': 1},
                ],
            },
            {
                'name': 'DISTINCT_GROUP',
                'type': 'group',
                'short_description': 'Distinct Title',
                'description': 'Longer group description.',
                'fields': [
                    {'name': 'DEF_TWO', 'type': 'definition', 'value': 2},
                ],
            },
        ]
        output = _run_generator(self, docs, {
            'comments': True,
            'group_defgroup': True,
        })

        self.assertEqual(output.count('Duplicate Title'), 1)
        self.assertIn('Distinct Title', output)
        self.assertIn('Longer group description.', output)

    def test_negative_integers_do_not_use_0x_minus(self):
        docs = [
            {
                'name': 'NEG_DEF',
                'type': 'definition',
                'value': -1,
                'short_description': 'Negative definition',
            },
            {
                'name': 'SIGN_ENUM',
                'type': 'enum',
                'fields': [
                    {'name': 'NegField', 'value': -5},
                    {'name': 'PosField', 'value': 5},
                ],
            },
        ]
        output = _run_generator(self, docs, {'comments': False})

        self.assertNotIn('0x-', output)
        macro_match = re.search(r'#define\s+NEG_DEF\s+(\S+)', output)
        self.assertIsNotNone(macro_match)
        self.assertEqual(int(macro_match.group(1), 0), -1)
        enum_match = re.search(r'\bNegField\s*=\s*([^,\s]+)\s*,', output)
        self.assertIsNotNone(enum_match)
        self.assertEqual(int(enum_match.group(1), 0), -5)


class TestTypeRef(_GeneratorTestCase):
    def _type_ref_docs(self, field_size=64):
        return [
            {
                'name': 'INNER_STRUCT',
                'type': 'struct',
                'size': 64,
                'tag': 'Packed',
                'fields': [
                    {'name': 'LOW', 'type': 'struct_field', 'size': 32},
                    {'name': 'HIGH', 'type': 'struct_field', 'size': 32},
                ],
            },
            {
                'name': 'FLAG_REGISTER',
                'type': 'bitfield',
                'size': 64,
                'fields': [
                    {'name': 'ENABLE', 'type': 'bitfield_field', 'bit': 0},
                ],
            },
            {
                'name': 'OUTER_STRUCT',
                'type': 'struct',
                'size': field_size * 2,
                'tag': 'Packed',
                'fields': [
                    {
                        'name': 'INNER',
                        'type': 'struct_field',
                        'size': field_size,
                        'type_ref': 'INNER_STRUCT',
                    },
                    {
                        'name': 'FLAGS',
                        'type': 'struct_field',
                        'size': 64,
                        'type_ref': 'FLAG_REGISTER',
                    },
                ],
            },
        ]

    def test_type_ref_default_and_compact_output(self):
        output = _run_generator(self, self._type_ref_docs(), _clean_opts())
        self.assertIn('INNER_STRUCT Inner;', output)
        self.assertIn('FLAG_REGISTER Flags;', output)
        self.assertNotIn('UINT8 Inner[', output)
        outer_end = output.index('} OUTER_STRUCT;')
        outer = output[output.rindex('typedef struct', 0, outer_end):outer_end]
        self.assertIn('INNER_STRUCT Inner;', outer)
        self.assertIn('FLAG_REGISTER Flags;', outer)
        self.assertNotIn('UINT64 Flags;', outer)
        self.assertNotIn('UINT8 Inner[', outer)

        compact = _run_generator(self, self._type_ref_docs(), _clean_opts(
            struct_name_letter_case='snake_case',
            bitfield_name_letter_case='snake_case',
            struct_field_name_letter_case='snake_case',
        ))
        self.assertIn('inner_struct inner;', compact)
        self.assertIn('flag_register flags;', compact)
        self.assertNotIn('uint8_t inner[', compact)

    def test_type_ref_original_case(self):
        output = _run_generator(self, self._type_ref_docs(), _clean_opts(
            original_names=True,
        ))
        self.assertIn('INNER_STRUCT INNER;', output)
        self.assertIn('FLAG_REGISTER FLAGS;', output)

    def test_type_ref_size_mismatch_raises(self):
        docs = self._type_ref_docs()
        docs[-1]['fields'][0]['size'] = 32
        docs[-1]['size'] = 96
        with self.assertRaises(Exception) as ctx:
            _run_generator(self, docs, _clean_opts())
        self.assertIn('size mismatch', str(ctx.exception))
        self.assertIn('INNER_STRUCT', str(ctx.exception))

    def test_struct_layout_size_mismatch_raises(self):
        docs = [
            {
                'name': 'BAD_STRUCT',
                'type': 'struct',
                'size': 128,
                'fields': [
                    {'name': 'ONLY_FIELD', 'type': 'struct_field', 'size': 64},
                ],
            },
        ]
        with self.assertRaises(Exception) as ctx:
            _run_generator(self, docs, _clean_opts())
        self.assertIn('Struct "BAD_STRUCT"', str(ctx.exception))
        self.assertIn('declared 128 bits, fields total 64 bits', str(ctx.exception))

    def test_type_ref_forward_reference_raises(self):
        docs = self._type_ref_docs()
        # Move the referenced struct after the containing struct.
        docs = [docs[1], docs[2], docs[0]]
        with self.assertRaises(Exception) as ctx:
            _run_generator(self, docs, _clean_opts())
        self.assertIn('must be declared before the containing struct', str(ctx.exception))
        self.assertIn('INNER_STRUCT', str(ctx.exception))

    def test_ambiguous_type_ref_raises(self):
        docs = [
            {
                'name': 'GROUP_A',
                'type': 'group',
                'children_name_with_prefix': 'A',
                'fields': [
                    {
                        'name': 'INNER',
                        'type': 'struct',
                        'size': 64,
                        'fields': [
                            {'name': 'VALUE', 'type': 'struct_field', 'size': 64},
                        ],
                    },
                ],
            },
            {
                'name': 'GROUP_B',
                'type': 'group',
                'children_name_with_prefix': 'B',
                'fields': [
                    {
                        'name': 'INNER',
                        'type': 'struct',
                        'size': 64,
                        'fields': [
                            {'name': 'VALUE', 'type': 'struct_field', 'size': 64},
                        ],
                    },
                ],
            },
            {
                'name': 'OUTER',
                'type': 'struct',
                'size': 64,
                'fields': [
                    {
                        'name': 'FIELD',
                        'type': 'struct_field',
                        'size': 64,
                        'type_ref': 'INNER',
                    },
                ],
            },
        ]
        with self.assertRaises(Exception) as ctx:
            _run_generator(self, docs, _clean_opts())
        self.assertIn('Ambiguous type_ref', str(ctx.exception))
        self.assertIn('INNER', str(ctx.exception))

    def test_type_ref_unknown_type_raises(self):
        docs = self._type_ref_docs()
        docs[-1]['fields'][0]['type_ref'] = 'MISSING_STRUCT'
        with self.assertRaises(Exception) as ctx:
            _run_generator(self, docs, _clean_opts())
        self.assertIn('Unknown type_ref', str(ctx.exception))
        self.assertIn('MISSING_STRUCT', str(ctx.exception))

    def test_type_ref_self_reference_raises(self):
        docs = [
            {
                'name': 'SELF_STRUCT',
                'type': 'struct',
                'size': 64,
                'fields': [
                    {
                        'name': 'ITSELF',
                        'type': 'struct_field',
                        'size': 64,
                        'type_ref': 'SELF_STRUCT',
                    },
                ],
            },
        ]
        with self.assertRaises(Exception) as ctx:
            _run_generator(self, docs, _clean_opts())
        self.assertIn('cannot reference its containing struct', str(ctx.exception))


if __name__ == '__main__':
    unittest.main()
