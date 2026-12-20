# AMD-doc

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Python 3.7+](https://img.shields.io/badge/python-3.7%2B-blue.svg)](https://www.python.org/)
[![PyYAML 6.0+](https://img.shields.io/badge/dependency-PyYAML%206.0%2B-blue.svg)](https://pyyaml.org/)

Machine-readable **AMD64** architecture definitions in YAML, with a Python
generator that produces ready-to-use C and C++ headers for operating systems,
hypervisors, emulators, firmware, and low-level tooling.

AMD-doc transcribes architectural data from the _AMD64 Architecture
Programmer's Manual_ (APM) into a structured, reviewable format and generates
headers with bitfield layouts, constants, enums, structs, and accessor macros.

> **Disclaimer:** Always consult the official AMD documentation when writing
> low-level software. This project is community-maintained and is not affiliated
> with or endorsed by Advanced Micro Devices, Inc.

## Contents

- [Quick start](#quick-start)
- [Generated headers](#generated-headers)
- [What is included](#what-is-included)
- [Repository layout](#repository-layout)
- [Usage](#usage)
- [Configuration](#configuration)
- [Naming and original case](#naming-and-original-case)
- [32/64-bit bitfield views](#3264-bit-bitfield-views)
- [Adding definitions](#adding-definitions)
- [Testing](#testing)
- [Documentation](#documentation)
- [Contributing](#contributing)
- [Credits and acknowledgements](#credits-and-acknowledgements)
- [License](#license)

## Quick start

Requirements:

- Python 3.7 or newer
- [PyYAML](https://pyyaml.org/) 6.0 or newer (`pip install -r requirements.txt`)
- [Doxygen](https://www.doxygen.nl/) (optional, for HTML documentation)

```bash
git clone https://github.com/fluffycats31/amd-doc.git
cd amd-doc
python -m pip install -r requirements.txt

# Regenerate all bundled C/C++ headers:
python main.py

# Run the test suite:
python -m unittest discover -s tests -v
```

## Generated headers

The repository ships with generated headers produced from the YAML definitions:

| Configuration | Output | Description |
| --- | --- | --- |
| [`conf/default.yml`](conf/default.yml) | [`out/amd64.h`](out/amd64.h) | Default C header with full Doxygen comments, `UINT*` types, and bitfield accessor macros |
| [`conf/default_cpp.yml`](conf/default_cpp.yml) | [`out/amd64.hpp`](out/amd64.hpp) | C++ header using `using` type aliases |
| [`conf/compact.yml`](conf/compact.yml) | [`out/amd64_compact.h`](out/amd64_compact.h) | Compact header with `stdint.h` types, short comments, and minimal macros |
| [`conf/defines_only.yml`](conf/defines_only.yml) | [`out/amd64_defines_only.h`](out/amd64_defines_only.h) | Macro-focused header with enums emitted as `#define`s and comments disabled |

Generated headers are pure ASCII, deterministic, and compile cleanly as C and
C++ (verified with MSVC C builds for x64/x86 and a C++20 build for x64). Never
edit files in `out/` by hand; change the YAML or generator and regenerate them.

## What is included

- Control registers: `CR0`, `CR2`, `CR3` (legacy and long mode), `CR4`, `CR8`, and `RFLAGS`
- CPUID functions and subleaf input definitions
- Model-Specific Registers (MSRs), including 32/64-bit overlay views
- Paging structures (`PML4E`, `PDPTE`, `PDE`, `PTE`, 32-bit and 64-bit)
- Segment descriptors, IDT/TSS structures, and exception error codes
- SVM definitions (`VMCB`, `VMSA`, intercepts, and related structures)
- Local APIC / x2APIC registers and encodings
- Memory typing (`UC`, `WC`, `WT`, `WP`, `WB`), MTRRs, PAT, and range registers
- Performance monitoring, IBS, LWP, PQOS, CET, XSAVE, and debug registers
- An instruction catalog under [`yaml/AMD/Instructions`](yaml/AMD/Instructions)
  covering 1,530 instructions with forms, opcodes, operands, flags, exceptions,
  CPUID support metadata, aliases, and APM references

The instruction catalog is currently YAML-only; the C generator emits
architectural register, structure, enum, and macro definitions.

## Repository layout

```text
amd-doc/
├── main.py                  # Command-line entry point
├── amd64doc/                # YAML model, options, and output processors
│   ├── doc.py
│   ├── options.py
│   ├── text.py
│   └── processors/
│       ├── base.py
│       └── c_processor.py
├── conf/                    # Generator configurations
├── yaml/
│   ├── template.yml         # YAML authoring guide
│   └── AMD/                 # AMD64 definitions and instruction catalog
├── out/                     # Generated headers and Doxyfile
├── tests/                   # Unit and regression tests
└── requirements.txt
```

## Usage

```bash
# Generate all four bundled headers:
python main.py

# Generate one YAML tree with a specific configuration:
python main.py -c conf/default.yml -f yaml/AMD/index.yml

# Generate yaml/AMD/index.yml with a single configuration:
python main.py -c conf/compact.yml

# Generate documentation from the generated headers:
doxygen out/Doxyfile
```

Command-line options:

| Option | Description |
| --- | --- |
| `-c`, `--config PATH` | Configuration file to use. Without `-f`, processes `yaml/AMD/index.yml` with this configuration. |
| `-f`, `--file PATH` | YAML tree to process. Uses `conf/default.yml` unless `-c` is supplied. |
| No arguments | Processes `yaml/AMD/index.yml` with all four bundled configurations. |

## Configuration

Configurations live in [`conf/`](conf) and control formatting, type names,
comments, letter case, macro generation, and output paths. Commonly adjusted
options include:

- `int_type_8/16/32/64` — integer type names used in generated headers
- `output_prepend` / `output_append` — text emitted before/after the header body
- `output_filename` — output file path
- `comments`, `group_defgroup`, `access`, and per-category comment options
- `*_name_letter_case` — identifier casing per document category
- `original_names` — convenience switch that preserves authored identifier case
- `bitfield_split_32bit`, `bitfield_field_32bit_low_name`, and
  `bitfield_field_32bit_high_name` — controls for 32/64-bit bitfield overlays

To target another language, subclass `DocProcessor` in
[`amd64doc/processors/base.py`](amd64doc/processors/base.py); the existing C
generator lives in
[`amd64doc/processors/c_processor.py`](amd64doc/processors/c_processor.py).

## Naming and original case

By default, identifiers are normalized using `*_name_letter_case`:

- `snake_case_upper` for groups, definitions, enums, structs, and bitfields
- `camel_case` for enum, struct, and bitfield fields

Set `original_names: true` in a configuration to use the authored YAML spelling
for every category, or set an individual category to `original`:

```yaml
original_names: true
# Keep macros upper-case while preserving field names exactly as written:
definition_name_letter_case: snake_case_upper
bitfield_field_name_letter_case: original
```

`original` preserves mixed-case names such as `BIOS`, `x2APIC`, `ToPA`, and
`IbsFetchMaxCnt` while still applying parent prefixes/suffixes, structural
cleanup, and C keyword escaping. Legacy `camel_case`, `snake_case`, and
`snake_case_upper` modes remain available; `camel_case` preserves existing camel
humps (`IbsFetchMaxCnt`, `x2APIC`) and normalizes all-upper/all-lower words
(`IBRS` becomes `Ibrs`).

## 32/64-bit bitfield views

Enable 64-bit bitfield splitting per document or group in YAML:

```yaml
- name: MY_REGISTER
  type: bitfield
  size: 64
  split_32bit: true
  # ...
```

or globally with `bitfield_split_32bit: true` in a configuration. The nearest
explicit boolean `split_32bit` value on a bitfield or its ancestors wins.

For eligible 64-bit bitfields, the generator emits:

- the full 64-bit bitfield struct and raw `UINT64` value member
- anonymous `Low` and `High` `UINT32` union views with their own raw `UINT32`
  value members
- bit masks, bit positions, and accessor macros using absolute 64-bit positions

Fields that cross the 31/32-bit boundary remain in the full 64-bit view and are
represented as reserved gaps in the `Low`/`High` views. The overlay member names
are configurable via `bitfield_field_32bit_low_name` and
`bitfield_field_32bit_high_name`. The MSR group enables this feature so each MSR
provides both 32-bit halves and the full 64-bit view.

## Adding definitions

Read [`yaml/template.yml`](yaml/template.yml) before adding or changing data.
Guidelines:

- Transcribe from the official AMD documentation and include a `reference`
  (volume and page/section) for every definition.
- Do not invent layouts, field positions, or reserved-bit behavior. If a
  register layout is implementation-specific or undocumented, state that
  explicitly.
- Keep YAML files valid UTF-8 and ASCII-clean where practical.
- Run `python main.py` and the test suite after YAML or generator changes.
- Bitfield sizes must be 8, 16, 32, or 64 bits; bit ranges must stay within the
  parent and must not overlap.

## Testing

The test suite uses only the Python standard library:

```bash
python -m unittest discover -s tests -v
```

It covers name casing and `original_names`, 32/64-bit split views, option and
bitfield validation, YAML loading errors, comment generation, and common
generator regressions.

## Documentation

Generate HTML documentation from the checked-in headers:

```bash
doxygen out/Doxyfile
```

Output is written to `out/html/`. The Doxyfile reads the generated headers from
`out/`, so run the command from the repository root after regenerating headers.

## Contributing

Contributions are welcome, especially:

- corrections verified against the AMD64 APM, with references
- missing architectural definitions, register layouts, and CPUID/MSR data
- instruction catalog improvements
- generator fixes, tests, and portability improvements

Before opening a pull request:

1. Keep changes focused and preserve existing YAML conventions.
2. Regenerate outputs with `python main.py`.
3. Run `python -m unittest discover -s tests -v`.
4. Include the manual citation for new or corrected architectural data.
5. Confirm generated headers still compile as C and C++.

By contributing, you agree that your contributions are licensed under the
repository's MIT License.

## Credits and acknowledgements

This project would not exist without the work of the open-source community:

- **[IA32-doc](https://github.com/ia32-doc/ia32-doc)** — the original inspiration
  and architectural foundation for AMD-doc. IA32-doc provides machine-readable
  definitions for Intel architectures, and its YAML schema, document model, and
  generator design informed AMD-doc's approach. Thanks to the IA32-doc
  maintainers and contributors.

* **AMD64 Architecture Programmer's Manual, Volumes 1–5** (publication 40332,
  revision 4.11, October 2026) — primary architectural source for the YAML data.
* Reference projects consulted for naming, descriptions, and cross-checking:
  - [Linux `msr-index.h`](https://github.com/torvalds/linux/blob/master/arch/x86/include/asm/msr-index.h)
  - [VirtualBox `x86.h`](https://github.com/VirtualBox/virtualbox/blob/main/include/iprt/x86.h)
  - [TianoCore EDK II `ArchitecturalMsr.h`](https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Register/Intel/ArchitecturalMsr.h)
  - [ReactOS `ketypes.h`](https://github.com/reactos/reactos/blob/master/sdk/include/ndk/amd64/ketypes.h)

AMD, AMD64, and related marks are trademarks or registered trademarks of
Advanced Micro Devices, Inc. Other names and trademarks belong to their
respective owners. This project is independent and is not affiliated with or
endorsed by AMD or any of the reference projects above.

## License

AMD-doc is released under the [MIT License](LICENSE).

You are free to use, modify, and distribute the YAML data, generator, and
generated headers under the terms of that license. The software and data are
provided "as is", without warranty of any kind; see [LICENSE](LICENSE) for the
full license text.
