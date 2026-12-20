#pragma once
#include <stdint.h>

#if defined(_MSC_EXTENSIONS)
#pragma warning(push)
#pragma warning(disable: 4201)
#endif

/**
 * @defgroup amd64_manual \
 *           AMD64 Architecture Programmer's Manual
 * @{
 */
/**
 * @defgroup architecture \
 *           AMD64 processor modes, fundamental data types, instruction prefix and escape formats, ModRM/SIB bytes, and
 *           canonical-address layouts from APM Volumes 1 and 3
 * @{
 */
#define ARCH_REAL                                                    0x00000000
#define ARCH_VIRTUAL_8086                                            0x00000001
#define ARCH_PROTECTED                                               0x00000002
#define ARCH_COMPATIBILITY                                           0x00000003
#define ARCH_LONG_64                                                 0x00000004

#define ARCH_FUNDAMENTAL_DATA_TYPE_BIT                               0x00000001
#define ARCH_FUNDAMENTAL_DATA_TYPE_NIBBLE                            0x00000004
#define ARCH_FUNDAMENTAL_DATA_TYPE_BYTE                              0x00000008
#define ARCH_FUNDAMENTAL_DATA_TYPE_WORD                              0x00000010
#define ARCH_FUNDAMENTAL_DATA_TYPE_DOUBLEWORD                        0x00000020
#define ARCH_FUNDAMENTAL_DATA_TYPE_QUADWORD                          0x00000040
#define ARCH_FUNDAMENTAL_DATA_TYPE_DOUBLE_QUADWORD                   0x00000080
#define ARCH_FUNDAMENTAL_DATA_TYPE_DOUBLE_OCTWORD                    0x00000100
#define ARCH_FUNDAMENTAL_DATA_TYPE_QUAD_OCTWORD                      0x00000200

#define ARCH_UNTYPED                                                 0x00000000
#define ARCH_UNSIGNED_INTEGER                                        0x00000001
#define ARCH_SIGNED_INTEGER                                          0x00000002
#define ARCH_BCD                                                     0x00000003
#define ARCH_FLOATING_POINT                                          0x00000004
#define ARCH_VECTOR                                                  0x00000005
#define ARCH_STRING                                                  0x00000006

#define ARCH_FLOATING_POINT_TYPE_HALF                                0x00000010
#define ARCH_FLOATING_POINT_TYPE_BFLOAT16                            0x00000010
#define ARCH_FLOATING_POINT_TYPE_SINGLE                              0x00000020
#define ARCH_FLOATING_POINT_TYPE_DOUBLE                              0x00000040
#define ARCH_FLOATING_POINT_TYPE_EXTENDED                            0x00000050

#define ARCH_VECTOR_TYPE_MMX                                         0x00000040
#define ARCH_VECTOR_TYPE_XMM                                         0x00000080
#define ARCH_VECTOR_TYPE_YMM                                         0x00000100
#define ARCH_VECTOR_TYPE_ZMM                                         0x00000200

#define ARCH_LEGACY_PREFIX_LOCK                                      0xF0
#define ARCH_LEGACY_PREFIX_REPNE                                     0xF2
#define ARCH_LEGACY_PREFIX_REP                                       0xF3
#define ARCH_LEGACY_PREFIX_CS                                        0x2E
#define ARCH_LEGACY_PREFIX_SS                                        0x36
#define ARCH_LEGACY_PREFIX_DS                                        0x3E
#define ARCH_LEGACY_PREFIX_ES                                        0x26
#define ARCH_LEGACY_PREFIX_FS                                        0x64
#define ARCH_LEGACY_PREFIX_GS                                        0x65
#define ARCH_LEGACY_PREFIX_OPERAND_SIZE                              0x66
#define ARCH_LEGACY_PREFIX_ADDRESS_SIZE                              0x67

#define ARCH_PREFIX_GROUP_LOCK_REPEAT                                0x00000001
#define ARCH_PREFIX_GROUP_SEGMENT_OVERRIDE                           0x00000002
#define ARCH_PREFIX_GROUP_OPERAND_SIZE                               0x00000003
#define ARCH_PREFIX_GROUP_ADDRESS_SIZE                               0x00000004

#define ARCH_PRIMARY                                                 0x00000000
#define ARCH_SECONDARY                                               0x00000001
#define ARCH_FIELD_0F_38                                             0x00000002
#define ARCH_FIELD_0F_3A                                             0x00000003
#define ARCH_XOP_MAP8                                                0x00000008
#define ARCH_XOP_MAP9                                                0x00000009
#define ARCH_XOP_MAP10                                               0x0000000A

#define ARCH_NONE                                                    0x00000000
#define ARCH_PREFIX_66                                               0x00000001
#define ARCH_PREFIX_F3                                               0x00000002
#define ARCH_PREFIX_F2                                               0x00000003

#define ARCH_INDIRECT                                                0x00000000
#define ARCH_INDIRECT_DISP8                                          0x00000001
#define ARCH_INDIRECT_DISP32                                         0x00000002
#define ARCH_REGISTER                                                0x00000003

#define ARCH_SCALE_1                                                 0x00000000
#define ARCH_SCALE_2                                                 0x00000001
#define ARCH_SCALE_4                                                 0x00000002
#define ARCH_SCALE_8                                                 0x00000003

#define ARCH_EVEX_LENGTH_BITS_128                                    0x00000000
#define ARCH_EVEX_LENGTH_BITS_256                                    0x00000001
#define ARCH_EVEX_LENGTH_BITS_512                                    0x00000002
#define ARCH_EVEX_LENGTH_RESERVED                                    0x00000003

typedef union {
  struct {
    uint8_t rm                                                      : 3;
#define ARCH_MODRM_RM                                                0x07
    uint8_t reg                                                     : 3;
#define ARCH_MODRM_REG                                               0x38
    uint8_t mod                                                     : 2;
#define ARCH_MODRM_MOD                                               0xC0
  };

  uint8_t Flags;
} arch_modrm;

typedef union {
  struct {
    uint8_t base                                                    : 3;
#define ARCH_SIB_BASE                                                0x07
    uint8_t index                                                   : 3;
#define ARCH_SIB_INDEX                                               0x38
    uint8_t scale                                                   : 2;
#define ARCH_SIB_SCALE                                               0xC0
  };

  uint8_t Flags;
} arch_sib;

typedef union {
  struct {
    uint8_t b                                                       : 1;
#define ARCH_REX_B                                                   0x01
    uint8_t x                                                       : 1;
#define ARCH_REX_X                                                   0x02
    uint8_t r                                                       : 1;
#define ARCH_REX_R                                                   0x04
    uint8_t w                                                       : 1;
#define ARCH_REX_W                                                   0x08
    uint8_t fixed_0100                                              : 4;
#define ARCH_REX_FIXED_0100                                          0xF0
  };

  uint8_t Flags;
} arch_rex;

typedef union {
  struct {
    uint8_t pp                                                      : 2;
#define ARCH_VEX2_BYTE1_PP                                           0x03
    uint8_t l                                                       : 1;
#define ARCH_VEX2_BYTE1_L                                            0x04
    uint8_t vvvv                                                    : 4;
#define ARCH_VEX2_BYTE1_VVVV                                         0x78
    uint8_t r                                                       : 1;
#define ARCH_VEX2_BYTE1_R                                            0x80
  };

  uint8_t Flags;
} arch_vex2_byte1;

typedef union {
  struct {
    uint8_t map_select                                              : 5;
#define ARCH_VEX3_BYTE1_MAP_SELECT                                   0x1F
    uint8_t b                                                       : 1;
#define ARCH_VEX3_BYTE1_B                                            0x20
    uint8_t x                                                       : 1;
#define ARCH_VEX3_BYTE1_X                                            0x40
    uint8_t r                                                       : 1;
#define ARCH_VEX3_BYTE1_R                                            0x80
  };

  uint8_t Flags;
} arch_vex3_byte1;

typedef union {
  struct {
    uint8_t pp                                                      : 2;
#define ARCH_VEX3_BYTE2_PP                                           0x03
    uint8_t l                                                       : 1;
#define ARCH_VEX3_BYTE2_L                                            0x04
    uint8_t vvvv                                                    : 4;
#define ARCH_VEX3_BYTE2_VVVV                                         0x78
    uint8_t w                                                       : 1;
#define ARCH_VEX3_BYTE2_W                                            0x80
  };

  uint8_t Flags;
} arch_vex3_byte2;

typedef union {
  struct {
    uint8_t map                                                     : 3;
#define ARCH_EVEX_BYTE1_MAP                                          0x07
    uint8_t reserved_1                                              : 1;
    uint8_t r_prime                                                 : 1;
#define ARCH_EVEX_BYTE1_R_PRIME                                      0x10
    uint8_t b                                                       : 1;
#define ARCH_EVEX_BYTE1_B                                            0x20
    uint8_t x                                                       : 1;
#define ARCH_EVEX_BYTE1_X                                            0x40
    uint8_t r                                                       : 1;
#define ARCH_EVEX_BYTE1_R                                            0x80
  };

  uint8_t Flags;
} arch_evex_byte1;

typedef union {
  struct {
    uint8_t pp                                                      : 2;
#define ARCH_EVEX_BYTE2_PP                                           0x03
    uint8_t reserved_1                                              : 1;
    uint8_t vvvv                                                    : 4;
#define ARCH_EVEX_BYTE2_VVVV                                         0x78
    uint8_t w                                                       : 1;
#define ARCH_EVEX_BYTE2_W                                            0x80
  };

  uint8_t Flags;
} arch_evex_byte2;

typedef union {
  struct {
    uint8_t aaa                                                     : 3;
#define ARCH_EVEX_BYTE3_AAA                                          0x07
    uint8_t v_prime                                                 : 1;
#define ARCH_EVEX_BYTE3_V_PRIME                                      0x08
    uint8_t b                                                       : 1;
#define ARCH_EVEX_BYTE3_B                                            0x10
    uint8_t ll                                                      : 2;
#define ARCH_EVEX_BYTE3_LL                                           0x60
    uint8_t z                                                       : 1;
#define ARCH_EVEX_BYTE3_Z                                            0x80
  };

  uint8_t Flags;
} arch_evex_byte3;

typedef union {
  struct {
    uint64_t address                                                 : 48;
#define ARCH_CANONICAL_ADDRESS_48_ADDRESS                            0xFFFFFFFFFFFF
    uint64_t sign_extension                                          : 16;
#define ARCH_CANONICAL_ADDRESS_48_SIGN_EXTENSION                     0xFFFF000000000000
  };

  uint64_t Flags;
} arch_canonical_address_48;

typedef union {
  struct {
    uint64_t address                                                 : 57;
#define ARCH_CANONICAL_ADDRESS_57_ADDRESS                            0x1FFFFFFFFFFFFFF
    uint64_t sign_extension                                          : 7;
#define ARCH_CANONICAL_ADDRESS_57_SIGN_EXTENSION                     0xFE00000000000000
  };

  uint64_t Flags;
} arch_canonical_address_57;

#pragma pack(push, 1)
typedef struct {
  uint8_t prefix_byte;
  uint8_t byte1;
} arch_vex2_prefix;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t prefix_byte;
  uint8_t byte1;
  uint8_t byte2;
} arch_vex3_prefix;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t prefix_byte;
  uint8_t byte1;
  uint8_t byte2;
  uint8_t byte3;
} arch_evex_prefix;
#pragma pack(pop)

#define ARCH_MAX_INSTRUCTION_LENGTH                                  0x0000000F
#define ARCH_LEGACY_PREFIX_MAX_COUNT                                 0x00000005
#define ARCH_REX_PREFIX_BASE                                         0x40
#define ARCH_VEX_PREFIX_BYTE                                         0xC4
#define ARCH_VEX2_PREFIX_BYTE                                        0xC5
#define ARCH_XOP_PREFIX_BYTE                                         0x8F
#define ARCH_EVEX_PREFIX_BYTE                                        0x62
/**
 * @}
 */

/**
 * @defgroup control_registers \
 *           AMD64 control registers (CR0-CR4, CR8), RFLAGS, and the FS/GS segment-register layout defined in AMD64 APM
 *           Volumes 1 and 2
 * @{
 */
typedef union {
  struct {
    uint64_t pe                                                      : 1;
#define CR0_PE                                                       0x01
    uint64_t mp                                                      : 1;
#define CR0_MP                                                       0x02
    uint64_t em                                                      : 1;
#define CR0_EM                                                       0x04
    uint64_t ts                                                      : 1;
#define CR0_TS                                                       0x08
    uint64_t et                                                      : 1;
#define CR0_ET                                                       0x10
    uint64_t ne                                                      : 1;
#define CR0_NE                                                       0x20
    uint64_t reserved_15_6                                           : 10;
#define CR0_RESERVED_15_6                                            0xFFC0
    uint64_t wp                                                      : 1;
#define CR0_WP                                                       0x10000
    uint64_t reserved_17                                             : 1;
#define CR0_RESERVED_17                                              0x20000
    uint64_t am                                                      : 1;
#define CR0_AM                                                       0x40000
    uint64_t reserved_28_19                                          : 10;
#define CR0_RESERVED_28_19                                           0x1FF80000
    uint64_t nw                                                      : 1;
#define CR0_NW                                                       0x20000000
    uint64_t cd                                                      : 1;
#define CR0_CD                                                       0x40000000
    uint64_t pg                                                      : 1;
#define CR0_PG                                                       0x80000000
    uint64_t reserved_63_32                                          : 32;
#define CR0_RESERVED_63_32                                           0xFFFFFFFF00000000
  };

  uint64_t Flags;
} cr0;

typedef union {
  struct {
    uint64_t reserved_0_63                                           : 64;
#define CR1_RESERVED_0_63                                            0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} cr1;

typedef union {
  struct {
    uint64_t page_fault_linear_address                               : 64;
#define CR2_PAGE_FAULT_LINEAR_ADDRESS                                0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} cr2;

typedef union {
  struct {
    uint32_t reserved_1                                              : 3;
    uint32_t pwt                                                     : 1;
#define CR3_LEGACY_PWT                                               0x08
    uint32_t pcd                                                     : 1;
#define CR3_LEGACY_PCD                                               0x10
    uint32_t reserved_2                                              : 7;
    uint32_t pd_base                                                 : 20;
#define CR3_LEGACY_PD_BASE                                           0xFFFFF000
  };

  uint32_t Flags;
} cr3_legacy;

typedef union {
  struct {
    uint64_t pcid                                                    : 12;
#define CR3_PCID                                                     0xFFF
    uint64_t pml4_base                                               : 40;
#define CR3_PML4_BASE                                                0xFFFFFFFFFF000
    uint64_t reserved_63_52                                          : 12;
#define CR3_RESERVED_63_52                                           0xFFF0000000000000
  };

  uint64_t Flags;
} cr3;

typedef union {
  struct {
    uint64_t vme                                                     : 1;
#define CR4_VME                                                      0x01
    uint64_t pvi                                                     : 1;
#define CR4_PVI                                                      0x02
    uint64_t tsd                                                     : 1;
#define CR4_TSD                                                      0x04
    uint64_t de                                                      : 1;
#define CR4_DE                                                       0x08
    uint64_t pse                                                     : 1;
#define CR4_PSE                                                      0x10
    uint64_t pae                                                     : 1;
#define CR4_PAE                                                      0x20
    uint64_t mce                                                     : 1;
#define CR4_MCE                                                      0x40
    uint64_t pge                                                     : 1;
#define CR4_PGE                                                      0x80
    uint64_t pce                                                     : 1;
#define CR4_PCE                                                      0x100
    uint64_t osfxsr                                                  : 1;
#define CR4_OSFXSR                                                   0x200
    uint64_t osxmmexcpt                                              : 1;
#define CR4_OSXMMEXCPT                                               0x400
    uint64_t umip                                                    : 1;
#define CR4_UMIP                                                     0x800
    uint64_t la57                                                    : 1;
#define CR4_LA57                                                     0x1000
    uint64_t reserved_15_13                                          : 3;
#define CR4_RESERVED_15_13                                           0xE000
    uint64_t fsgsbase                                                : 1;
#define CR4_FSGSBASE                                                 0x10000
    uint64_t pcide                                                   : 1;
#define CR4_PCIDE                                                    0x20000
    uint64_t osxsave                                                 : 1;
#define CR4_OSXSAVE                                                  0x40000
    uint64_t reserved_19                                             : 1;
#define CR4_RESERVED_19                                              0x80000
    uint64_t smep                                                    : 1;
#define CR4_SMEP                                                     0x100000
    uint64_t smap                                                    : 1;
#define CR4_SMAP                                                     0x200000
    uint64_t pke                                                     : 1;
#define CR4_PKE                                                      0x400000
    uint64_t cet                                                     : 1;
#define CR4_CET                                                      0x800000
    uint64_t reserved_63_24                                          : 40;
#define CR4_RESERVED_63_24                                           0xFFFFFFFFFF000000
  };

  uint64_t Flags;
} cr4;

typedef union {
  struct {
    uint64_t tpr                                                     : 4;
#define CR8_TPR                                                      0x0F
    uint64_t reserved_63_4                                           : 60;
#define CR8_RESERVED_63_4                                            0xFFFFFFFFFFFFFFF0
  };

  uint64_t Flags;
} cr8;

typedef union {
  struct {
    uint64_t cf                                                      : 1;
#define RFLAGS_CF                                                    0x01
    uint64_t reserved_1                                              : 1;
#define RFLAGS_RESERVED_1                                            0x02
    uint64_t pf                                                      : 1;
#define RFLAGS_PF                                                    0x04
    uint64_t reserved_3                                              : 1;
#define RFLAGS_RESERVED_3                                            0x08
    uint64_t af                                                      : 1;
#define RFLAGS_AF                                                    0x10
    uint64_t reserved_5                                              : 1;
#define RFLAGS_RESERVED_5                                            0x20
    uint64_t zf                                                      : 1;
#define RFLAGS_ZF                                                    0x40
    uint64_t sf                                                      : 1;
#define RFLAGS_SF                                                    0x80
    uint64_t tf                                                      : 1;
#define RFLAGS_TF                                                    0x100
    uint64_t if_                                                     : 1;
#define RFLAGS_IF                                                    0x200
    uint64_t df                                                      : 1;
#define RFLAGS_DF                                                    0x400
    uint64_t of                                                      : 1;
#define RFLAGS_OF                                                    0x800
    uint64_t iopl                                                    : 2;
#define RFLAGS_IOPL                                                  0x3000
    uint64_t nt                                                      : 1;
#define RFLAGS_NT                                                    0x4000
    uint64_t reserved_15                                             : 1;
#define RFLAGS_RESERVED_15                                           0x8000
    uint64_t rf                                                      : 1;
#define RFLAGS_RF                                                    0x10000
    uint64_t vm                                                      : 1;
#define RFLAGS_VM                                                    0x20000
    uint64_t ac                                                      : 1;
#define RFLAGS_AC                                                    0x40000
    uint64_t vif                                                     : 1;
#define RFLAGS_VIF                                                   0x80000
    uint64_t vip                                                     : 1;
#define RFLAGS_VIP                                                   0x100000
    uint64_t id                                                      : 1;
#define RFLAGS_ID                                                    0x200000
    uint64_t reserved_63_22                                          : 42;
#define RFLAGS_RESERVED_63_22                                        0xFFFFFFFFFFC00000
  };

  uint64_t Flags;
} rflags;

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint16_t attributes;
  uint32_t limit;
  uint64_t base;
} fs_gs_segment_register;
#pragma pack(pop)

/**
 * @}
 */

/**
 * @defgroup paging \
 *           AMD64 long-mode page-translation-table entries (4-level and 5-level paging), nested page-table (NPT) entries,
 *           and paging enums. For memory encryption (SME/SEV/SEV-SNP), the C-bit position is reported by CPUID
 *           Fn8000_001F[EBX] within the physical-address field
 * @{
 */
typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PML5E_P                                                      0x01
    uint64_t rw                                                      : 1;
#define PML5E_RW                                                     0x02
    uint64_t us                                                      : 1;
#define PML5E_US                                                     0x04
    uint64_t pwt                                                     : 1;
#define PML5E_PWT                                                    0x08
    uint64_t pcd                                                     : 1;
#define PML5E_PCD                                                    0x10
    uint64_t a                                                       : 1;
#define PML5E_A                                                      0x20
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
#define PML5E_SW                                                     0xE00
    uint64_t physical_address                                        : 40;
#define PML5E_PHYSICAL_ADDRESS                                       0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define PML5E_AVAILABLE                                              0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define PML5E_NX                                                     0x8000000000000000
  };

  uint64_t Flags;
} pml5e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PML4E_P                                                      0x01
    uint64_t rw                                                      : 1;
#define PML4E_RW                                                     0x02
    uint64_t us                                                      : 1;
#define PML4E_US                                                     0x04
    uint64_t pwt                                                     : 1;
#define PML4E_PWT                                                    0x08
    uint64_t pcd                                                     : 1;
#define PML4E_PCD                                                    0x10
    uint64_t a                                                       : 1;
#define PML4E_A                                                      0x20
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
#define PML4E_SW                                                     0xE00
    uint64_t physical_address                                        : 40;
#define PML4E_PHYSICAL_ADDRESS                                       0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define PML4E_AVAILABLE                                              0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define PML4E_NX                                                     0x8000000000000000
  };

  uint64_t Flags;
} pml4e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PDPE_1G_P                                                    0x01
    uint64_t rw                                                      : 1;
#define PDPE_1G_RW                                                   0x02
    uint64_t us                                                      : 1;
#define PDPE_1G_US                                                   0x04
    uint64_t pwt                                                     : 1;
#define PDPE_1G_PWT                                                  0x08
    uint64_t pcd                                                     : 1;
#define PDPE_1G_PCD                                                  0x10
    uint64_t a                                                       : 1;
#define PDPE_1G_A                                                    0x20
    uint64_t d                                                       : 1;
#define PDPE_1G_D                                                    0x40
    uint64_t ps                                                      : 1;
#define PDPE_1G_PS                                                   0x80
    uint64_t g                                                       : 1;
#define PDPE_1G_G                                                    0x100
    uint64_t sw                                                      : 3;
#define PDPE_1G_SW                                                   0xE00
    uint64_t pat                                                     : 1;
#define PDPE_1G_PAT                                                  0x1000
    uint64_t reserved_1                                              : 17;
    uint64_t physical_address                                        : 22;
#define PDPE_1G_PHYSICAL_ADDRESS                                     0xFFFFFC0000000
    uint64_t available                                               : 7;
#define PDPE_1G_AVAILABLE                                            0x7F0000000000000
    uint64_t protection_key                                          : 4;
#define PDPE_1G_PROTECTION_KEY                                       0x7800000000000000
    uint64_t nx                                                      : 1;
#define PDPE_1G_NX                                                   0x8000000000000000
  };

  uint64_t Flags;
} pdpe_1g;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PDPE_TABLE_P                                                 0x01
    uint64_t rw                                                      : 1;
#define PDPE_TABLE_RW                                                0x02
    uint64_t us                                                      : 1;
#define PDPE_TABLE_US                                                0x04
    uint64_t pwt                                                     : 1;
#define PDPE_TABLE_PWT                                               0x08
    uint64_t pcd                                                     : 1;
#define PDPE_TABLE_PCD                                               0x10
    uint64_t a                                                       : 1;
#define PDPE_TABLE_A                                                 0x20
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
#define PDPE_TABLE_PS                                                0x80
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
#define PDPE_TABLE_SW                                                0xE00
    uint64_t physical_address                                        : 40;
#define PDPE_TABLE_PHYSICAL_ADDRESS                                  0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define PDPE_TABLE_AVAILABLE                                         0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define PDPE_TABLE_NX                                                0x8000000000000000
  };

  uint64_t Flags;
} pdpe_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PDPE_P                                                       0x01
    uint64_t rw                                                      : 1;
#define PDPE_RW                                                      0x02
    uint64_t us                                                      : 1;
#define PDPE_US                                                      0x04
    uint64_t pwt                                                     : 1;
#define PDPE_PWT                                                     0x08
    uint64_t pcd                                                     : 1;
#define PDPE_PCD                                                     0x10
    uint64_t a                                                       : 1;
#define PDPE_A                                                       0x20
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
#define PDPE_PS                                                      0x80
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
#define PDPE_SW                                                      0xE00
    uint64_t physical_address                                        : 40;
#define PDPE_PHYSICAL_ADDRESS                                        0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define PDPE_AVAILABLE                                               0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define PDPE_NX                                                      0x8000000000000000
  };

  uint64_t Flags;
} pdpe;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PDE_2M_P                                                     0x01
    uint64_t rw                                                      : 1;
#define PDE_2M_RW                                                    0x02
    uint64_t us                                                      : 1;
#define PDE_2M_US                                                    0x04
    uint64_t pwt                                                     : 1;
#define PDE_2M_PWT                                                   0x08
    uint64_t pcd                                                     : 1;
#define PDE_2M_PCD                                                   0x10
    uint64_t a                                                       : 1;
#define PDE_2M_A                                                     0x20
    uint64_t d                                                       : 1;
#define PDE_2M_D                                                     0x40
    uint64_t ps                                                      : 1;
#define PDE_2M_PS                                                    0x80
    uint64_t g                                                       : 1;
#define PDE_2M_G                                                     0x100
    uint64_t sw                                                      : 3;
#define PDE_2M_SW                                                    0xE00
    uint64_t pat                                                     : 1;
#define PDE_2M_PAT                                                   0x1000
    uint64_t reserved_1                                              : 8;
    uint64_t physical_address                                        : 31;
#define PDE_2M_PHYSICAL_ADDRESS                                      0xFFFFFFFE00000
    uint64_t available                                               : 7;
#define PDE_2M_AVAILABLE                                             0x7F0000000000000
    uint64_t protection_key                                          : 4;
#define PDE_2M_PROTECTION_KEY                                        0x7800000000000000
    uint64_t nx                                                      : 1;
#define PDE_2M_NX                                                    0x8000000000000000
  };

  uint64_t Flags;
} pde_2m;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PDE_TABLE_P                                                  0x01
    uint64_t rw                                                      : 1;
#define PDE_TABLE_RW                                                 0x02
    uint64_t us                                                      : 1;
#define PDE_TABLE_US                                                 0x04
    uint64_t pwt                                                     : 1;
#define PDE_TABLE_PWT                                                0x08
    uint64_t pcd                                                     : 1;
#define PDE_TABLE_PCD                                                0x10
    uint64_t a                                                       : 1;
#define PDE_TABLE_A                                                  0x20
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
#define PDE_TABLE_PS                                                 0x80
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
#define PDE_TABLE_SW                                                 0xE00
    uint64_t physical_address                                        : 40;
#define PDE_TABLE_PHYSICAL_ADDRESS                                   0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define PDE_TABLE_AVAILABLE                                          0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define PDE_TABLE_NX                                                 0x8000000000000000
  };

  uint64_t Flags;
} pde_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PDE_P                                                        0x01
    uint64_t rw                                                      : 1;
#define PDE_RW                                                       0x02
    uint64_t us                                                      : 1;
#define PDE_US                                                       0x04
    uint64_t pwt                                                     : 1;
#define PDE_PWT                                                      0x08
    uint64_t pcd                                                     : 1;
#define PDE_PCD                                                      0x10
    uint64_t a                                                       : 1;
#define PDE_A                                                        0x20
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
#define PDE_PS                                                       0x80
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
#define PDE_SW                                                       0xE00
    uint64_t physical_address                                        : 40;
#define PDE_PHYSICAL_ADDRESS                                         0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define PDE_AVAILABLE                                                0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define PDE_NX                                                       0x8000000000000000
  };

  uint64_t Flags;
} pde;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define PTE_P                                                        0x01
    uint64_t rw                                                      : 1;
#define PTE_RW                                                       0x02
    uint64_t us                                                      : 1;
#define PTE_US                                                       0x04
    uint64_t pwt                                                     : 1;
#define PTE_PWT                                                      0x08
    uint64_t pcd                                                     : 1;
#define PTE_PCD                                                      0x10
    uint64_t a                                                       : 1;
#define PTE_A                                                        0x20
    uint64_t d                                                       : 1;
#define PTE_D                                                        0x40
    uint64_t pat                                                     : 1;
#define PTE_PAT                                                      0x80
    uint64_t g                                                       : 1;
#define PTE_G                                                        0x100
    uint64_t sw                                                      : 3;
#define PTE_SW                                                       0xE00
    uint64_t physical_address                                        : 40;
#define PTE_PHYSICAL_ADDRESS                                         0xFFFFFFFFFF000
    uint64_t available                                               : 7;
#define PTE_AVAILABLE                                                0x7F0000000000000
    uint64_t protection_key                                          : 4;
#define PTE_PROTECTION_KEY                                           0x7800000000000000
    uint64_t nx                                                      : 1;
#define PTE_NX                                                       0x8000000000000000
  };

  uint64_t Flags;
} pte;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PML5E_P                                                  0x01
    uint64_t rw                                                      : 1;
#define NPT_PML5E_RW                                                 0x02
    uint64_t us                                                      : 1;
#define NPT_PML5E_US                                                 0x04
    uint64_t pwt                                                     : 1;
#define NPT_PML5E_PWT                                                0x08
    uint64_t pcd                                                     : 1;
#define NPT_PML5E_PCD                                                0x10
    uint64_t a                                                       : 1;
#define NPT_PML5E_A                                                  0x20
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
#define NPT_PML5E_SW                                                 0xE00
    uint64_t physical_address                                        : 40;
#define NPT_PML5E_PHYSICAL_ADDRESS                                   0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define NPT_PML5E_AVAILABLE                                          0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define NPT_PML5E_NX                                                 0x8000000000000000
  };

  uint64_t Flags;
} npt_pml5e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PML4E_P                                                  0x01
    uint64_t rw                                                      : 1;
#define NPT_PML4E_RW                                                 0x02
    uint64_t us                                                      : 1;
#define NPT_PML4E_US                                                 0x04
    uint64_t pwt                                                     : 1;
#define NPT_PML4E_PWT                                                0x08
    uint64_t pcd                                                     : 1;
#define NPT_PML4E_PCD                                                0x10
    uint64_t a                                                       : 1;
#define NPT_PML4E_A                                                  0x20
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
#define NPT_PML4E_SW                                                 0xE00
    uint64_t physical_address                                        : 40;
#define NPT_PML4E_PHYSICAL_ADDRESS                                   0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define NPT_PML4E_AVAILABLE                                          0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define NPT_PML4E_NX                                                 0x8000000000000000
  };

  uint64_t Flags;
} npt_pml4e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PDPE_1G_P                                                0x01
    uint64_t rw                                                      : 1;
#define NPT_PDPE_1G_RW                                               0x02
    uint64_t us                                                      : 1;
#define NPT_PDPE_1G_US                                               0x04
    uint64_t pwt                                                     : 1;
#define NPT_PDPE_1G_PWT                                              0x08
    uint64_t pcd                                                     : 1;
#define NPT_PDPE_1G_PCD                                              0x10
    uint64_t a                                                       : 1;
#define NPT_PDPE_1G_A                                                0x20
    uint64_t d                                                       : 1;
#define NPT_PDPE_1G_D                                                0x40
    uint64_t ps                                                      : 1;
#define NPT_PDPE_1G_PS                                               0x80
    uint64_t g                                                       : 1;
#define NPT_PDPE_1G_G                                                0x100
    uint64_t sw                                                      : 3;
#define NPT_PDPE_1G_SW                                               0xE00
    uint64_t pat                                                     : 1;
#define NPT_PDPE_1G_PAT                                              0x1000
    uint64_t reserved_1                                              : 17;
    uint64_t physical_address                                        : 22;
#define NPT_PDPE_1G_PHYSICAL_ADDRESS                                 0xFFFFFC0000000
    uint64_t available                                               : 5;
#define NPT_PDPE_1G_AVAILABLE                                        0x1F0000000000000
    uint64_t vpw                                                     : 1;
#define NPT_PDPE_1G_VPW                                              0x200000000000000
    uint64_t pw                                                      : 1;
#define NPT_PDPE_1G_PW                                               0x400000000000000
    uint64_t protection_key                                          : 4;
#define NPT_PDPE_1G_PROTECTION_KEY                                   0x7800000000000000
    uint64_t nx                                                      : 1;
#define NPT_PDPE_1G_NX                                               0x8000000000000000
  };

  uint64_t Flags;
} npt_pdpe_1g;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PDPE_TABLE_P                                             0x01
    uint64_t rw                                                      : 1;
#define NPT_PDPE_TABLE_RW                                            0x02
    uint64_t us                                                      : 1;
#define NPT_PDPE_TABLE_US                                            0x04
    uint64_t pwt                                                     : 1;
#define NPT_PDPE_TABLE_PWT                                           0x08
    uint64_t pcd                                                     : 1;
#define NPT_PDPE_TABLE_PCD                                           0x10
    uint64_t a                                                       : 1;
#define NPT_PDPE_TABLE_A                                             0x20
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
#define NPT_PDPE_TABLE_PS                                            0x80
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
#define NPT_PDPE_TABLE_SW                                            0xE00
    uint64_t physical_address                                        : 40;
#define NPT_PDPE_TABLE_PHYSICAL_ADDRESS                              0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define NPT_PDPE_TABLE_AVAILABLE                                     0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define NPT_PDPE_TABLE_NX                                            0x8000000000000000
  };

  uint64_t Flags;
} npt_pdpe_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PDE_2M_P                                                 0x01
    uint64_t rw                                                      : 1;
#define NPT_PDE_2M_RW                                                0x02
    uint64_t us                                                      : 1;
#define NPT_PDE_2M_US                                                0x04
    uint64_t pwt                                                     : 1;
#define NPT_PDE_2M_PWT                                               0x08
    uint64_t pcd                                                     : 1;
#define NPT_PDE_2M_PCD                                               0x10
    uint64_t a                                                       : 1;
#define NPT_PDE_2M_A                                                 0x20
    uint64_t d                                                       : 1;
#define NPT_PDE_2M_D                                                 0x40
    uint64_t ps                                                      : 1;
#define NPT_PDE_2M_PS                                                0x80
    uint64_t g                                                       : 1;
#define NPT_PDE_2M_G                                                 0x100
    uint64_t sw                                                      : 3;
#define NPT_PDE_2M_SW                                                0xE00
    uint64_t pat                                                     : 1;
#define NPT_PDE_2M_PAT                                               0x1000
    uint64_t reserved_1                                              : 8;
    uint64_t physical_address                                        : 31;
#define NPT_PDE_2M_PHYSICAL_ADDRESS                                  0xFFFFFFFE00000
    uint64_t available                                               : 5;
#define NPT_PDE_2M_AVAILABLE                                         0x1F0000000000000
    uint64_t vpw                                                     : 1;
#define NPT_PDE_2M_VPW                                               0x200000000000000
    uint64_t pw                                                      : 1;
#define NPT_PDE_2M_PW                                                0x400000000000000
    uint64_t protection_key                                          : 4;
#define NPT_PDE_2M_PROTECTION_KEY                                    0x7800000000000000
    uint64_t nx                                                      : 1;
#define NPT_PDE_2M_NX                                                0x8000000000000000
  };

  uint64_t Flags;
} npt_pde_2m;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PDE_TABLE_P                                              0x01
    uint64_t rw                                                      : 1;
#define NPT_PDE_TABLE_RW                                             0x02
    uint64_t us                                                      : 1;
#define NPT_PDE_TABLE_US                                             0x04
    uint64_t pwt                                                     : 1;
#define NPT_PDE_TABLE_PWT                                            0x08
    uint64_t pcd                                                     : 1;
#define NPT_PDE_TABLE_PCD                                            0x10
    uint64_t a                                                       : 1;
#define NPT_PDE_TABLE_A                                              0x20
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
#define NPT_PDE_TABLE_PS                                             0x80
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
#define NPT_PDE_TABLE_SW                                             0xE00
    uint64_t physical_address                                        : 40;
#define NPT_PDE_TABLE_PHYSICAL_ADDRESS                               0xFFFFFFFFFF000
    uint64_t available                                               : 11;
#define NPT_PDE_TABLE_AVAILABLE                                      0x7FF0000000000000
    uint64_t nx                                                      : 1;
#define NPT_PDE_TABLE_NX                                             0x8000000000000000
  };

  uint64_t Flags;
} npt_pde_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define NPT_PTE_P                                                    0x01
    uint64_t rw                                                      : 1;
#define NPT_PTE_RW                                                   0x02
    uint64_t us                                                      : 1;
#define NPT_PTE_US                                                   0x04
    uint64_t pwt                                                     : 1;
#define NPT_PTE_PWT                                                  0x08
    uint64_t pcd                                                     : 1;
#define NPT_PTE_PCD                                                  0x10
    uint64_t a                                                       : 1;
#define NPT_PTE_A                                                    0x20
    uint64_t d                                                       : 1;
#define NPT_PTE_D                                                    0x40
    uint64_t pat                                                     : 1;
#define NPT_PTE_PAT                                                  0x80
    uint64_t g                                                       : 1;
#define NPT_PTE_G                                                    0x100
    uint64_t sw                                                      : 3;
#define NPT_PTE_SW                                                   0xE00
    uint64_t physical_address                                        : 40;
#define NPT_PTE_PHYSICAL_ADDRESS                                     0xFFFFFFFFFF000
    uint64_t available                                               : 5;
#define NPT_PTE_AVAILABLE                                            0x1F0000000000000
    uint64_t vpw                                                     : 1;
#define NPT_PTE_VPW                                                  0x200000000000000
    uint64_t pw                                                      : 1;
#define NPT_PTE_PW                                                   0x400000000000000
    uint64_t protection_key                                          : 4;
#define NPT_PTE_PROTECTION_KEY                                       0x7800000000000000
    uint64_t nx                                                      : 1;
#define NPT_PTE_NX                                                   0x8000000000000000
  };

  uint64_t Flags;
} npt_pte;

#define LEGACY                                                       0x00000000
#define PAE                                                          0x00000001
#define LONG_4LEVEL                                                  0x00000002
#define LONG_5LEVEL                                                  0x00000003
#define NPT                                                          0x00000004

#define PAGE_SIZE_SIZE_4K                                            0x00001000
#define PAGE_SIZE_SIZE_2M                                            0x00200000
#define PAGE_SIZE_SIZE_1G                                            0x40000000

/**
 * @}
 */

/**
 * @defgroup descriptors \
 *           Protected-mode segmentation: segment selectors, legacy and long-mode segment descriptors (LDT/TSS),
 *           call/interrupt/trap/task gate descriptors, and descriptor-table/task registers
 * @{
 */
typedef union {
  struct {
    uint16_t rpl                                                     : 2;
#define SEGMENT_SELECTOR_RPL                                         0x03
    uint16_t ti                                                      : 1;
#define SEGMENT_SELECTOR_TI                                          0x04
    uint16_t index                                                   : 13;
#define SEGMENT_SELECTOR_INDEX                                       0xFFF8
  };

  uint16_t Flags;
} segment_selector;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define SEGMENT_DESCRIPTOR_LIMIT_LOW                                 0xFFFF
    uint64_t base_low                                                : 16;
#define SEGMENT_DESCRIPTOR_BASE_LOW                                  0xFFFF0000
    uint64_t base_mid                                                : 8;
#define SEGMENT_DESCRIPTOR_BASE_MID                                  0xFF00000000
    uint64_t type                                                    : 4;
#define SEGMENT_DESCRIPTOR_TYPE                                      0xF0000000000
    uint64_t s                                                       : 1;
#define SEGMENT_DESCRIPTOR_S                                         0x100000000000
    uint64_t dpl                                                     : 2;
#define SEGMENT_DESCRIPTOR_DPL                                       0x600000000000
    uint64_t p                                                       : 1;
#define SEGMENT_DESCRIPTOR_P                                         0x800000000000
    uint64_t limit_high                                              : 4;
#define SEGMENT_DESCRIPTOR_LIMIT_HIGH                                0xF000000000000
    uint64_t avl                                                     : 1;
#define SEGMENT_DESCRIPTOR_AVL                                       0x10000000000000
    uint64_t l                                                       : 1;
#define SEGMENT_DESCRIPTOR_L                                         0x20000000000000
    uint64_t d_b                                                     : 1;
#define SEGMENT_DESCRIPTOR_D_B                                       0x40000000000000
    uint64_t g                                                       : 1;
#define SEGMENT_DESCRIPTOR_G                                         0x80000000000000
    uint64_t base_high                                               : 8;
#define SEGMENT_DESCRIPTOR_BASE_HIGH                                 0xFF00000000000000
  };

  uint64_t Flags;
} segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define CODE_SEGMENT_DESCRIPTOR_LIMIT_LOW                            0xFFFF
    uint64_t base_low                                                : 16;
#define CODE_SEGMENT_DESCRIPTOR_BASE_LOW                             0xFFFF0000
    uint64_t base_mid                                                : 8;
#define CODE_SEGMENT_DESCRIPTOR_BASE_MID                             0xFF00000000
    uint64_t a                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_A                                    0x10000000000
    uint64_t r                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_R                                    0x20000000000
    uint64_t c                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_C                                    0x40000000000
    uint64_t code                                                    : 1;
#define CODE_SEGMENT_DESCRIPTOR_CODE                                 0x80000000000
    uint64_t s                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_S                                    0x100000000000
    uint64_t dpl                                                     : 2;
#define CODE_SEGMENT_DESCRIPTOR_DPL                                  0x600000000000
    uint64_t p                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_P                                    0x800000000000
    uint64_t limit_high                                              : 4;
#define CODE_SEGMENT_DESCRIPTOR_LIMIT_HIGH                           0xF000000000000
    uint64_t avl                                                     : 1;
#define CODE_SEGMENT_DESCRIPTOR_AVL                                  0x10000000000000
    uint64_t l                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_L                                    0x20000000000000
    uint64_t d                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_D                                    0x40000000000000
    uint64_t g                                                       : 1;
#define CODE_SEGMENT_DESCRIPTOR_G                                    0x80000000000000
    uint64_t base_high                                               : 8;
#define CODE_SEGMENT_DESCRIPTOR_BASE_HIGH                            0xFF00000000000000
  };

  uint64_t Flags;
} code_segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define DATA_SEGMENT_DESCRIPTOR_LIMIT_LOW                            0xFFFF
    uint64_t base_low                                                : 16;
#define DATA_SEGMENT_DESCRIPTOR_BASE_LOW                             0xFFFF0000
    uint64_t base_mid                                                : 8;
#define DATA_SEGMENT_DESCRIPTOR_BASE_MID                             0xFF00000000
    uint64_t a                                                       : 1;
#define DATA_SEGMENT_DESCRIPTOR_A                                    0x10000000000
    uint64_t w                                                       : 1;
#define DATA_SEGMENT_DESCRIPTOR_W                                    0x20000000000
    uint64_t e                                                       : 1;
#define DATA_SEGMENT_DESCRIPTOR_E                                    0x40000000000
    uint64_t data                                                    : 1;
#define DATA_SEGMENT_DESCRIPTOR_DATA                                 0x80000000000
    uint64_t s                                                       : 1;
#define DATA_SEGMENT_DESCRIPTOR_S                                    0x100000000000
    uint64_t dpl                                                     : 2;
#define DATA_SEGMENT_DESCRIPTOR_DPL                                  0x600000000000
    uint64_t p                                                       : 1;
#define DATA_SEGMENT_DESCRIPTOR_P                                    0x800000000000
    uint64_t limit_high                                              : 4;
#define DATA_SEGMENT_DESCRIPTOR_LIMIT_HIGH                           0xF000000000000
    uint64_t avl                                                     : 1;
#define DATA_SEGMENT_DESCRIPTOR_AVL                                  0x10000000000000
    uint64_t reserved                                                : 1;
#define DATA_SEGMENT_DESCRIPTOR_RESERVED                             0x20000000000000
    uint64_t d_b                                                     : 1;
#define DATA_SEGMENT_DESCRIPTOR_D_B                                  0x40000000000000
    uint64_t g                                                       : 1;
#define DATA_SEGMENT_DESCRIPTOR_G                                    0x80000000000000
    uint64_t base_high                                               : 8;
#define DATA_SEGMENT_DESCRIPTOR_BASE_HIGH                            0xFF00000000000000
  };

  uint64_t Flags;
} data_segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define SYSTEM_SEGMENT_DESCRIPTOR_LIMIT_LOW                          0xFFFF
    uint64_t base_low                                                : 16;
#define SYSTEM_SEGMENT_DESCRIPTOR_BASE_LOW                           0xFFFF0000
    uint64_t base_mid                                                : 8;
#define SYSTEM_SEGMENT_DESCRIPTOR_BASE_MID                           0xFF00000000
    uint64_t type                                                    : 4;
#define SYSTEM_SEGMENT_DESCRIPTOR_TYPE                               0xF0000000000
    uint64_t s                                                       : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_S                                  0x100000000000
    uint64_t dpl                                                     : 2;
#define SYSTEM_SEGMENT_DESCRIPTOR_DPL                                0x600000000000
    uint64_t p                                                       : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_P                                  0x800000000000
    uint64_t limit_high                                              : 4;
#define SYSTEM_SEGMENT_DESCRIPTOR_LIMIT_HIGH                         0xF000000000000
    uint64_t avl                                                     : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_AVL                                0x10000000000000
    uint64_t reserved                                                : 2;
#define SYSTEM_SEGMENT_DESCRIPTOR_RESERVED                           0x60000000000000
    uint64_t g                                                       : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_G                                  0x80000000000000
    uint64_t base_high                                               : 8;
#define SYSTEM_SEGMENT_DESCRIPTOR_BASE_HIGH                          0xFF00000000000000
  };

  uint64_t Flags;
} system_segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define LDT_DESCRIPTOR_LIMIT_LOW                                     0xFFFF
    uint64_t base_low                                                : 16;
#define LDT_DESCRIPTOR_BASE_LOW                                      0xFFFF0000
    uint64_t base_mid                                                : 8;
#define LDT_DESCRIPTOR_BASE_MID                                      0xFF00000000
    uint64_t type                                                    : 4;
#define LDT_DESCRIPTOR_TYPE                                          0xF0000000000
    uint64_t s                                                       : 1;
#define LDT_DESCRIPTOR_S                                             0x100000000000
    uint64_t dpl                                                     : 2;
#define LDT_DESCRIPTOR_DPL                                           0x600000000000
    uint64_t p                                                       : 1;
#define LDT_DESCRIPTOR_P                                             0x800000000000
    uint64_t limit_high                                              : 4;
#define LDT_DESCRIPTOR_LIMIT_HIGH                                    0xF000000000000
    uint64_t avl                                                     : 1;
#define LDT_DESCRIPTOR_AVL                                           0x10000000000000
    uint64_t reserved                                                : 2;
#define LDT_DESCRIPTOR_RESERVED                                      0x60000000000000
    uint64_t g                                                       : 1;
#define LDT_DESCRIPTOR_G                                             0x80000000000000
    uint64_t base_high                                               : 8;
#define LDT_DESCRIPTOR_BASE_HIGH                                     0xFF00000000000000
  };

  uint64_t Flags;
} ldt_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define TSS_DESCRIPTOR_LIMIT_LOW                                     0xFFFF
    uint64_t base_low                                                : 16;
#define TSS_DESCRIPTOR_BASE_LOW                                      0xFFFF0000
    uint64_t base_mid                                                : 8;
#define TSS_DESCRIPTOR_BASE_MID                                      0xFF00000000
    uint64_t type                                                    : 4;
#define TSS_DESCRIPTOR_TYPE                                          0xF0000000000
    uint64_t s                                                       : 1;
#define TSS_DESCRIPTOR_S                                             0x100000000000
    uint64_t dpl                                                     : 2;
#define TSS_DESCRIPTOR_DPL                                           0x600000000000
    uint64_t p                                                       : 1;
#define TSS_DESCRIPTOR_P                                             0x800000000000
    uint64_t limit_high                                              : 4;
#define TSS_DESCRIPTOR_LIMIT_HIGH                                    0xF000000000000
    uint64_t avl                                                     : 1;
#define TSS_DESCRIPTOR_AVL                                           0x10000000000000
    uint64_t reserved                                                : 2;
#define TSS_DESCRIPTOR_RESERVED                                      0x60000000000000
    uint64_t g                                                       : 1;
#define TSS_DESCRIPTOR_G                                             0x80000000000000
    uint64_t base_high                                               : 8;
#define TSS_DESCRIPTOR_BASE_HIGH                                     0xFF00000000000000
  };

  uint64_t Flags;
} tss_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_LIMIT_LOW                   0xFFFF
    uint64_t base_low                                                : 16;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_BASE_LOW                    0xFFFF0000
    uint64_t base_mid                                                : 8;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_BASE_MID                    0xFF00000000
    uint64_t type                                                    : 4;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_TYPE                        0xF0000000000
    uint64_t s                                                       : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_S                           0x100000000000
    uint64_t dpl                                                     : 2;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_DPL                         0x600000000000
    uint64_t p                                                       : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_P                           0x800000000000
    uint64_t limit_high                                              : 4;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_LIMIT_HIGH                  0xF000000000000
    uint64_t avl                                                     : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_AVL                         0x10000000000000
    uint64_t reserved                                                : 2;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_RESERVED                    0x60000000000000
    uint64_t g                                                       : 1;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_G                           0x80000000000000
    uint64_t base_high                                               : 8;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_LOW_BASE_HIGH                   0xFF00000000000000
  };

  uint64_t Flags;
} system_segment_descriptor_64_low;

typedef union {
  struct {
    uint64_t base_upper                                              : 32;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_HIGH_BASE_UPPER                 0xFFFFFFFF
    uint64_t reserved0                                               : 8;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_HIGH_RESERVED0                  0xFF00000000
    uint64_t zero                                                    : 5;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_HIGH_ZERO                       0x1F0000000000
    uint64_t reserved1                                               : 19;
#define SYSTEM_SEGMENT_DESCRIPTOR_64_HIGH_RESERVED1                  0xFFFFE00000000000
  };

  uint64_t Flags;
} system_segment_descriptor_64_high;

#pragma pack(push, 1)
typedef struct {
  uint64_t low;
  uint64_t high;
} system_segment_descriptor_64;
#pragma pack(pop)

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
#define CALL_GATE_DESCRIPTOR_OFFSET_LOW                              0xFFFF
    uint64_t selector                                                : 16;
#define CALL_GATE_DESCRIPTOR_SELECTOR                                0xFFFF0000
    uint64_t param_count                                             : 5;
#define CALL_GATE_DESCRIPTOR_PARAM_COUNT                             0x1F00000000
    uint64_t reserved                                                : 3;
#define CALL_GATE_DESCRIPTOR_RESERVED                                0xE000000000
    uint64_t type                                                    : 4;
#define CALL_GATE_DESCRIPTOR_TYPE                                    0xF0000000000
    uint64_t s                                                       : 1;
#define CALL_GATE_DESCRIPTOR_S                                       0x100000000000
    uint64_t dpl                                                     : 2;
#define CALL_GATE_DESCRIPTOR_DPL                                     0x600000000000
    uint64_t p                                                       : 1;
#define CALL_GATE_DESCRIPTOR_P                                       0x800000000000
    uint64_t offset_high                                             : 16;
#define CALL_GATE_DESCRIPTOR_OFFSET_HIGH                             0xFFFF000000000000
  };

  uint64_t Flags;
} call_gate_descriptor;

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
#define INTERRUPT_GATE_DESCRIPTOR_OFFSET_LOW                         0xFFFF
    uint64_t selector                                                : 16;
#define INTERRUPT_GATE_DESCRIPTOR_SELECTOR                           0xFFFF0000
    uint64_t reserved                                                : 8;
#define INTERRUPT_GATE_DESCRIPTOR_RESERVED                           0xFF00000000
    uint64_t type                                                    : 4;
#define INTERRUPT_GATE_DESCRIPTOR_TYPE                               0xF0000000000
    uint64_t s                                                       : 1;
#define INTERRUPT_GATE_DESCRIPTOR_S                                  0x100000000000
    uint64_t dpl                                                     : 2;
#define INTERRUPT_GATE_DESCRIPTOR_DPL                                0x600000000000
    uint64_t p                                                       : 1;
#define INTERRUPT_GATE_DESCRIPTOR_P                                  0x800000000000
    uint64_t offset_high                                             : 16;
#define INTERRUPT_GATE_DESCRIPTOR_OFFSET_HIGH                        0xFFFF000000000000
  };

  uint64_t Flags;
} interrupt_gate_descriptor;

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
#define TRAP_GATE_DESCRIPTOR_OFFSET_LOW                              0xFFFF
    uint64_t selector                                                : 16;
#define TRAP_GATE_DESCRIPTOR_SELECTOR                                0xFFFF0000
    uint64_t reserved                                                : 8;
#define TRAP_GATE_DESCRIPTOR_RESERVED                                0xFF00000000
    uint64_t type                                                    : 4;
#define TRAP_GATE_DESCRIPTOR_TYPE                                    0xF0000000000
    uint64_t s                                                       : 1;
#define TRAP_GATE_DESCRIPTOR_S                                       0x100000000000
    uint64_t dpl                                                     : 2;
#define TRAP_GATE_DESCRIPTOR_DPL                                     0x600000000000
    uint64_t p                                                       : 1;
#define TRAP_GATE_DESCRIPTOR_P                                       0x800000000000
    uint64_t offset_high                                             : 16;
#define TRAP_GATE_DESCRIPTOR_OFFSET_HIGH                             0xFFFF000000000000
  };

  uint64_t Flags;
} trap_gate_descriptor;

typedef union {
  struct {
    uint64_t reserved_low                                            : 16;
#define TASK_GATE_DESCRIPTOR_RESERVED_LOW                            0xFFFF
    uint64_t tss_selector                                            : 16;
#define TASK_GATE_DESCRIPTOR_TSS_SELECTOR                            0xFFFF0000
    uint64_t reserved0                                               : 8;
#define TASK_GATE_DESCRIPTOR_RESERVED0                               0xFF00000000
    uint64_t type                                                    : 4;
#define TASK_GATE_DESCRIPTOR_TYPE                                    0xF0000000000
    uint64_t s                                                       : 1;
#define TASK_GATE_DESCRIPTOR_S                                       0x100000000000
    uint64_t dpl                                                     : 2;
#define TASK_GATE_DESCRIPTOR_DPL                                     0x600000000000
    uint64_t p                                                       : 1;
#define TASK_GATE_DESCRIPTOR_P                                       0x800000000000
    uint64_t reserved1                                               : 16;
#define TASK_GATE_DESCRIPTOR_RESERVED1                               0xFFFF000000000000
  };

  uint64_t Flags;
} task_gate_descriptor;

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
#define CALL_GATE_DESCRIPTOR_64_LOW_OFFSET_LOW                       0xFFFF
    uint64_t selector                                                : 16;
#define CALL_GATE_DESCRIPTOR_64_LOW_SELECTOR                         0xFFFF0000
    uint64_t reserved_count                                          : 5;
#define CALL_GATE_DESCRIPTOR_64_LOW_RESERVED_COUNT                   0x1F00000000
    uint64_t reserved                                                : 3;
#define CALL_GATE_DESCRIPTOR_64_LOW_RESERVED                         0xE000000000
    uint64_t type                                                    : 4;
#define CALL_GATE_DESCRIPTOR_64_LOW_TYPE                             0xF0000000000
    uint64_t s                                                       : 1;
#define CALL_GATE_DESCRIPTOR_64_LOW_S                                0x100000000000
    uint64_t dpl                                                     : 2;
#define CALL_GATE_DESCRIPTOR_64_LOW_DPL                              0x600000000000
    uint64_t p                                                       : 1;
#define CALL_GATE_DESCRIPTOR_64_LOW_P                                0x800000000000
    uint64_t offset_mid                                              : 16;
#define CALL_GATE_DESCRIPTOR_64_LOW_OFFSET_MID                       0xFFFF000000000000
  };

  uint64_t Flags;
} call_gate_descriptor_64_low;

typedef union {
  struct {
    uint64_t offset_high                                             : 32;
#define CALL_GATE_DESCRIPTOR_64_HIGH_OFFSET_HIGH                     0xFFFFFFFF
    uint64_t reserved0                                               : 8;
#define CALL_GATE_DESCRIPTOR_64_HIGH_RESERVED0                       0xFF00000000
    uint64_t zero                                                    : 5;
#define CALL_GATE_DESCRIPTOR_64_HIGH_ZERO                            0x1F0000000000
    uint64_t reserved1                                               : 19;
#define CALL_GATE_DESCRIPTOR_64_HIGH_RESERVED1                       0xFFFFE00000000000
  };

  uint64_t Flags;
} call_gate_descriptor_64_high;

#pragma pack(push, 1)
typedef struct {
  uint64_t low;
  uint64_t high;
} call_gate_descriptor_64;
#pragma pack(pop)

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_OFFSET_LOW                  0xFFFF
    uint64_t selector                                                : 16;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_SELECTOR                    0xFFFF0000
    uint64_t ist                                                     : 3;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_IST                         0x700000000
    uint64_t reserved0                                               : 5;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_RESERVED0                   0xF800000000
    uint64_t type                                                    : 4;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_TYPE                        0xF0000000000
    uint64_t s                                                       : 1;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_S                           0x100000000000
    uint64_t dpl                                                     : 2;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_DPL                         0x600000000000
    uint64_t p                                                       : 1;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_P                           0x800000000000
    uint64_t offset_mid                                              : 16;
#define INTERRUPT_GATE_DESCRIPTOR_64_LOW_OFFSET_MID                  0xFFFF000000000000
  };

  uint64_t Flags;
} interrupt_gate_descriptor_64_low;

typedef union {
  struct {
    uint64_t offset_high                                             : 32;
#define INTERRUPT_GATE_DESCRIPTOR_64_HIGH_OFFSET_HIGH                0xFFFFFFFF
    uint64_t reserved                                                : 32;
#define INTERRUPT_GATE_DESCRIPTOR_64_HIGH_RESERVED                   0xFFFFFFFF00000000
  };

  uint64_t Flags;
} interrupt_gate_descriptor_64_high;

#pragma pack(push, 1)
typedef struct {
  uint64_t low;
  uint64_t high;
} interrupt_gate_descriptor_64;
#pragma pack(pop)

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
#define TRAP_GATE_DESCRIPTOR_64_LOW_OFFSET_LOW                       0xFFFF
    uint64_t selector                                                : 16;
#define TRAP_GATE_DESCRIPTOR_64_LOW_SELECTOR                         0xFFFF0000
    uint64_t ist                                                     : 3;
#define TRAP_GATE_DESCRIPTOR_64_LOW_IST                              0x700000000
    uint64_t reserved0                                               : 5;
#define TRAP_GATE_DESCRIPTOR_64_LOW_RESERVED0                        0xF800000000
    uint64_t type                                                    : 4;
#define TRAP_GATE_DESCRIPTOR_64_LOW_TYPE                             0xF0000000000
    uint64_t s                                                       : 1;
#define TRAP_GATE_DESCRIPTOR_64_LOW_S                                0x100000000000
    uint64_t dpl                                                     : 2;
#define TRAP_GATE_DESCRIPTOR_64_LOW_DPL                              0x600000000000
    uint64_t p                                                       : 1;
#define TRAP_GATE_DESCRIPTOR_64_LOW_P                                0x800000000000
    uint64_t offset_mid                                              : 16;
#define TRAP_GATE_DESCRIPTOR_64_LOW_OFFSET_MID                       0xFFFF000000000000
  };

  uint64_t Flags;
} trap_gate_descriptor_64_low;

typedef union {
  struct {
    uint64_t offset_high                                             : 32;
#define TRAP_GATE_DESCRIPTOR_64_HIGH_OFFSET_HIGH                     0xFFFFFFFF
    uint64_t reserved                                                : 32;
#define TRAP_GATE_DESCRIPTOR_64_HIGH_RESERVED                        0xFFFFFFFF00000000
  };

  uint64_t Flags;
} trap_gate_descriptor_64_high;

#pragma pack(push, 1)
typedef struct {
  uint64_t low;
  uint64_t high;
} trap_gate_descriptor_64;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t limit;
  uint32_t base;
} gdtr;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t limit;
  uint64_t base;
} gdtr64;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t limit;
  uint32_t base;
} idtr;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t limit;
  uint64_t base;
} idtr64;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint32_t base;
  uint32_t limit;
  uint16_t attributes;
} ldtr_legacy;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint64_t base;
  uint32_t limit;
  uint16_t attributes;
} ldtr;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint32_t base;
  uint32_t limit;
  uint16_t attributes;
} tr_legacy;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint64_t base;
  uint32_t limit;
  uint16_t attributes;
} tr;
#pragma pack(pop)

#define DESCRIPTOR_TYPE_SYSTEM_RESERVED_0                            0x00000000
#define DESCRIPTOR_TYPE_TSS_16_AVAILABLE                             0x00000001
#define DESCRIPTOR_TYPE_LDT                                          0x00000002
#define DESCRIPTOR_TYPE_TSS_16_BUSY                                  0x00000003
#define DESCRIPTOR_TYPE_CALL_GATE_16                                 0x00000004
#define DESCRIPTOR_TYPE_TASK_GATE                                    0x00000005
#define DESCRIPTOR_TYPE_INTERRUPT_GATE_16                            0x00000006
#define DESCRIPTOR_TYPE_TRAP_GATE_16                                 0x00000007
#define DESCRIPTOR_TYPE_SYSTEM_RESERVED_8                            0x00000008
#define DESCRIPTOR_TYPE_TSS_32_AVAILABLE                             0x00000009
#define DESCRIPTOR_TYPE_SYSTEM_RESERVED_A                            0x0000000A
#define DESCRIPTOR_TYPE_TSS_32_BUSY                                  0x0000000B
#define DESCRIPTOR_TYPE_CALL_GATE_32                                 0x0000000C
#define DESCRIPTOR_TYPE_SYSTEM_RESERVED_D                            0x0000000D
#define DESCRIPTOR_TYPE_INTERRUPT_GATE_32                            0x0000000E
#define DESCRIPTOR_TYPE_TRAP_GATE_32                                 0x0000000F

#define SEGMENT_TYPE_DATA_READ_ONLY                                  0x00000000
#define SEGMENT_TYPE_DATA_READ_ONLY_ACCESSED                         0x00000001
#define SEGMENT_TYPE_DATA_READ_WRITE                                 0x00000002
#define SEGMENT_TYPE_DATA_READ_WRITE_ACCESSED                        0x00000003
#define SEGMENT_TYPE_DATA_EXPAND_DOWN_READ_ONLY                      0x00000004
#define SEGMENT_TYPE_DATA_EXPAND_DOWN_READ_ONLY_ACCESSED             0x00000005
#define SEGMENT_TYPE_DATA_EXPAND_DOWN_READ_WRITE                     0x00000006
#define SEGMENT_TYPE_DATA_EXPAND_DOWN_READ_WRITE_ACCESSED            0x00000007
#define SEGMENT_TYPE_CODE_EXECUTE_ONLY                               0x00000008
#define SEGMENT_TYPE_CODE_EXECUTE_ONLY_ACCESSED                      0x00000009
#define SEGMENT_TYPE_CODE_EXECUTE_READABLE                           0x0000000A
#define SEGMENT_TYPE_CODE_EXECUTE_READABLE_ACCESSED                  0x0000000B
#define SEGMENT_TYPE_CODE_CONFORMING_EXECUTE_ONLY                    0x0000000C
#define SEGMENT_TYPE_CODE_CONFORMING_EXECUTE_ONLY_ACCESSED           0x0000000D
#define SEGMENT_TYPE_CODE_CONFORMING_EXECUTE_READABLE                0x0000000E
#define SEGMENT_TYPE_CODE_CONFORMING_EXECUTE_READABLE_ACCESSED       0x0000000F

#define GATE_TYPE_CALL_GATE_16                                       0x00000004
#define GATE_TYPE_TASK_GATE                                          0x00000005
#define GATE_TYPE_INTERRUPT_GATE_16                                  0x00000006
#define GATE_TYPE_TRAP_GATE_16                                       0x00000007
#define GATE_TYPE_CALL_GATE_32_OR_64                                 0x0000000C
#define GATE_TYPE_INTERRUPT_GATE_32_OR_64                            0x0000000E
#define GATE_TYPE_TRAP_GATE_32_OR_64                                 0x0000000F

/**
 * @}
 */

/**
 * @defgroup exceptions \
 *           AMD64 exceptions and interrupts: vectors, classification, simultaneous priority groups, error-code bitfields,
 *           and long-mode interrupt/exception stack frames. Exceptions such as \#DB, \#DF, \#MF, \#AC, \#MC, and \#XF
 *           return no error code (\#DB status is in DR6; \#AC returns zero; \#DF returns zero)
 * @{
 */
#define EXCEPTION_VECTOR_DE                                          0x00000000
#define EXCEPTION_VECTOR_DB                                          0x00000001
#define EXCEPTION_VECTOR_NMI                                         0x00000002
#define EXCEPTION_VECTOR_BP                                          0x00000003
#define EXCEPTION_VECTOR_OF                                          0x00000004
#define EXCEPTION_VECTOR_BR                                          0x00000005
#define EXCEPTION_VECTOR_UD                                          0x00000006
#define EXCEPTION_VECTOR_NM                                          0x00000007
#define EXCEPTION_VECTOR_DF                                          0x00000008
#define EXCEPTION_VECTOR_COPROCESSOR_SEGMENT_OVERRUN                 0x00000009
#define EXCEPTION_VECTOR_TS                                          0x0000000A
#define EXCEPTION_VECTOR_NP                                          0x0000000B
#define EXCEPTION_VECTOR_SS                                          0x0000000C
#define EXCEPTION_VECTOR_GP                                          0x0000000D
#define EXCEPTION_VECTOR_PF                                          0x0000000E
#define EXCEPTION_VECTOR_RESERVED_15                                 0x0000000F
#define EXCEPTION_VECTOR_MF                                          0x00000010
#define EXCEPTION_VECTOR_AC                                          0x00000011
#define EXCEPTION_VECTOR_MC                                          0x00000012
#define EXCEPTION_VECTOR_XM                                          0x00000013
#define EXCEPTION_VECTOR_RESERVED_20                                 0x00000014
#define EXCEPTION_VECTOR_CP                                          0x00000015
#define EXCEPTION_VECTOR_RESERVED_22                                 0x00000016
#define EXCEPTION_VECTOR_RESERVED_23                                 0x00000017
#define EXCEPTION_VECTOR_RESERVED_24                                 0x00000018
#define EXCEPTION_VECTOR_RESERVED_25                                 0x00000019
#define EXCEPTION_VECTOR_RESERVED_26                                 0x0000001A
#define EXCEPTION_VECTOR_RESERVED_27                                 0x0000001B
#define EXCEPTION_VECTOR_HV                                          0x0000001C
#define EXCEPTION_VECTOR_VC                                          0x0000001D
#define EXCEPTION_VECTOR_SX                                          0x0000001E
#define EXCEPTION_VECTOR_RESERVED_31                                 0x0000001F

#define FAULT                                                        0x00000000
#define TRAP                                                         0x00000001
#define ABORT                                                        0x00000002
#define INTERRUPT                                                    0x00000003
#define BENIGN                                                       0x00000004
#define CONTRIBUTORY                                                 0x00000005
#define PAGE_FAULT                                                   0x00000006

#define EXCEPTION_PRIORITY_RESET                                     0x00000000
#define EXCEPTION_PRIORITY_MACHINE_CHECK_INIT_SMI_STPCLK             0x00000001
#define EXCEPTION_PRIORITY_DEBUG_BREAKPOINT_OR_SINGLE_STEP           0x00000002
#define EXCEPTION_PRIORITY_NMI                                       0x00000003
#define EXCEPTION_PRIORITY_EXTERNAL_INTERRUPT                        0x00000004
#define EXCEPTION_PRIORITY_INSTRUCTION_BREAKPOINT_OR_FETCH_FAULT     0x00000005
#define EXCEPTION_PRIORITY_DATA_ACCESS_OR_INSTRUCTION_FAULT          0x00000006
#define EXCEPTION_PRIORITY_FLOATING_POINT_OR_OTHER_FAULT             0x00000007

typedef union {
  struct {
    uint32_t p                                                       : 1;
#define PAGE_FAULT_ERROR_CODE_P                                      0x01
    uint32_t wr                                                      : 1;
#define PAGE_FAULT_ERROR_CODE_WR                                     0x02
    uint32_t us                                                      : 1;
#define PAGE_FAULT_ERROR_CODE_US                                     0x04
    uint32_t rsvd                                                    : 1;
#define PAGE_FAULT_ERROR_CODE_RSVD                                   0x08
    uint32_t id                                                      : 1;
#define PAGE_FAULT_ERROR_CODE_ID                                     0x10
    uint32_t pk                                                      : 1;
#define PAGE_FAULT_ERROR_CODE_PK                                     0x20
    uint32_t ss                                                      : 1;
#define PAGE_FAULT_ERROR_CODE_SS                                     0x40
    uint32_t gaat                                                    : 1;
#define PAGE_FAULT_ERROR_CODE_GAAT                                   0x80
    uint32_t reserved_1                                              : 23;
    uint32_t rmp                                                     : 1;
#define PAGE_FAULT_ERROR_CODE_RMP                                    0x80000000
  };

  uint32_t Flags;
} page_fault_error_code;

typedef union {
  struct {
    uint32_t ext                                                     : 1;
#define GENERAL_PROTECTION_ERROR_CODE_EXT                            0x01
    uint32_t idt                                                     : 1;
#define GENERAL_PROTECTION_ERROR_CODE_IDT                            0x02
    uint32_t ti                                                      : 1;
#define GENERAL_PROTECTION_ERROR_CODE_TI                             0x04
    uint32_t selector_index                                          : 13;
#define GENERAL_PROTECTION_ERROR_CODE_SELECTOR_INDEX                 0xFFF8
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} general_protection_error_code;

typedef union {
  struct {
    uint32_t error_code                                              : 15;
#define CONTROL_PROTECTION_ERROR_CODE_ERROR_CODE                     0x7FFF
    uint32_t reserved_1                                              : 17;
  };

  uint32_t Flags;
} control_protection_error_code;

typedef union {
  struct {
    uint32_t vmexit_code                                             : 32;
#define VMM_COMMUNICATION_ERROR_CODE_VMEXIT_CODE                     0xFFFFFFFF
  };

  uint32_t Flags;
} vmm_communication_error_code;

typedef union {
  struct {
    uint32_t error_code                                              : 32;
#define SECURITY_EXCEPTION_ERROR_CODE_ERROR_CODE                     0xFFFFFFFF
  };

  uint32_t Flags;
} security_exception_error_code;

#pragma pack(push, 1)
typedef struct {
  uint64_t rip;
  uint64_t cs;
  uint64_t rflags;
  uint64_t rsp;
  uint64_t ss;
} interrupt_stack_frame;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint64_t error_code;
  uint64_t rip;
  uint64_t cs;
  uint64_t rflags;
  uint64_t rsp;
  uint64_t ss;
} exception_stack_frame;
#pragma pack(pop)

/**
 * @}
 */

/**
 * @defgroup memory_typing \
 *           Memory typing definitions from AMD64 APM Volume 2, Chapter 7: Page-Attribute Table (PAT), MTRR capability and
 *           control registers, variable-range and fixed-range MTRR formats, extended fixed-range type-field encoding, I/O
 *           Range Registers (IORRs), and top-of-memory registers
 * @{
 */
typedef union {
  struct {
    uint64_t pa0                                                     : 3;
#define PAT_PA0                                                      0x07
    uint64_t reserved_1                                              : 5;
    uint64_t pa1                                                     : 3;
#define PAT_PA1                                                      0x700
    uint64_t reserved_2                                              : 5;
    uint64_t pa2                                                     : 3;
#define PAT_PA2                                                      0x70000
    uint64_t reserved_3                                              : 5;
    uint64_t pa3                                                     : 3;
#define PAT_PA3                                                      0x7000000
    uint64_t reserved_4                                              : 5;
    uint64_t pa4                                                     : 3;
#define PAT_PA4                                                      0x700000000
    uint64_t reserved_5                                              : 5;
    uint64_t pa5                                                     : 3;
#define PAT_PA5                                                      0x70000000000
    uint64_t reserved_6                                              : 5;
    uint64_t pa6                                                     : 3;
#define PAT_PA6                                                      0x7000000000000
    uint64_t reserved_7                                              : 5;
    uint64_t pa7                                                     : 3;
#define PAT_PA7                                                      0x700000000000000
    uint64_t reserved_8                                              : 5;
  };

  uint64_t Flags;
} pat;

#define UC                                                           0x00000000
#define WC                                                           0x00000001
#define WT                                                           0x00000004
#define WP                                                           0x00000005
#define WB                                                           0x00000006
#define UC_MINUS                                                     0x00000007

typedef union {
  struct {
    uint64_t vcnt                                                    : 8;
#define MTRR_CAP_VCNT                                                0xFF
    uint64_t fix                                                     : 1;
#define MTRR_CAP_FIX                                                 0x100
    uint64_t reserved_1                                              : 1;
    uint64_t wc                                                      : 1;
#define MTRR_CAP_WC                                                  0x400
    uint64_t reserved_2                                              : 53;
  };

  uint64_t Flags;
} mtrr_cap;

typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MTRR_DEF_TYPE_TYPE                                           0xFF
    uint64_t reserved_1                                              : 2;
    uint64_t fe                                                      : 1;
#define MTRR_DEF_TYPE_FE                                             0x400
    uint64_t e                                                       : 1;
#define MTRR_DEF_TYPE_E                                              0x800
    uint64_t reserved_2                                              : 52;
  };

  uint64_t Flags;
} mtrr_def_type;

typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MTRR_PHYS_BASE_TYPE                                          0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MTRR_PHYS_BASE_PHYS_BASE                                     0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} mtrr_phys_base;

typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MTRR_PHYS_MASK_V                                             0x800
    uint64_t phys_mask                                               : 40;
#define MTRR_PHYS_MASK_PHYS_MASK                                     0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} mtrr_phys_mask;

typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MTRR_FIX64K_TYPE0                                            0xFF
    uint64_t type1                                                   : 8;
#define MTRR_FIX64K_TYPE1                                            0xFF00
    uint64_t type2                                                   : 8;
#define MTRR_FIX64K_TYPE2                                            0xFF0000
    uint64_t type3                                                   : 8;
#define MTRR_FIX64K_TYPE3                                            0xFF000000
    uint64_t type4                                                   : 8;
#define MTRR_FIX64K_TYPE4                                            0xFF00000000
    uint64_t type5                                                   : 8;
#define MTRR_FIX64K_TYPE5                                            0xFF0000000000
    uint64_t type6                                                   : 8;
#define MTRR_FIX64K_TYPE6                                            0xFF000000000000
    uint64_t type7                                                   : 8;
#define MTRR_FIX64K_TYPE7                                            0xFF00000000000000
  };

  uint64_t Flags;
} mtrr_fix64k;

typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MTRR_FIX16K_TYPE0                                            0xFF
    uint64_t type1                                                   : 8;
#define MTRR_FIX16K_TYPE1                                            0xFF00
    uint64_t type2                                                   : 8;
#define MTRR_FIX16K_TYPE2                                            0xFF0000
    uint64_t type3                                                   : 8;
#define MTRR_FIX16K_TYPE3                                            0xFF000000
    uint64_t type4                                                   : 8;
#define MTRR_FIX16K_TYPE4                                            0xFF00000000
    uint64_t type5                                                   : 8;
#define MTRR_FIX16K_TYPE5                                            0xFF0000000000
    uint64_t type6                                                   : 8;
#define MTRR_FIX16K_TYPE6                                            0xFF000000000000
    uint64_t type7                                                   : 8;
#define MTRR_FIX16K_TYPE7                                            0xFF00000000000000
  };

  uint64_t Flags;
} mtrr_fix16k;

typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MTRR_FIX4K_TYPE0                                             0xFF
    uint64_t type1                                                   : 8;
#define MTRR_FIX4K_TYPE1                                             0xFF00
    uint64_t type2                                                   : 8;
#define MTRR_FIX4K_TYPE2                                             0xFF0000
    uint64_t type3                                                   : 8;
#define MTRR_FIX4K_TYPE3                                             0xFF000000
    uint64_t type4                                                   : 8;
#define MTRR_FIX4K_TYPE4                                             0xFF00000000
    uint64_t type5                                                   : 8;
#define MTRR_FIX4K_TYPE5                                             0xFF0000000000
    uint64_t type6                                                   : 8;
#define MTRR_FIX4K_TYPE6                                             0xFF000000000000
    uint64_t type7                                                   : 8;
#define MTRR_FIX4K_TYPE7                                             0xFF00000000000000
  };

  uint64_t Flags;
} mtrr_fix4k;

typedef union {
  struct {
    uint8_t type                                                    : 3;
#define MTRR_FIX_TYPE_TYPE                                           0x07
    uint8_t wr_mem                                                  : 1;
#define MTRR_FIX_TYPE_WR_MEM                                         0x08
    uint8_t rd_mem                                                  : 1;
#define MTRR_FIX_TYPE_RD_MEM                                         0x10
    uint8_t reserved_1                                              : 3;
  };

  uint8_t Flags;
} mtrr_fix_type;

typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t wr                                                      : 1;
#define IORR_BASE_WR                                                 0x08
    uint64_t rd                                                      : 1;
#define IORR_BASE_RD                                                 0x10
    uint64_t reserved_2                                              : 7;
    uint64_t phys_base                                               : 40;
#define IORR_BASE_PHYS_BASE                                          0xFFFFFFFFFF000
    uint64_t reserved_3                                              : 12;
  };

  uint64_t Flags;
} iorr_base;

typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define IORR_MASK_V                                                  0x800
    uint64_t phys_mask                                               : 40;
#define IORR_MASK_PHYS_MASK                                          0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} iorr_mask;

typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t top_of_memory                                           : 29;
#define TOP_MEM_TOP_OF_MEMORY                                        0xFFFFFFF800000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} top_mem;

typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t top_of_memory                                           : 29;
#define TOP_MEM2_TOP_OF_MEMORY                                       0xFFFFFFF800000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} top_mem2;

/**
 * @}
 */

/**
 * @defgroup apic \
 *           Local APIC and x2APIC registers, bitfields, and encodings from AMD64 APM Volume 2, Chapter 16
 * @{
 */
#define APIC_ID                                                      0x00000020
#define APIC_VERSION                                                 0x00000030
#define APIC_TPR                                                     0x00000080
#define APIC_APR                                                     0x00000090
#define APIC_PPR                                                     0x000000A0
#define APIC_EOI                                                     0x000000B0
#define APIC_REMOTE_READ                                             0x000000C0
#define APIC_LDR                                                     0x000000D0
#define APIC_DFR                                                     0x000000E0
#define APIC_SVR                                                     0x000000F0
#define APIC_ISR                                                     0x00000100
#define APIC_TMR                                                     0x00000180
#define APIC_IRR                                                     0x00000200
#define APIC_ESR                                                     0x00000280
#define APIC_ICR_LOW                                                 0x00000300
#define APIC_ICR_HIGH                                                0x00000310
#define APIC_LVT_TIMER                                               0x00000320
#define APIC_LVT_THERMAL                                             0x00000330
#define APIC_LVT_PERF                                                0x00000340
#define APIC_LVT_LINT0                                               0x00000350
#define APIC_LVT_LINT1                                               0x00000360
#define APIC_LVT_ERROR                                               0x00000370
#define APIC_TIMER_ICR                                               0x00000380
#define APIC_TIMER_CCR                                               0x00000390
#define APIC_TIMER_DIVIDE_CONFIG                                     0x000003E0
#define APIC_EXT_FEATURE                                             0x00000400
#define APIC_EXT_CONTROL                                             0x00000410
#define APIC_SEOI                                                    0x00000420
#define APIC_IER                                                     0x00000480
#define APIC_EXT_LVT                                                 0x00000500

#define APIC_X2APIC_ID                                               0x00000802
#define APIC_X2APIC_VERSION                                          0x00000803
#define APIC_X2APIC_TPR                                              0x00000808
#define APIC_X2APIC_APR                                              0x00000809
#define APIC_X2APIC_PPR                                              0x0000080A
#define APIC_X2APIC_EOI                                              0x0000080B
#define APIC_X2APIC_LDR                                              0x0000080D
#define APIC_X2APIC_SVR                                              0x0000080F
#define APIC_X2APIC_ISR                                              0x00000810
#define APIC_X2APIC_TMR                                              0x00000818
#define APIC_X2APIC_IRR                                              0x00000820
#define APIC_X2APIC_ESR                                              0x00000828
#define APIC_X2APIC_ICR                                              0x00000830
#define APIC_X2APIC_LVT_TIMER                                        0x00000832
#define APIC_X2APIC_LVT_THERMAL                                      0x00000833
#define APIC_X2APIC_LVT_PERF                                         0x00000834
#define APIC_X2APIC_LVT_LINT0                                        0x00000835
#define APIC_X2APIC_LVT_LINT1                                        0x00000836
#define APIC_X2APIC_LVT_ERROR                                        0x00000837
#define APIC_X2APIC_TIMER_ICR                                        0x00000838
#define APIC_X2APIC_TIMER_CCR                                        0x00000839
#define APIC_X2APIC_TIMER_DIVIDE_CONFIG                              0x0000083E
#define APIC_X2APIC_SELF_IPI                                         0x0000083F
#define APIC_X2APIC_EXT_FEATURE                                      0x00000840
#define APIC_X2APIC_EXT_CONTROL                                      0x00000841
#define APIC_X2APIC_SEOI                                             0x00000842
#define APIC_X2APIC_IER                                              0x00000848
#define APIC_X2APIC_EXT_LVT                                          0x00000850

#define APIC_DELIVERY_MODE_FIXED                                     0x00000000
#define APIC_DELIVERY_MODE_LOWEST_PRIORITY                           0x00000001
#define APIC_DELIVERY_MODE_SMI                                       0x00000002
#define APIC_DELIVERY_MODE_REMOTE_READ                               0x00000003
#define APIC_DELIVERY_MODE_NMI                                       0x00000004
#define APIC_DELIVERY_MODE_INIT                                      0x00000005
#define APIC_DELIVERY_MODE_STARTUP                                   0x00000006
#define APIC_DELIVERY_MODE_EXTERNAL_INTERRUPT                        0x00000007

#define PHYSICAL                                                     0x00000000
#define LOGICAL                                                      0x00000001

#define EDGE                                                         0x00000000
#define LEVEL                                                        0x00000001

#define DESTINATION                                                  0x00000000
#define SELF                                                         0x00000001
#define ALL_INCLUDING_SELF                                           0x00000002
#define ALL_EXCLUDING_SELF                                           0x00000003

#define APIC_REMOTE_READ_STATUS_INVALID                              0x00000000
#define APIC_REMOTE_READ_STATUS_DELIVERY_PENDING                     0x00000001
#define APIC_REMOTE_READ_STATUS_DELIVERY_DONE                        0x00000002
#define APIC_REMOTE_READ_STATUS_RESERVED                             0x00000003

#define ONE_SHOT                                                     0x00000000
#define PERIODIC                                                     0x00000001

#define DIVIDE_BY_2                                                  0x00000000
#define DIVIDE_BY_4                                                  0x00000001
#define DIVIDE_BY_8                                                  0x00000002
#define DIVIDE_BY_16                                                 0x00000003
#define DIVIDE_BY_32                                                 0x00000004
#define DIVIDE_BY_64                                                 0x00000005
#define DIVIDE_BY_128                                                0x00000006
#define DIVIDE_BY_1                                                  0x00000007

#define CLUSTER                                                      0x00000000
#define FLAT                                                         0x0000000F

typedef union {
  struct {
    uint64_t reserved_1                                              : 8;
    uint64_t bsc                                                     : 1;
#define APIC_BASE_ADDRESS_BSC                                        0x100
    uint64_t reserved_2                                              : 1;
    uint64_t extd                                                    : 1;
#define APIC_BASE_ADDRESS_EXTD                                       0x400
    uint64_t ae                                                      : 1;
#define APIC_BASE_ADDRESS_AE                                         0x800
    uint64_t aba                                                     : 40;
#define APIC_BASE_ADDRESS_ABA                                        0xFFFFFFFFFF000
    uint64_t reserved_3                                              : 12;
  };

  uint64_t Flags;
} apic_base_address;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t aid                                                     : 8;
#define APIC_ID_AID                                                  0xFF000000
  };

  uint32_t Flags;
} apic_id;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t aid                                                     : 8;
#define APIC_APIC_ID_AID                                             0xFF000000
  };

  uint32_t Flags;
} apic_apic_id;

typedef union {
  struct {
    uint32_t ver                                                     : 8;
#define APIC_VERSION_VER                                             0xFF
    uint32_t reserved_1                                              : 8;
    uint32_t mle                                                     : 8;
#define APIC_VERSION_MLE                                             0xFF0000
    uint32_t reserved_2                                              : 7;
    uint32_t eas                                                     : 1;
#define APIC_VERSION_EAS                                             0x80000000
  };

  uint32_t Flags;
} apic_version;

typedef union {
  struct {
    uint32_t tps                                                     : 4;
#define APIC_TPR_TPS                                                 0x0F
    uint32_t tp                                                      : 4;
#define APIC_TPR_TP                                                  0xF0
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} apic_tpr;

typedef union {
  struct {
    uint32_t aps                                                     : 4;
#define APIC_APR_APS                                                 0x0F
    uint32_t ap                                                      : 4;
#define APIC_APR_AP                                                  0xF0
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} apic_apr;

typedef union {
  struct {
    uint32_t pps                                                     : 4;
#define APIC_PPR_PPS                                                 0x0F
    uint32_t pp                                                      : 4;
#define APIC_PPR_PP                                                  0xF0
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} apic_ppr;

typedef union {
  struct {
    uint32_t eoi                                                     : 32;
#define APIC_EOI_EOI                                                 0xFFFFFFFF
  };

  uint32_t Flags;
} apic_eoi;

typedef union {
  struct {
    uint32_t rrd                                                     : 32;
#define APIC_REMOTE_READ_RRD                                         0xFFFFFFFF
  };

  uint32_t Flags;
} apic_remote_read;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t dlid                                                    : 8;
#define APIC_LDR_DLID                                                0xFF000000
  };

  uint32_t Flags;
} apic_ldr;

typedef union {
  struct {
    uint32_t reserved_1                                              : 28;
    uint32_t mod                                                     : 4;
#define APIC_DFR_MOD                                                 0xF0000000
  };

  uint32_t Flags;
} apic_dfr;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_SVR_VEC                                                 0xFF
    uint32_t ase                                                     : 1;
#define APIC_SVR_ASE                                                 0x100
    uint32_t fcc                                                     : 1;
#define APIC_SVR_FCC                                                 0x200
    uint32_t reserved_1                                              : 22;
  };

  uint32_t Flags;
} apic_svr;

#pragma pack(push, 1)
typedef struct {
  uint32_t isr0;
  uint32_t isr1;
  uint32_t isr2;
  uint32_t isr3;
  uint32_t isr4;
  uint32_t isr5;
  uint32_t isr6;
  uint32_t isr7;
} apic_isr;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint32_t tmr0;
  uint32_t tmr1;
  uint32_t tmr2;
  uint32_t tmr3;
  uint32_t tmr4;
  uint32_t tmr5;
  uint32_t tmr6;
  uint32_t tmr7;
} apic_tmr;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint32_t irr0;
  uint32_t irr1;
  uint32_t irr2;
  uint32_t irr3;
  uint32_t irr4;
  uint32_t irr5;
  uint32_t irr6;
  uint32_t irr7;
} apic_irr;
#pragma pack(pop)

typedef union {
  struct {
    uint32_t reserved_1                                              : 2;
    uint32_t sae                                                     : 1;
#define APIC_ESR_SAE                                                 0x04
    uint32_t rae                                                     : 1;
#define APIC_ESR_RAE                                                 0x08
    uint32_t reserved_2                                              : 1;
    uint32_t siv                                                     : 1;
#define APIC_ESR_SIV                                                 0x20
    uint32_t riv                                                     : 1;
#define APIC_ESR_RIV                                                 0x40
    uint32_t ira                                                     : 1;
#define APIC_ESR_IRA                                                 0x80
    uint32_t reserved_3                                              : 24;
  };

  uint32_t Flags;
} apic_esr;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_ICR_LOW_VEC                                             0xFF
    uint32_t mt                                                      : 3;
#define APIC_ICR_LOW_MT                                              0x700
    uint32_t dm                                                      : 1;
#define APIC_ICR_LOW_DM                                              0x800
    uint32_t ds                                                      : 1;
#define APIC_ICR_LOW_DS                                              0x1000
    uint32_t reserved_1                                              : 1;
    uint32_t l                                                       : 1;
#define APIC_ICR_LOW_L                                               0x4000
    uint32_t tgm                                                     : 1;
#define APIC_ICR_LOW_TGM                                             0x8000
    uint32_t rrs                                                     : 2;
#define APIC_ICR_LOW_RRS                                             0x30000
    uint32_t dsh                                                     : 2;
#define APIC_ICR_LOW_DSH                                             0xC0000
    uint32_t reserved_2                                              : 12;
  };

  uint32_t Flags;
} apic_icr_low;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t des                                                     : 8;
#define APIC_ICR_HIGH_DES                                            0xFF000000
  };

  uint32_t Flags;
} apic_icr_high;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_CMCI_VEC                                            0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_CMCI_MT                                             0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_CMCI_DS                                             0x1000
    uint32_t reserved_2                                              : 1;
    uint32_t rir                                                     : 1;
#define APIC_LVT_CMCI_RIR                                            0x4000
    uint32_t tgm                                                     : 1;
#define APIC_LVT_CMCI_TGM                                            0x8000
    uint32_t m                                                       : 1;
#define APIC_LVT_CMCI_M                                              0x10000
    uint32_t tmm                                                     : 1;
#define APIC_LVT_CMCI_TMM                                            0x20000
    uint32_t reserved_3                                              : 14;
  };

  uint32_t Flags;
} apic_lvt_cmci;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_TIMER_VEC                                           0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_TIMER_MT                                            0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_TIMER_DS                                            0x1000
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
#define APIC_LVT_TIMER_M                                             0x10000
    uint32_t tmm                                                     : 1;
#define APIC_LVT_TIMER_TMM                                           0x20000
    uint32_t reserved_3                                              : 14;
  };

  uint32_t Flags;
} apic_lvt_timer;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_THERMAL_VEC                                         0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_THERMAL_MT                                          0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_THERMAL_DS                                          0x1000
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
#define APIC_LVT_THERMAL_M                                           0x10000
    uint32_t reserved_3                                              : 15;
  };

  uint32_t Flags;
} apic_lvt_thermal;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_PERF_VEC                                            0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_PERF_MT                                             0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_PERF_DS                                             0x1000
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
#define APIC_LVT_PERF_M                                              0x10000
    uint32_t reserved_3                                              : 15;
  };

  uint32_t Flags;
} apic_lvt_perf;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_LINT0_VEC                                           0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_LINT0_MT                                            0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_LINT0_DS                                            0x1000
    uint32_t reserved_2                                              : 1;
    uint32_t rir                                                     : 1;
#define APIC_LVT_LINT0_RIR                                           0x4000
    uint32_t tgm                                                     : 1;
#define APIC_LVT_LINT0_TGM                                           0x8000
    uint32_t m                                                       : 1;
#define APIC_LVT_LINT0_M                                             0x10000
    uint32_t reserved_3                                              : 15;
  };

  uint32_t Flags;
} apic_lvt_lint0;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_LINT1_VEC                                           0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_LINT1_MT                                            0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_LINT1_DS                                            0x1000
    uint32_t reserved_2                                              : 1;
    uint32_t rir                                                     : 1;
#define APIC_LVT_LINT1_RIR                                           0x4000
    uint32_t tgm                                                     : 1;
#define APIC_LVT_LINT1_TGM                                           0x8000
    uint32_t m                                                       : 1;
#define APIC_LVT_LINT1_M                                             0x10000
    uint32_t reserved_3                                              : 15;
  };

  uint32_t Flags;
} apic_lvt_lint1;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_LVT_ERROR_VEC                                           0xFF
    uint32_t mt                                                      : 3;
#define APIC_LVT_ERROR_MT                                            0x700
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
#define APIC_LVT_ERROR_DS                                            0x1000
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
#define APIC_LVT_ERROR_M                                             0x10000
    uint32_t reserved_3                                              : 15;
  };

  uint32_t Flags;
} apic_lvt_error;

typedef union {
  struct {
    uint32_t apictic                                                 : 32;
#define APIC_TIMER_ICR_APICTIC                                       0xFFFFFFFF
  };

  uint32_t Flags;
} apic_timer_icr;

typedef union {
  struct {
    uint32_t apictcc                                                 : 32;
#define APIC_TIMER_CCR_APICTCC                                       0xFFFFFFFF
  };

  uint32_t Flags;
} apic_timer_ccr;

typedef union {
  struct {
    uint32_t dv_low                                                  : 2;
#define APIC_TIMER_DIVIDE_CONFIG_DV_LOW                              0x03
    uint32_t reserved_1                                              : 1;
    uint32_t dv_high                                                 : 1;
#define APIC_TIMER_DIVIDE_CONFIG_DV_HIGH                             0x08
    uint32_t reserved_2                                              : 28;
  };

  uint32_t Flags;
} apic_timer_divide_config;

typedef union {
  struct {
    uint32_t inc                                                     : 1;
#define APIC_EXT_FEATURE_INC                                         0x01
    uint32_t snic                                                    : 1;
#define APIC_EXT_FEATURE_SNIC                                        0x02
    uint32_t xaidc                                                   : 1;
#define APIC_EXT_FEATURE_XAIDC                                       0x04
    uint32_t reserved_1                                              : 13;
    uint32_t xlc                                                     : 8;
#define APIC_EXT_FEATURE_XLC                                         0xFF0000
    uint32_t reserved_2                                              : 8;
  };

  uint32_t Flags;
} apic_ext_feature;

typedef union {
  struct {
    uint32_t iern                                                    : 1;
#define APIC_EXT_CONTROL_IERN                                        0x01
    uint32_t sn                                                      : 1;
#define APIC_EXT_CONTROL_SN                                          0x02
    uint32_t xaidn                                                   : 1;
#define APIC_EXT_CONTROL_XAIDN                                       0x04
    uint32_t reserved_1                                              : 29;
  };

  uint32_t Flags;
} apic_ext_control;

typedef union {
  struct {
    uint32_t vector                                                  : 8;
#define APIC_SEOI_VECTOR                                             0xFF
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} apic_seoi;

#pragma pack(push, 1)
typedef struct {
  uint32_t ier0;
  uint32_t ier1;
  uint32_t ier2;
  uint32_t ier3;
  uint32_t ier4;
  uint32_t ier5;
  uint32_t ier6;
  uint32_t ier7;
} apic_ier;
#pragma pack(pop)

typedef union {
  struct {
    uint32_t vec                                                     : 8;
#define APIC_SELF_IPI_VEC                                            0xFF
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} apic_self_ipi;

typedef union {
  struct {
    uint32_t x2apic_id                                               : 32;
#define APIC_X2APIC_ID_X2APIC_ID                                     0xFFFFFFFF
  };

  uint32_t Flags;
} apic_x2apic_id;

/**
 * @}
 */

/**
 * @defgroup tss \
 *           Task-state segment (TSS) layouts, descriptor type encodings, interrupt-stack-table index, and
 *           I/O-permission/interrupt-redirection bitmaps
 * @{
 */
typedef union {
  struct {
    uint16_t debug_trap                                              : 1;
#define TSS32_DEBUG_TRAP_WORD_DEBUG_TRAP                             0x01
    uint16_t reserved12                                              : 15;
#define TSS32_DEBUG_TRAP_WORD_RESERVED12                             0xFFFE
  };

  uint16_t Flags;
} tss32_debug_trap_word;

#pragma pack(push, 1)
typedef struct {
  uint16_t backlink;
  uint16_t reserved1;
  uint32_t esp0;
  uint16_t ss0;
  uint16_t reserved2;
  uint32_t esp1;
  uint16_t ss1;
  uint16_t reserved3;
  uint32_t esp2;
  uint16_t ss2;
  uint16_t reserved4;
  uint32_t cr3;
  uint32_t eip;
  uint32_t eflags;
  uint32_t eax;
  uint32_t ecx;
  uint32_t edx;
  uint32_t ebx;
  uint32_t esp;
  uint32_t ebp;
  uint32_t esi;
  uint32_t edi;
  uint16_t es;
  uint16_t reserved5;
  uint16_t cs;
  uint16_t reserved6;
  uint16_t ss;
  uint16_t reserved7;
  uint16_t ds;
  uint16_t reserved8;
  uint16_t fs;
  uint16_t reserved9;
  uint16_t gs;
  uint16_t reserved10;
  uint16_t ldtr;
  uint16_t reserved11;
  uint16_t debug_trap_word;
  uint16_t io_map_base;
  uint32_t ssp;
} tss32;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint32_t reserved1;
  uint64_t rsp0;
  uint64_t rsp1;
  uint64_t rsp2;
  uint64_t reserved2;
  uint64_t ist1;
  uint64_t ist2;
  uint64_t ist3;
  uint64_t ist4;
  uint64_t ist5;
  uint64_t ist6;
  uint64_t ist7;
  uint64_t reserved3;
  uint16_t reserved4;
  uint16_t io_map_base;
} tss64;
#pragma pack(pop)

#define AVAILABLE_16_BIT_TSS                                         0x00000001
#define BUSY_16_BIT_TSS                                              0x00000003
#define AVAILABLE_32_BIT_TSS                                         0x00000009
#define BUSY_32_BIT_TSS                                              0x0000000B
#define AVAILABLE_64_BIT_TSS                                         0x00000009
#define BUSY_64_BIT_TSS                                              0x0000000B

#define NO_IST                                                       0x00000000
#define IST1                                                         0x00000001
#define IST2                                                         0x00000002
#define IST3                                                         0x00000003
#define IST4                                                         0x00000004
#define IST5                                                         0x00000005
#define IST6                                                         0x00000006
#define IST7                                                         0x00000007

#pragma pack(push, 1)
typedef struct {
  uint8_t port_permission[8192];
} io_permission_bitmap;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint32_t irb0;
  uint32_t irb1;
  uint32_t irb2;
  uint32_t irb3;
  uint32_t irb4;
  uint32_t irb5;
  uint32_t irb6;
  uint32_t irb7;
} interrupt_redirection_bitmap;
#pragma pack(pop)

/**
 * @}
 */

/**
 * @defgroup smm \
 *           System Management Mode (SMM) state-save layouts, SMM revision identifier, SMBASE, protected SMRAM range MSRs,
 *           and SMM control MSRs defined in AMD64 APM Volume 2, Chapter 10 and Section 15.30.3/15.32
 * @{
 */
#pragma pack(push, 1)
typedef struct {
  uint16_t es_selector;
  uint16_t es_attributes;
  uint32_t es_limit;
  uint64_t es_base;
  uint16_t cs_selector;
  uint16_t cs_attributes;
  uint32_t cs_limit;
  uint64_t cs_base;
  uint16_t ss_selector;
  uint16_t ss_attributes;
  uint32_t ss_limit;
  uint64_t ss_base;
  uint16_t ds_selector;
  uint16_t ds_attributes;
  uint32_t ds_limit;
  uint64_t ds_base;
  uint16_t fs_selector;
  uint16_t fs_attributes;
  uint32_t fs_limit;
  uint64_t fs_base;
  uint16_t gs_selector;
  uint16_t gs_attributes;
  uint32_t gs_limit;
  uint64_t gs_base;
  uint32_t gdtr_reserved;
  uint16_t gdtr_limit;
  uint16_t gdtr_reserved2;
  uint64_t gdtr_base;
  uint16_t ldtr_selector;
  uint16_t ldtr_attributes;
  uint32_t ldtr_limit;
  uint64_t ldtr_base;
  uint32_t idtr_reserved;
  uint16_t idtr_limit;
  uint16_t idtr_reserved2;
  uint64_t idtr_base;
  uint16_t tr_selector;
  uint16_t tr_attributes;
  uint32_t tr_limit;
  uint64_t tr_base;
  uint64_t io_instruction_restart_rip;
  uint64_t io_instruction_restart_rcx;
  uint64_t io_instruction_restart_rsi;
  uint64_t io_instruction_restart_rdi;
  uint32_t io_instruction_restart_dword;
  uint32_t reserved_4;
  uint8_t io_instruction_restart;
  uint8_t auto_halt_restart;
  uint8_t reserved_6[6];
  uint64_t efer;
  uint64_t svm_guest;
  uint64_t svm_guest_vmcb_physical_address;
  uint64_t svm_guest_virtual_interrupt;
  uint8_t reserved_12[12];
  uint32_t smm_revision_identifier;
  uint32_t smbase;
  uint8_t reserved_20[20];
  uint64_t ssp;
  uint64_t svm_guest_pat;
  uint64_t svm_host_efer;
  uint64_t svm_host_cr4;
  uint64_t svm_host_cr3;
  uint64_t svm_host_cr0;
  uint64_t cr4;
  uint64_t cr3;
  uint64_t cr0;
  uint64_t dr7;
  uint64_t dr6;
  uint64_t rflags;
  uint64_t rip;
  uint64_t r15;
  uint64_t r14;
  uint64_t r13;
  uint64_t r12;
  uint64_t r11;
  uint64_t r10;
  uint64_t r9;
  uint64_t r8;
  uint64_t rdi;
  uint64_t rsi;
  uint64_t rbp;
  uint64_t rsp;
  uint64_t rbx;
  uint64_t rdx;
  uint64_t rcx;
  uint64_t rax;
} smm_save_state;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t reserved_248[248];
  uint32_t smbase;
  uint32_t smm_revision_identifier;
  uint16_t io_instruction_restart;
  uint16_t auto_halt_restart;
  uint8_t reserved_132[132];
  uint32_t gdt_base;
  uint64_t reserved_8;
  uint32_t idt_base;
  uint8_t reserved_16[16];
  uint32_t es;
  uint32_t cs;
  uint32_t ss;
  uint32_t ds;
  uint32_t fs;
  uint32_t gs;
  uint32_t ldt_base;
  uint32_t tr;
  uint32_t dr7;
  uint32_t dr6;
  uint32_t eax;
  uint32_t ecx;
  uint32_t edx;
  uint32_t ebx;
  uint32_t esp;
  uint32_t ebp;
  uint32_t esi;
  uint32_t edi;
  uint32_t eip;
  uint32_t eflags;
  uint32_t cr3;
  uint32_t cr0;
} smm_save_state_32;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t es_selector;
  uint16_t es_attributes;
  uint32_t es_limit;
  uint64_t es_base;
  uint16_t cs_selector;
  uint16_t cs_attributes;
  uint32_t cs_limit;
  uint64_t cs_base;
  uint16_t ss_selector;
  uint16_t ss_attributes;
  uint32_t ss_limit;
  uint64_t ss_base;
  uint16_t ds_selector;
  uint16_t ds_attributes;
  uint32_t ds_limit;
  uint64_t ds_base;
  uint16_t fs_selector;
  uint16_t fs_attributes;
  uint32_t fs_limit;
  uint64_t fs_base;
  uint16_t gs_selector;
  uint16_t gs_attributes;
  uint32_t gs_limit;
  uint64_t gs_base;
  uint32_t gdtr_reserved;
  uint16_t gdtr_limit;
  uint16_t gdtr_reserved2;
  uint64_t gdtr_base;
  uint16_t ldtr_selector;
  uint16_t ldtr_attributes;
  uint32_t ldtr_limit;
  uint64_t ldtr_base;
  uint32_t idtr_reserved;
  uint16_t idtr_limit;
  uint16_t idtr_reserved2;
  uint64_t idtr_base;
  uint16_t tr_selector;
  uint16_t tr_attributes;
  uint32_t tr_limit;
  uint64_t tr_base;
  uint64_t io_instruction_restart_rip;
  uint64_t io_instruction_restart_rcx;
  uint64_t io_instruction_restart_rsi;
  uint64_t io_instruction_restart_rdi;
  uint32_t io_instruction_restart_dword;
  uint32_t reserved_4;
  uint8_t io_instruction_restart;
  uint8_t auto_halt_restart;
  uint8_t reserved_6[6];
  uint64_t efer;
  uint64_t svm_guest;
  uint64_t svm_guest_vmcb_physical_address;
  uint64_t svm_guest_virtual_interrupt;
  uint8_t reserved_12[12];
  uint32_t smm_revision_identifier;
  uint32_t smbase;
  uint8_t reserved_20[20];
  uint64_t ssp;
  uint64_t svm_guest_pat;
  uint64_t svm_host_efer;
  uint64_t svm_host_cr4;
  uint64_t svm_host_cr3;
  uint64_t svm_host_cr0;
  uint64_t cr4;
  uint64_t cr3;
  uint64_t cr0;
  uint64_t dr7;
  uint64_t dr6;
  uint64_t rflags;
  uint64_t rip;
  uint64_t r15;
  uint64_t r14;
  uint64_t r13;
  uint64_t r12;
  uint64_t r11;
  uint64_t r10;
  uint64_t r9;
  uint64_t r8;
  uint64_t rdi;
  uint64_t rsi;
  uint64_t rbp;
  uint64_t rsp;
  uint64_t rbx;
  uint64_t rdx;
  uint64_t rcx;
  uint64_t rax;
} smm_save_state_64;
#pragma pack(pop)

typedef union {
  struct {
    uint32_t smm_revision_level                                      : 16;
#define SMM_REVISION_IDENTIFIER_SMM_REVISION_LEVEL                   0xFFFF
    uint32_t io_instruction_restart                                  : 1;
#define SMM_REVISION_IDENTIFIER_IO_INSTRUCTION_RESTART               0x10000
    uint32_t smm_base_relocation                                     : 1;
#define SMM_REVISION_IDENTIFIER_SMM_BASE_RELOCATION                  0x20000
    uint32_t reserved                                                : 14;
#define SMM_REVISION_IDENTIFIER_RESERVED                             0xFFFC0000
  };

  uint32_t Flags;
} smm_revision_identifier;

#define SMBASE                                                       0xC0010111
typedef union {
  struct {
    uint64_t smram_base                                              : 32;
#define SMBASE_SMRAM_BASE                                            0xFFFFFFFF
    uint64_t reserved                                                : 32;
#define SMBASE_RESERVED                                              0xFFFFFFFF00000000
  };

  uint64_t Flags;
} smbase_register;

#define SMM_ADDR                                                     0xC0010112
typedef union {
  struct {
    uint64_t reserved_low                                            : 17;
#define SMM_ADDR_RESERVED_LOW                                        0x1FFFF
    uint64_t base                                                    : 35;
#define SMM_ADDR_BASE                                                0xFFFFFFFFE0000
    uint64_t reserved_high                                           : 12;
#define SMM_ADDR_RESERVED_HIGH                                       0xFFF0000000000000
  };

  uint64_t Flags;
} smm_addr_register;

#define SMM_MASK                                                     0xC0010113
typedef union {
  struct {
    uint64_t ae                                                      : 1;
#define SMM_MASK_AE                                                  0x01
    uint64_t te                                                      : 1;
#define SMM_MASK_TE                                                  0x02
    uint64_t reserved_low                                            : 15;
#define SMM_MASK_RESERVED_LOW                                        0x1FFFC
    uint64_t mask                                                    : 35;
#define SMM_MASK_MASK                                                0xFFFFFFFFE0000
    uint64_t reserved_high                                           : 12;
#define SMM_MASK_RESERVED_HIGH                                       0xFFF0000000000000
  };

  uint64_t Flags;
} smm_mask_register;

#define SMM_CTL                                                      0xC0010116
typedef union {
  struct {
    uint64_t dismiss                                                 : 1;
#define SMM_CTL_DISMISS                                              0x01
    uint64_t enter                                                   : 1;
#define SMM_CTL_ENTER                                                0x02
    uint64_t smi_cycle                                               : 1;
#define SMM_CTL_SMI_CYCLE                                            0x04
    uint64_t exit                                                    : 1;
#define SMM_CTL_EXIT                                                 0x08
    uint64_t rsm_cycle                                               : 1;
#define SMM_CTL_RSM_CYCLE                                            0x10
    uint64_t reserved                                                : 59;
#define SMM_CTL_RESERVED                                             0xFFFFFFFFFFFFFFE0
  };

  uint64_t Flags;
} smm_ctl_register;

#define SMM_KEY                                                      0xC0010119
typedef union {
  struct {
    uint64_t key                                                     : 64;
#define SMM_KEY_KEY                                                  0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} smm_key_register;

#define LOCAL_SMI_STATUS                                             0xC001011A
/**
 * @}
 */

/**
 * @defgroup mca \
 *           AMD64 Machine Check Architecture (MCA): global registers, per-bank legacy MCA and MCAX/Scalable MCA bank
 *           registers, error classification, and watchdog timer configuration
 * @{
 */
typedef union {
  struct {
    uint64_t bank_cnt                                                : 8;
#define MCG_CAP_BANK_CNT                                             0xFF
    uint64_t ctlp                                                    : 1;
#define MCG_CAP_CTLP                                                 0x100
    uint64_t reserved_1                                              : 55;
  };

  uint64_t Flags;
} mcg_cap;

typedef union {
  struct {
    uint64_t ripv                                                    : 1;
#define MCG_STATUS_RIPV                                              0x01
    uint64_t eipv                                                    : 1;
#define MCG_STATUS_EIPV                                              0x02
    uint64_t mcip                                                    : 1;
#define MCG_STATUS_MCIP                                              0x04
    uint64_t reserved_1                                              : 61;
  };

  uint64_t Flags;
} mcg_status;

typedef union {
  struct {
    uint64_t en0                                                     : 1;
#define MCG_CTL_EN0                                                  0x01
    uint64_t en1                                                     : 1;
#define MCG_CTL_EN1                                                  0x02
    uint64_t en2                                                     : 1;
#define MCG_CTL_EN2                                                  0x04
    uint64_t en3                                                     : 1;
#define MCG_CTL_EN3                                                  0x08
    uint64_t en4                                                     : 1;
#define MCG_CTL_EN4                                                  0x10
    uint64_t en5                                                     : 1;
#define MCG_CTL_EN5                                                  0x20
    uint64_t en6                                                     : 1;
#define MCG_CTL_EN6                                                  0x40
    uint64_t en7                                                     : 1;
#define MCG_CTL_EN7                                                  0x80
    uint64_t en8                                                     : 1;
#define MCG_CTL_EN8                                                  0x100
    uint64_t en9                                                     : 1;
#define MCG_CTL_EN9                                                  0x200
    uint64_t en10                                                    : 1;
#define MCG_CTL_EN10                                                 0x400
    uint64_t en11                                                    : 1;
#define MCG_CTL_EN11                                                 0x800
    uint64_t en12                                                    : 1;
#define MCG_CTL_EN12                                                 0x1000
    uint64_t en13                                                    : 1;
#define MCG_CTL_EN13                                                 0x2000
    uint64_t en14                                                    : 1;
#define MCG_CTL_EN14                                                 0x4000
    uint64_t en15                                                    : 1;
#define MCG_CTL_EN15                                                 0x8000
    uint64_t en16                                                    : 1;
#define MCG_CTL_EN16                                                 0x10000
    uint64_t en17                                                    : 1;
#define MCG_CTL_EN17                                                 0x20000
    uint64_t en18                                                    : 1;
#define MCG_CTL_EN18                                                 0x40000
    uint64_t en19                                                    : 1;
#define MCG_CTL_EN19                                                 0x80000
    uint64_t en20                                                    : 1;
#define MCG_CTL_EN20                                                 0x100000
    uint64_t en21                                                    : 1;
#define MCG_CTL_EN21                                                 0x200000
    uint64_t en22                                                    : 1;
#define MCG_CTL_EN22                                                 0x400000
    uint64_t en23                                                    : 1;
#define MCG_CTL_EN23                                                 0x800000
    uint64_t en24                                                    : 1;
#define MCG_CTL_EN24                                                 0x1000000
    uint64_t en25                                                    : 1;
#define MCG_CTL_EN25                                                 0x2000000
    uint64_t en26                                                    : 1;
#define MCG_CTL_EN26                                                 0x4000000
    uint64_t en27                                                    : 1;
#define MCG_CTL_EN27                                                 0x8000000
    uint64_t en28                                                    : 1;
#define MCG_CTL_EN28                                                 0x10000000
    uint64_t en29                                                    : 1;
#define MCG_CTL_EN29                                                 0x20000000
    uint64_t en30                                                    : 1;
#define MCG_CTL_EN30                                                 0x40000000
    uint64_t en31                                                    : 1;
#define MCG_CTL_EN31                                                 0x80000000
    uint64_t en32                                                    : 1;
#define MCG_CTL_EN32                                                 0x100000000
    uint64_t en33                                                    : 1;
#define MCG_CTL_EN33                                                 0x200000000
    uint64_t en34                                                    : 1;
#define MCG_CTL_EN34                                                 0x400000000
    uint64_t en35                                                    : 1;
#define MCG_CTL_EN35                                                 0x800000000
    uint64_t en36                                                    : 1;
#define MCG_CTL_EN36                                                 0x1000000000
    uint64_t en37                                                    : 1;
#define MCG_CTL_EN37                                                 0x2000000000
    uint64_t en38                                                    : 1;
#define MCG_CTL_EN38                                                 0x4000000000
    uint64_t en39                                                    : 1;
#define MCG_CTL_EN39                                                 0x8000000000
    uint64_t en40                                                    : 1;
#define MCG_CTL_EN40                                                 0x10000000000
    uint64_t en41                                                    : 1;
#define MCG_CTL_EN41                                                 0x20000000000
    uint64_t en42                                                    : 1;
#define MCG_CTL_EN42                                                 0x40000000000
    uint64_t en43                                                    : 1;
#define MCG_CTL_EN43                                                 0x80000000000
    uint64_t en44                                                    : 1;
#define MCG_CTL_EN44                                                 0x100000000000
    uint64_t en45                                                    : 1;
#define MCG_CTL_EN45                                                 0x200000000000
    uint64_t en46                                                    : 1;
#define MCG_CTL_EN46                                                 0x400000000000
    uint64_t en47                                                    : 1;
#define MCG_CTL_EN47                                                 0x800000000000
    uint64_t en48                                                    : 1;
#define MCG_CTL_EN48                                                 0x1000000000000
    uint64_t en49                                                    : 1;
#define MCG_CTL_EN49                                                 0x2000000000000
    uint64_t en50                                                    : 1;
#define MCG_CTL_EN50                                                 0x4000000000000
    uint64_t en51                                                    : 1;
#define MCG_CTL_EN51                                                 0x8000000000000
    uint64_t en52                                                    : 1;
#define MCG_CTL_EN52                                                 0x10000000000000
    uint64_t en53                                                    : 1;
#define MCG_CTL_EN53                                                 0x20000000000000
    uint64_t en54                                                    : 1;
#define MCG_CTL_EN54                                                 0x40000000000000
    uint64_t en55                                                    : 1;
#define MCG_CTL_EN55                                                 0x80000000000000
    uint64_t en56                                                    : 1;
#define MCG_CTL_EN56                                                 0x100000000000000
    uint64_t en57                                                    : 1;
#define MCG_CTL_EN57                                                 0x200000000000000
    uint64_t en58                                                    : 1;
#define MCG_CTL_EN58                                                 0x400000000000000
    uint64_t en59                                                    : 1;
#define MCG_CTL_EN59                                                 0x800000000000000
    uint64_t en60                                                    : 1;
#define MCG_CTL_EN60                                                 0x1000000000000000
    uint64_t en61                                                    : 1;
#define MCG_CTL_EN61                                                 0x2000000000000000
    uint64_t en62                                                    : 1;
#define MCG_CTL_EN62                                                 0x4000000000000000
    uint64_t en63                                                    : 1;
#define MCG_CTL_EN63                                                 0x8000000000000000
  };

  uint64_t Flags;
} mcg_ctl;

typedef union {
  struct {
    uint64_t reserved_1                                              : 4;
    uint64_t deferred_lvt_offset                                     : 4;
#define MCA_INTR_CFG_DEFERRED_LVT_OFFSET                             0xF0
    uint64_t reserved_2                                              : 4;
    uint64_t threshold_lvt_offset                                    : 4;
#define MCA_INTR_CFG_THRESHOLD_LVT_OFFSET                            0xF000
    uint64_t reserved_3                                              : 48;
  };

  uint64_t Flags;
} mca_intr_cfg;

typedef union {
  struct {
    uint64_t en                                                      : 1;
#define CPU_WATCHDOG_TIMER_EN                                        0x01
    uint64_t tb                                                      : 2;
#define CPU_WATCHDOG_TIMER_TB                                        0x06
    uint64_t cs                                                      : 4;
#define CPU_WATCHDOG_TIMER_CS                                        0x78
    uint64_t reserved_1                                              : 57;
  };

  uint64_t Flags;
} cpu_watchdog_timer;

typedef union {
  struct {
    uint64_t bank_val                                                : 64;
#define MCA_QUERY0_BANK_VAL                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_query0;

typedef union {
  struct {
    uint64_t reserved                                                : 64;
#define MCA_QUERY1_RESERVED                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_query1;

typedef union {
  struct {
    uint64_t reserved                                                : 64;
#define MCA_QUERY2_RESERVED                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_query2;

typedef union {
  struct {
    uint64_t reserved                                                : 64;
#define MCA_QUERY3_RESERVED                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_query3;

typedef union {
  struct {
    uint64_t en0                                                     : 1;
#define MCA_CTL_EN0                                                  0x01
    uint64_t en1                                                     : 1;
#define MCA_CTL_EN1                                                  0x02
    uint64_t en2                                                     : 1;
#define MCA_CTL_EN2                                                  0x04
    uint64_t en3                                                     : 1;
#define MCA_CTL_EN3                                                  0x08
    uint64_t en4                                                     : 1;
#define MCA_CTL_EN4                                                  0x10
    uint64_t en5                                                     : 1;
#define MCA_CTL_EN5                                                  0x20
    uint64_t en6                                                     : 1;
#define MCA_CTL_EN6                                                  0x40
    uint64_t en7                                                     : 1;
#define MCA_CTL_EN7                                                  0x80
    uint64_t en8                                                     : 1;
#define MCA_CTL_EN8                                                  0x100
    uint64_t en9                                                     : 1;
#define MCA_CTL_EN9                                                  0x200
    uint64_t en10                                                    : 1;
#define MCA_CTL_EN10                                                 0x400
    uint64_t en11                                                    : 1;
#define MCA_CTL_EN11                                                 0x800
    uint64_t en12                                                    : 1;
#define MCA_CTL_EN12                                                 0x1000
    uint64_t en13                                                    : 1;
#define MCA_CTL_EN13                                                 0x2000
    uint64_t en14                                                    : 1;
#define MCA_CTL_EN14                                                 0x4000
    uint64_t en15                                                    : 1;
#define MCA_CTL_EN15                                                 0x8000
    uint64_t en16                                                    : 1;
#define MCA_CTL_EN16                                                 0x10000
    uint64_t en17                                                    : 1;
#define MCA_CTL_EN17                                                 0x20000
    uint64_t en18                                                    : 1;
#define MCA_CTL_EN18                                                 0x40000
    uint64_t en19                                                    : 1;
#define MCA_CTL_EN19                                                 0x80000
    uint64_t en20                                                    : 1;
#define MCA_CTL_EN20                                                 0x100000
    uint64_t en21                                                    : 1;
#define MCA_CTL_EN21                                                 0x200000
    uint64_t en22                                                    : 1;
#define MCA_CTL_EN22                                                 0x400000
    uint64_t en23                                                    : 1;
#define MCA_CTL_EN23                                                 0x800000
    uint64_t en24                                                    : 1;
#define MCA_CTL_EN24                                                 0x1000000
    uint64_t en25                                                    : 1;
#define MCA_CTL_EN25                                                 0x2000000
    uint64_t en26                                                    : 1;
#define MCA_CTL_EN26                                                 0x4000000
    uint64_t en27                                                    : 1;
#define MCA_CTL_EN27                                                 0x8000000
    uint64_t en28                                                    : 1;
#define MCA_CTL_EN28                                                 0x10000000
    uint64_t en29                                                    : 1;
#define MCA_CTL_EN29                                                 0x20000000
    uint64_t en30                                                    : 1;
#define MCA_CTL_EN30                                                 0x40000000
    uint64_t en31                                                    : 1;
#define MCA_CTL_EN31                                                 0x80000000
    uint64_t en32                                                    : 1;
#define MCA_CTL_EN32                                                 0x100000000
    uint64_t en33                                                    : 1;
#define MCA_CTL_EN33                                                 0x200000000
    uint64_t en34                                                    : 1;
#define MCA_CTL_EN34                                                 0x400000000
    uint64_t en35                                                    : 1;
#define MCA_CTL_EN35                                                 0x800000000
    uint64_t en36                                                    : 1;
#define MCA_CTL_EN36                                                 0x1000000000
    uint64_t en37                                                    : 1;
#define MCA_CTL_EN37                                                 0x2000000000
    uint64_t en38                                                    : 1;
#define MCA_CTL_EN38                                                 0x4000000000
    uint64_t en39                                                    : 1;
#define MCA_CTL_EN39                                                 0x8000000000
    uint64_t en40                                                    : 1;
#define MCA_CTL_EN40                                                 0x10000000000
    uint64_t en41                                                    : 1;
#define MCA_CTL_EN41                                                 0x20000000000
    uint64_t en42                                                    : 1;
#define MCA_CTL_EN42                                                 0x40000000000
    uint64_t en43                                                    : 1;
#define MCA_CTL_EN43                                                 0x80000000000
    uint64_t en44                                                    : 1;
#define MCA_CTL_EN44                                                 0x100000000000
    uint64_t en45                                                    : 1;
#define MCA_CTL_EN45                                                 0x200000000000
    uint64_t en46                                                    : 1;
#define MCA_CTL_EN46                                                 0x400000000000
    uint64_t en47                                                    : 1;
#define MCA_CTL_EN47                                                 0x800000000000
    uint64_t en48                                                    : 1;
#define MCA_CTL_EN48                                                 0x1000000000000
    uint64_t en49                                                    : 1;
#define MCA_CTL_EN49                                                 0x2000000000000
    uint64_t en50                                                    : 1;
#define MCA_CTL_EN50                                                 0x4000000000000
    uint64_t en51                                                    : 1;
#define MCA_CTL_EN51                                                 0x8000000000000
    uint64_t en52                                                    : 1;
#define MCA_CTL_EN52                                                 0x10000000000000
    uint64_t en53                                                    : 1;
#define MCA_CTL_EN53                                                 0x20000000000000
    uint64_t en54                                                    : 1;
#define MCA_CTL_EN54                                                 0x40000000000000
    uint64_t en55                                                    : 1;
#define MCA_CTL_EN55                                                 0x80000000000000
    uint64_t en56                                                    : 1;
#define MCA_CTL_EN56                                                 0x100000000000000
    uint64_t en57                                                    : 1;
#define MCA_CTL_EN57                                                 0x200000000000000
    uint64_t en58                                                    : 1;
#define MCA_CTL_EN58                                                 0x400000000000000
    uint64_t en59                                                    : 1;
#define MCA_CTL_EN59                                                 0x800000000000000
    uint64_t en60                                                    : 1;
#define MCA_CTL_EN60                                                 0x1000000000000000
    uint64_t en61                                                    : 1;
#define MCA_CTL_EN61                                                 0x2000000000000000
    uint64_t en62                                                    : 1;
#define MCA_CTL_EN62                                                 0x4000000000000000
    uint64_t en63                                                    : 1;
#define MCA_CTL_EN63                                                 0x8000000000000000
  };

  uint64_t Flags;
} mca_ctl;

typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MCA_STATUS_MCA_ERROR_CODE                                    0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MCA_STATUS_EXTENDED_ERROR_CODE                               0xFFFF0000
    uint64_t implementation_specific_32_42                           : 11;
#define MCA_STATUS_IMPLEMENTATION_SPECIFIC_32_42                     0x7FF00000000
    uint64_t poison                                                  : 1;
#define MCA_STATUS_POISON                                            0x80000000000
    uint64_t deferred                                                : 1;
#define MCA_STATUS_DEFERRED                                          0x100000000000
    uint64_t implementation_specific_45_52                           : 8;
#define MCA_STATUS_IMPLEMENTATION_SPECIFIC_45_52                     0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MCA_STATUS_SYNDV                                             0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MCA_STATUS_PHYSADDRV                                         0x40000000000000
    uint64_t tcc                                                     : 1;
#define MCA_STATUS_TCC                                               0x80000000000000
    uint64_t implementation_specific_56                              : 1;
#define MCA_STATUS_IMPLEMENTATION_SPECIFIC_56                        0x100000000000000
    uint64_t pcc                                                     : 1;
#define MCA_STATUS_PCC                                               0x200000000000000
    uint64_t addrv                                                   : 1;
#define MCA_STATUS_ADDRV                                             0x400000000000000
    uint64_t miscv                                                   : 1;
#define MCA_STATUS_MISCV                                             0x800000000000000
    uint64_t en                                                      : 1;
#define MCA_STATUS_EN                                                0x1000000000000000
    uint64_t uc                                                      : 1;
#define MCA_STATUS_UC                                                0x2000000000000000
    uint64_t over                                                    : 1;
#define MCA_STATUS_OVER                                              0x4000000000000000
    uint64_t val                                                     : 1;
#define MCA_STATUS_VAL                                               0x8000000000000000
  };

  uint64_t Flags;
} mca_status;

typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MCA_ADDR_ADDRESS                                             0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_addr;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MCA_MISC0_BLKP                                               0xFF000000
    uint64_t errct                                                   : 16;
#define MCA_MISC0_ERRCT                                              0xFFFF00000000
    uint64_t of                                                      : 1;
#define MCA_MISC0_OF                                                 0x1000000000000
    uint64_t intt                                                    : 2;
#define MCA_MISC0_INTT                                               0x6000000000000
    uint64_t cnte                                                    : 1;
#define MCA_MISC0_CNTE                                               0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MCA_MISC0_LVTOFF                                             0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
#define MCA_MISC0_INTP                                               0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MCA_MISC0_LKD                                                0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MCA_MISC0_CNTP                                               0x4000000000000000
    uint64_t val                                                     : 1;
#define MCA_MISC0_VAL                                                0x8000000000000000
  };

  uint64_t Flags;
} mca_misc0;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MCA_MISC1_BLKP                                               0xFF000000
    uint64_t errct                                                   : 16;
#define MCA_MISC1_ERRCT                                              0xFFFF00000000
    uint64_t of                                                      : 1;
#define MCA_MISC1_OF                                                 0x1000000000000
    uint64_t intt                                                    : 2;
#define MCA_MISC1_INTT                                               0x6000000000000
    uint64_t cnte                                                    : 1;
#define MCA_MISC1_CNTE                                               0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MCA_MISC1_LVTOFF                                             0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
#define MCA_MISC1_INTP                                               0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MCA_MISC1_LKD                                                0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MCA_MISC1_CNTP                                               0x4000000000000000
    uint64_t val                                                     : 1;
#define MCA_MISC1_VAL                                                0x8000000000000000
  };

  uint64_t Flags;
} mca_misc1;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MCA_MISC2_BLKP                                               0xFF000000
    uint64_t errct                                                   : 16;
#define MCA_MISC2_ERRCT                                              0xFFFF00000000
    uint64_t of                                                      : 1;
#define MCA_MISC2_OF                                                 0x1000000000000
    uint64_t intt                                                    : 2;
#define MCA_MISC2_INTT                                               0x6000000000000
    uint64_t cnte                                                    : 1;
#define MCA_MISC2_CNTE                                               0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MCA_MISC2_LVTOFF                                             0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
#define MCA_MISC2_INTP                                               0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MCA_MISC2_LKD                                                0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MCA_MISC2_CNTP                                               0x4000000000000000
    uint64_t val                                                     : 1;
#define MCA_MISC2_VAL                                                0x8000000000000000
  };

  uint64_t Flags;
} mca_misc2;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MCA_MISC3_BLKP                                               0xFF000000
    uint64_t errct                                                   : 16;
#define MCA_MISC3_ERRCT                                              0xFFFF00000000
    uint64_t of                                                      : 1;
#define MCA_MISC3_OF                                                 0x1000000000000
    uint64_t intt                                                    : 2;
#define MCA_MISC3_INTT                                               0x6000000000000
    uint64_t cnte                                                    : 1;
#define MCA_MISC3_CNTE                                               0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MCA_MISC3_LVTOFF                                             0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
#define MCA_MISC3_INTP                                               0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MCA_MISC3_LKD                                                0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MCA_MISC3_CNTP                                               0x4000000000000000
    uint64_t val                                                     : 1;
#define MCA_MISC3_VAL                                                0x8000000000000000
  };

  uint64_t Flags;
} mca_misc3;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MCA_MISC4_BLKP                                               0xFF000000
    uint64_t errct                                                   : 16;
#define MCA_MISC4_ERRCT                                              0xFFFF00000000
    uint64_t of                                                      : 1;
#define MCA_MISC4_OF                                                 0x1000000000000
    uint64_t intt                                                    : 2;
#define MCA_MISC4_INTT                                               0x6000000000000
    uint64_t cnte                                                    : 1;
#define MCA_MISC4_CNTE                                               0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MCA_MISC4_LVTOFF                                             0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
#define MCA_MISC4_INTP                                               0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MCA_MISC4_LKD                                                0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MCA_MISC4_CNTP                                               0x4000000000000000
    uint64_t val                                                     : 1;
#define MCA_MISC4_VAL                                                0x8000000000000000
  };

  uint64_t Flags;
} mca_misc4;

typedef union {
  struct {
    uint64_t mcax                                                    : 1;
#define MCA_CONFIG_MCAX                                              0x01
    uint64_t reserved_1                                              : 1;
    uint64_t deferred_logging_supported                              : 1;
#define MCA_CONFIG_DEFERRED_LOGGING_SUPPORTED                        0x04
    uint64_t reserved_2                                              : 2;
    uint64_t deferred_int_type_supported                             : 1;
#define MCA_CONFIG_DEFERRED_INT_TYPE_SUPPORTED                       0x20
    uint64_t fatal_mask_supported                                    : 1;
#define MCA_CONFIG_FATAL_MASK_SUPPORTED                              0x40
    uint64_t de_stat_err_code_supported                              : 1;
#define MCA_CONFIG_DE_STAT_ERR_CODE_SUPPORTED                        0x80
    uint64_t lsb_in_stat_supported                                   : 1;
#define MCA_CONFIG_LSB_IN_STAT_SUPPORTED                             0x100
    uint64_t fru_text_in_mca                                         : 1;
#define MCA_CONFIG_FRU_TEXT_IN_MCA                                   0x200
    uint64_t reserved_3                                              : 1;
    uint64_t phys_addr_v_supported                                   : 1;
#define MCA_CONFIG_PHYS_ADDR_V_SUPPORTED                             0x800
    uint64_t reserved_4                                              : 20;
    uint64_t mcax_en                                                 : 1;
#define MCA_CONFIG_MCAX_EN                                           0x100000000
    uint64_t reserved_5                                              : 1;
    uint64_t log_deferred_en                                         : 1;
#define MCA_CONFIG_LOG_DEFERRED_EN                                   0x400000000
    uint64_t reserved_6                                              : 2;
    uint64_t deferred_int_type                                       : 2;
#define MCA_CONFIG_DEFERRED_INT_TYPE                                 0x6000000000
    uint64_t reserved_7                                              : 1;
    uint64_t int_en                                                  : 1;
#define MCA_CONFIG_INT_EN                                            0x10000000000
    uint64_t reserved_8                                              : 23;
  };

  uint64_t Flags;
} mca_config;

typedef union {
  struct {
    uint64_t instance_id                                             : 32;
#define MCA_IPID_INSTANCE_ID                                         0xFFFFFFFF
    uint64_t hwid                                                    : 12;
#define MCA_IPID_HWID                                                0xFFF00000000
    uint64_t instance_id_hi                                          : 4;
#define MCA_IPID_INSTANCE_ID_HI                                      0xF00000000000
    uint64_t mca_type                                                : 16;
#define MCA_IPID_MCA_TYPE                                            0xFFFF000000000000
  };

  uint64_t Flags;
} mca_ipid;

typedef union {
  struct {
    uint64_t syndrome                                                : 64;
#define MCA_SYND_SYNDROME                                            0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_synd;

typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MCA_DESTAT_MCA_ERROR_CODE                                    0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MCA_DESTAT_EXTENDED_ERROR_CODE                               0xFFFF0000
    uint64_t model_dependent_32_43                                   : 12;
#define MCA_DESTAT_MODEL_DEPENDENT_32_43                             0xFFF00000000
    uint64_t deferred                                                : 1;
#define MCA_DESTAT_DEFERRED                                          0x100000000000
    uint64_t model_dependent_45_52                                   : 8;
#define MCA_DESTAT_MODEL_DEPENDENT_45_52                             0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MCA_DESTAT_SYNDV                                             0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MCA_DESTAT_PHYSADDRV                                         0x40000000000000
    uint64_t model_dependent_55_57                                   : 3;
#define MCA_DESTAT_MODEL_DEPENDENT_55_57                             0x380000000000000
    uint64_t addrv                                                   : 1;
#define MCA_DESTAT_ADDRV                                             0x400000000000000
    uint64_t model_dependent_59_61                                   : 3;
#define MCA_DESTAT_MODEL_DEPENDENT_59_61                             0x3800000000000000
    uint64_t overflow                                                : 1;
#define MCA_DESTAT_OVERFLOW                                          0x4000000000000000
    uint64_t valid                                                   : 1;
#define MCA_DESTAT_VALID                                             0x8000000000000000
  };

  uint64_t Flags;
} mca_destat;

typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MCA_DEADDR_ADDRESS                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_deaddr;

typedef union {
  struct {
    uint64_t syndrome                                                : 64;
#define MCA_SYND1_SYNDROME                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_synd1;

typedef union {
  struct {
    uint64_t syndrome                                                : 64;
#define MCA_SYND2_SYNDROME                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} mca_synd2;

#define CORRECTED                                                    0x00000000
#define DEFERRED                                                     0x00000001
#define UNCORRECTED                                                  0x00000002

#define MCA_DEFERRED_INT_TYPE_NO_INTERRUPT                           0x00000000
#define MCA_DEFERRED_INT_TYPE_APIC                                   0x00000001
#define MCA_DEFERRED_INT_TYPE_SMI                                    0x00000002
#define MCA_DEFERRED_INT_TYPE_RESERVED                               0x00000003

#define MCA_MISC_INTERRUPT_TYPE_NO_INTERRUPT                         0x00000000
#define MCA_MISC_INTERRUPT_TYPE_APIC                                 0x00000001
#define MCA_MISC_INTERRUPT_TYPE_RESERVED_2                           0x00000002
#define MCA_MISC_INTERRUPT_TYPE_RESERVED_3                           0x00000003

#define CPU_WATCHDOG_TIMER_TIME_BASE_ONE_MILLISECOND                 0x00000000
#define CPU_WATCHDOG_TIMER_TIME_BASE_ONE_MICROSECOND                 0x00000001
#define CPU_WATCHDOG_TIMER_TIME_BASE_RESERVED_2                      0x00000002
#define CPU_WATCHDOG_TIMER_TIME_BASE_RESERVED_3                      0x00000003

#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_4095                   0x00000000
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_2047                   0x00000001
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_1023                   0x00000002
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_511                    0x00000003
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_255                    0x00000004
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_127                    0x00000005
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_63                     0x00000006
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_31                     0x00000007
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_8191                   0x00000008
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_COUNT_16383                  0x00000009
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_RESERVED_10                  0x0000000A
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_RESERVED_11                  0x0000000B
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_RESERVED_12                  0x0000000C
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_RESERVED_13                  0x0000000D
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_RESERVED_14                  0x0000000E
#define CPU_WATCHDOG_TIMER_COUNT_SELECT_RESERVED_15                  0x0000000F

/**
 * @}
 */

/**
 * @defgroup debug \
 *           AMD64 software debug registers, DebugCtl and LBR MSR layouts, and LBR stack entry format (APM Vol2 Chapter 13)
 * @{
 */
typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
#define DR0_BREAKPOINT_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} dr0;

typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
#define DR1_BREAKPOINT_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} dr1;

typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
#define DR2_BREAKPOINT_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} dr2;

typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
#define DR3_BREAKPOINT_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} dr3;

typedef union {
  struct {
    uint64_t reserved_0_63                                           : 64;
#define DR4_RESERVED_0_63                                            0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} dr4;

typedef union {
  struct {
    uint64_t reserved_0_63                                           : 64;
#define DR5_RESERVED_0_63                                            0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} dr5;

typedef union {
  struct {
    uint64_t b0                                                      : 1;
#define DR6_B0                                                       0x01
    uint64_t b1                                                      : 1;
#define DR6_B1                                                       0x02
    uint64_t b2                                                      : 1;
#define DR6_B2                                                       0x04
    uint64_t b3                                                      : 1;
#define DR6_B3                                                       0x08
    uint64_t reserved_4_10                                           : 7;
#define DR6_RESERVED_4_10                                            0x7F0
    uint64_t bld                                                     : 1;
#define DR6_BLD                                                      0x800
    uint64_t reserved_12                                             : 1;
#define DR6_RESERVED_12                                              0x1000
    uint64_t bd                                                      : 1;
#define DR6_BD                                                       0x2000
    uint64_t bs                                                      : 1;
#define DR6_BS                                                       0x4000
    uint64_t bt                                                      : 1;
#define DR6_BT                                                       0x8000
    uint64_t reserved_16_31                                          : 16;
#define DR6_RESERVED_16_31                                           0xFFFF0000
    uint64_t reserved_32_63                                          : 32;
#define DR6_RESERVED_32_63                                           0xFFFFFFFF00000000
  };

  uint64_t Flags;
} dr6;

typedef union {
  struct {
    uint64_t l0                                                      : 1;
#define DR7_L0                                                       0x01
    uint64_t g0                                                      : 1;
#define DR7_G0                                                       0x02
    uint64_t l1                                                      : 1;
#define DR7_L1                                                       0x04
    uint64_t g1                                                      : 1;
#define DR7_G1                                                       0x08
    uint64_t l2                                                      : 1;
#define DR7_L2                                                       0x10
    uint64_t g2                                                      : 1;
#define DR7_G2                                                       0x20
    uint64_t l3                                                      : 1;
#define DR7_L3                                                       0x40
    uint64_t g3                                                      : 1;
#define DR7_G3                                                       0x80
    uint64_t le                                                      : 1;
#define DR7_LE                                                       0x100
    uint64_t ge                                                      : 1;
#define DR7_GE                                                       0x200
    uint64_t reserved_10                                             : 1;
#define DR7_RESERVED_10                                              0x400
    uint64_t reserved_11_12                                          : 2;
#define DR7_RESERVED_11_12                                           0x1800
    uint64_t gd                                                      : 1;
#define DR7_GD                                                       0x2000
    uint64_t reserved_14_15                                          : 2;
#define DR7_RESERVED_14_15                                           0xC000
    uint64_t r_w0                                                    : 2;
#define DR7_R_W0                                                     0x30000
    uint64_t len0                                                    : 2;
#define DR7_LEN0                                                     0xC0000
    uint64_t r_w1                                                    : 2;
#define DR7_R_W1                                                     0x300000
    uint64_t len1                                                    : 2;
#define DR7_LEN1                                                     0xC00000
    uint64_t r_w2                                                    : 2;
#define DR7_R_W2                                                     0x3000000
    uint64_t len2                                                    : 2;
#define DR7_LEN2                                                     0xC000000
    uint64_t r_w3                                                    : 2;
#define DR7_R_W3                                                     0x30000000
    uint64_t len3                                                    : 2;
#define DR7_LEN3                                                     0xC0000000
    uint64_t reserved_32_63                                          : 32;
#define DR7_RESERVED_32_63                                           0xFFFFFFFF00000000
  };

  uint64_t Flags;
} dr7;

typedef union {
  struct {
    uint64_t lbr                                                     : 1;
#define DEBUG_CTL_LBR                                                0x01
    uint64_t btf                                                     : 1;
#define DEBUG_CTL_BTF                                                0x02
    uint64_t blckdb                                                  : 1;
#define DEBUG_CTL_BLCKDB                                             0x04
    uint64_t reserved_3_6                                            : 4;
#define DEBUG_CTL_RESERVED_3_6                                       0x78
    uint64_t reserved_7_10                                           : 4;
#define DEBUG_CTL_RESERVED_7_10                                      0x780
    uint64_t flbri                                                   : 1;
#define DEBUG_CTL_FLBRI                                              0x800
    uint64_t fpmci                                                   : 1;
#define DEBUG_CTL_FPMCI                                              0x1000
    uint64_t reserved_13_63                                          : 51;
#define DEBUG_CTL_RESERVED_13_63                                     0xFFFFFFFFFFFFE000
  };

  uint64_t Flags;
} debug_ctl;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
#define LAST_BRANCH_FROM_IP_SEGMENT_OFFSET                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} last_branch_from_ip;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
#define LAST_BRANCH_TO_IP_SEGMENT_OFFSET                             0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} last_branch_to_ip;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
#define LAST_INT_FROM_IP_SEGMENT_OFFSET                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} last_int_from_ip;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
#define LAST_INT_TO_IP_SEGMENT_OFFSET                                0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} last_int_to_ip;

typedef union {
  struct {
    uint64_t reserved_0_5                                            : 6;
#define DEBUG_EXTN_CTL_RESERVED_0_5                                  0x3F
    uint64_t lbrse                                                   : 1;
#define DEBUG_EXTN_CTL_LBRSE                                         0x40
    uint64_t reserved_7_63                                           : 57;
#define DEBUG_EXTN_CTL_RESERVED_7_63                                 0xFFFFFFFFFFFFFF80
  };

  uint64_t Flags;
} debug_extn_ctl;

typedef union {
  struct {
    uint64_t branch_from_ip                                          : 57;
#define LAST_BRANCH_STACK_FROM_IP_BRANCH_FROM_IP                     0x1FFFFFFFFFFFFFF
    uint64_t reserved_57_62                                          : 6;
#define LAST_BRANCH_STACK_FROM_IP_RESERVED_57_62                     0x7E00000000000000
    uint64_t m                                                       : 1;
#define LAST_BRANCH_STACK_FROM_IP_M                                  0x8000000000000000
  };

  uint64_t Flags;
} last_branch_stack_from_ip;

typedef union {
  struct {
    uint64_t branch_to_ip                                            : 57;
#define LAST_BRANCH_STACK_TO_IP_BRANCH_TO_IP                         0x1FFFFFFFFFFFFFF
    uint64_t reserved_57_61                                          : 5;
#define LAST_BRANCH_STACK_TO_IP_RESERVED_57_61                       0x3E00000000000000
    uint64_t spec                                                    : 1;
#define LAST_BRANCH_STACK_TO_IP_SPEC                                 0x4000000000000000
    uint64_t v                                                       : 1;
#define LAST_BRANCH_STACK_TO_IP_V                                    0x8000000000000000
  };

  uint64_t Flags;
} last_branch_stack_to_ip;

typedef union {
  struct {
    uint64_t cpl_eq0                                                 : 1;
#define LAST_BRANCH_STACK_SELECT_CPL_EQ0                             0x01
    uint64_t cpl_gt0                                                 : 1;
#define LAST_BRANCH_STACK_SELECT_CPL_GT0                             0x02
    uint64_t jcc                                                     : 1;
#define LAST_BRANCH_STACK_SELECT_JCC                                 0x04
    uint64_t call_near_rel                                           : 1;
#define LAST_BRANCH_STACK_SELECT_CALL_NEAR_REL                       0x08
    uint64_t call_near_ind                                           : 1;
#define LAST_BRANCH_STACK_SELECT_CALL_NEAR_IND                       0x10
    uint64_t ret_near                                                : 1;
#define LAST_BRANCH_STACK_SELECT_RET_NEAR                            0x20
    uint64_t jmp_near_ind                                            : 1;
#define LAST_BRANCH_STACK_SELECT_JMP_NEAR_IND                        0x40
    uint64_t jmp_near_rel                                            : 1;
#define LAST_BRANCH_STACK_SELECT_JMP_NEAR_REL                        0x80
    uint64_t far_branch                                              : 1;
#define LAST_BRANCH_STACK_SELECT_FAR_BRANCH                          0x100
    uint64_t reserved_9_63                                           : 55;
#define LAST_BRANCH_STACK_SELECT_RESERVED_9_63                       0xFFFFFFFFFFFFFE00
  };

  uint64_t Flags;
} last_branch_stack_select;

#pragma pack(push, 1)
typedef struct {
  uint64_t from_ip;
  uint64_t to_ip;
} lbr_stack;
#pragma pack(pop)

#define DEBUG_BREAKPOINT_RW_INSTRUCTION_EXECUTION                    0x00000000
#define DEBUG_BREAKPOINT_RW_DATA_WRITE                               0x00000001
#define DEBUG_BREAKPOINT_RW_IO_READ_WRITE                            0x00000002
#define DEBUG_BREAKPOINT_RW_DATA_READ_WRITE                          0x00000003

#define BYTES_1                                                      0x00000000
#define BYTES_2                                                      0x00000001
#define BYTES_8                                                      0x00000002
#define BYTES_4                                                      0x00000003

/**
 * @}
 */

/**
 * @defgroup perf \
 *           AMD64 core, Northbridge, and L2I performance event-select and counter registers (APM Vol2 Chapter 13, Section
 *           13.2)
 * @{
 */
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define PERF_CTR0_COUNT                                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} perf_ctr0;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define PERF_CTR1_COUNT                                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} perf_ctr1;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define PERF_CTR2_COUNT                                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} perf_ctr2;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define PERF_CTR3_COUNT                                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} perf_ctr3;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define PERF_CTR4_COUNT                                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} perf_ctr4;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define PERF_CTR5_COUNT                                              0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} perf_ctr5;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define PERF_EVT_SEL0_EVENT_SELECT_7_0                               0xFF
    uint64_t unit_mask                                               : 8;
#define PERF_EVT_SEL0_UNIT_MASK                                      0xFF00
    uint64_t usr                                                     : 1;
#define PERF_EVT_SEL0_USR                                            0x10000
    uint64_t os                                                      : 1;
#define PERF_EVT_SEL0_OS                                             0x20000
    uint64_t edge                                                    : 1;
#define PERF_EVT_SEL0_EDGE                                           0x40000
    uint64_t reserved_19                                             : 1;
#define PERF_EVT_SEL0_RESERVED_19                                    0x80000
    uint64_t int_                                                    : 1;
#define PERF_EVT_SEL0_INT                                            0x100000
    uint64_t reserved_21                                             : 1;
#define PERF_EVT_SEL0_RESERVED_21                                    0x200000
    uint64_t en                                                      : 1;
#define PERF_EVT_SEL0_EN                                             0x400000
    uint64_t inv                                                     : 1;
#define PERF_EVT_SEL0_INV                                            0x800000
    uint64_t cnt_mask                                                : 8;
#define PERF_EVT_SEL0_CNT_MASK                                       0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define PERF_EVT_SEL0_EVENT_SELECT_11_8                              0xF00000000
    uint64_t reserved_36_39                                          : 4;
#define PERF_EVT_SEL0_RESERVED_36_39                                 0xF000000000
    uint64_t hg_only                                                 : 2;
#define PERF_EVT_SEL0_HG_ONLY                                        0x30000000000
    uint64_t reserved_42                                             : 1;
#define PERF_EVT_SEL0_RESERVED_42                                    0x40000000000
    uint64_t reserved_43                                             : 1;
#define PERF_EVT_SEL0_RESERVED_43                                    0x80000000000
    uint64_t reserved_44_63                                          : 20;
#define PERF_EVT_SEL0_RESERVED_44_63                                 0xFFFFF00000000000
  };

  uint64_t Flags;
} perf_evt_sel0;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define PERF_EVT_SEL1_EVENT_SELECT_7_0                               0xFF
    uint64_t unit_mask                                               : 8;
#define PERF_EVT_SEL1_UNIT_MASK                                      0xFF00
    uint64_t usr                                                     : 1;
#define PERF_EVT_SEL1_USR                                            0x10000
    uint64_t os                                                      : 1;
#define PERF_EVT_SEL1_OS                                             0x20000
    uint64_t edge                                                    : 1;
#define PERF_EVT_SEL1_EDGE                                           0x40000
    uint64_t reserved_19                                             : 1;
#define PERF_EVT_SEL1_RESERVED_19                                    0x80000
    uint64_t int_                                                    : 1;
#define PERF_EVT_SEL1_INT                                            0x100000
    uint64_t reserved_21                                             : 1;
#define PERF_EVT_SEL1_RESERVED_21                                    0x200000
    uint64_t en                                                      : 1;
#define PERF_EVT_SEL1_EN                                             0x400000
    uint64_t inv                                                     : 1;
#define PERF_EVT_SEL1_INV                                            0x800000
    uint64_t cnt_mask                                                : 8;
#define PERF_EVT_SEL1_CNT_MASK                                       0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define PERF_EVT_SEL1_EVENT_SELECT_11_8                              0xF00000000
    uint64_t reserved_36_39                                          : 4;
#define PERF_EVT_SEL1_RESERVED_36_39                                 0xF000000000
    uint64_t hg_only                                                 : 2;
#define PERF_EVT_SEL1_HG_ONLY                                        0x30000000000
    uint64_t reserved_42                                             : 1;
#define PERF_EVT_SEL1_RESERVED_42                                    0x40000000000
    uint64_t reserved_43                                             : 1;
#define PERF_EVT_SEL1_RESERVED_43                                    0x80000000000
    uint64_t reserved_44_63                                          : 20;
#define PERF_EVT_SEL1_RESERVED_44_63                                 0xFFFFF00000000000
  };

  uint64_t Flags;
} perf_evt_sel1;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define PERF_EVT_SEL2_EVENT_SELECT_7_0                               0xFF
    uint64_t unit_mask                                               : 8;
#define PERF_EVT_SEL2_UNIT_MASK                                      0xFF00
    uint64_t usr                                                     : 1;
#define PERF_EVT_SEL2_USR                                            0x10000
    uint64_t os                                                      : 1;
#define PERF_EVT_SEL2_OS                                             0x20000
    uint64_t edge                                                    : 1;
#define PERF_EVT_SEL2_EDGE                                           0x40000
    uint64_t reserved_19                                             : 1;
#define PERF_EVT_SEL2_RESERVED_19                                    0x80000
    uint64_t int_                                                    : 1;
#define PERF_EVT_SEL2_INT                                            0x100000
    uint64_t reserved_21                                             : 1;
#define PERF_EVT_SEL2_RESERVED_21                                    0x200000
    uint64_t en                                                      : 1;
#define PERF_EVT_SEL2_EN                                             0x400000
    uint64_t inv                                                     : 1;
#define PERF_EVT_SEL2_INV                                            0x800000
    uint64_t cnt_mask                                                : 8;
#define PERF_EVT_SEL2_CNT_MASK                                       0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define PERF_EVT_SEL2_EVENT_SELECT_11_8                              0xF00000000
    uint64_t reserved_36_39                                          : 4;
#define PERF_EVT_SEL2_RESERVED_36_39                                 0xF000000000
    uint64_t hg_only                                                 : 2;
#define PERF_EVT_SEL2_HG_ONLY                                        0x30000000000
    uint64_t reserved_42                                             : 1;
#define PERF_EVT_SEL2_RESERVED_42                                    0x40000000000
    uint64_t prec_ret                                                : 1;
#define PERF_EVT_SEL2_PREC_RET                                       0x80000000000
    uint64_t reserved_44_63                                          : 20;
#define PERF_EVT_SEL2_RESERVED_44_63                                 0xFFFFF00000000000
  };

  uint64_t Flags;
} perf_evt_sel2;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define PERF_EVT_SEL3_EVENT_SELECT_7_0                               0xFF
    uint64_t unit_mask                                               : 8;
#define PERF_EVT_SEL3_UNIT_MASK                                      0xFF00
    uint64_t usr                                                     : 1;
#define PERF_EVT_SEL3_USR                                            0x10000
    uint64_t os                                                      : 1;
#define PERF_EVT_SEL3_OS                                             0x20000
    uint64_t edge                                                    : 1;
#define PERF_EVT_SEL3_EDGE                                           0x40000
    uint64_t reserved_19                                             : 1;
#define PERF_EVT_SEL3_RESERVED_19                                    0x80000
    uint64_t int_                                                    : 1;
#define PERF_EVT_SEL3_INT                                            0x100000
    uint64_t reserved_21                                             : 1;
#define PERF_EVT_SEL3_RESERVED_21                                    0x200000
    uint64_t en                                                      : 1;
#define PERF_EVT_SEL3_EN                                             0x400000
    uint64_t inv                                                     : 1;
#define PERF_EVT_SEL3_INV                                            0x800000
    uint64_t cnt_mask                                                : 8;
#define PERF_EVT_SEL3_CNT_MASK                                       0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define PERF_EVT_SEL3_EVENT_SELECT_11_8                              0xF00000000
    uint64_t reserved_36_39                                          : 4;
#define PERF_EVT_SEL3_RESERVED_36_39                                 0xF000000000
    uint64_t hg_only                                                 : 2;
#define PERF_EVT_SEL3_HG_ONLY                                        0x30000000000
    uint64_t reserved_42                                             : 1;
#define PERF_EVT_SEL3_RESERVED_42                                    0x40000000000
    uint64_t reserved_43                                             : 1;
#define PERF_EVT_SEL3_RESERVED_43                                    0x80000000000
    uint64_t reserved_44_63                                          : 20;
#define PERF_EVT_SEL3_RESERVED_44_63                                 0xFFFFF00000000000
  };

  uint64_t Flags;
} perf_evt_sel3;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define PERF_EVT_SEL4_EVENT_SELECT_7_0                               0xFF
    uint64_t unit_mask                                               : 8;
#define PERF_EVT_SEL4_UNIT_MASK                                      0xFF00
    uint64_t usr                                                     : 1;
#define PERF_EVT_SEL4_USR                                            0x10000
    uint64_t os                                                      : 1;
#define PERF_EVT_SEL4_OS                                             0x20000
    uint64_t edge                                                    : 1;
#define PERF_EVT_SEL4_EDGE                                           0x40000
    uint64_t reserved_19                                             : 1;
#define PERF_EVT_SEL4_RESERVED_19                                    0x80000
    uint64_t int_                                                    : 1;
#define PERF_EVT_SEL4_INT                                            0x100000
    uint64_t reserved_21                                             : 1;
#define PERF_EVT_SEL4_RESERVED_21                                    0x200000
    uint64_t en                                                      : 1;
#define PERF_EVT_SEL4_EN                                             0x400000
    uint64_t inv                                                     : 1;
#define PERF_EVT_SEL4_INV                                            0x800000
    uint64_t cnt_mask                                                : 8;
#define PERF_EVT_SEL4_CNT_MASK                                       0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define PERF_EVT_SEL4_EVENT_SELECT_11_8                              0xF00000000
    uint64_t reserved_36_39                                          : 4;
#define PERF_EVT_SEL4_RESERVED_36_39                                 0xF000000000
    uint64_t hg_only                                                 : 2;
#define PERF_EVT_SEL4_HG_ONLY                                        0x30000000000
    uint64_t reserved_42                                             : 1;
#define PERF_EVT_SEL4_RESERVED_42                                    0x40000000000
    uint64_t reserved_43                                             : 1;
#define PERF_EVT_SEL4_RESERVED_43                                    0x80000000000
    uint64_t reserved_44_63                                          : 20;
#define PERF_EVT_SEL4_RESERVED_44_63                                 0xFFFFF00000000000
  };

  uint64_t Flags;
} perf_evt_sel4;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define PERF_EVT_SEL5_EVENT_SELECT_7_0                               0xFF
    uint64_t unit_mask                                               : 8;
#define PERF_EVT_SEL5_UNIT_MASK                                      0xFF00
    uint64_t usr                                                     : 1;
#define PERF_EVT_SEL5_USR                                            0x10000
    uint64_t os                                                      : 1;
#define PERF_EVT_SEL5_OS                                             0x20000
    uint64_t edge                                                    : 1;
#define PERF_EVT_SEL5_EDGE                                           0x40000
    uint64_t reserved_19                                             : 1;
#define PERF_EVT_SEL5_RESERVED_19                                    0x80000
    uint64_t int_                                                    : 1;
#define PERF_EVT_SEL5_INT                                            0x100000
    uint64_t reserved_21                                             : 1;
#define PERF_EVT_SEL5_RESERVED_21                                    0x200000
    uint64_t en                                                      : 1;
#define PERF_EVT_SEL5_EN                                             0x400000
    uint64_t inv                                                     : 1;
#define PERF_EVT_SEL5_INV                                            0x800000
    uint64_t cnt_mask                                                : 8;
#define PERF_EVT_SEL5_CNT_MASK                                       0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define PERF_EVT_SEL5_EVENT_SELECT_11_8                              0xF00000000
    uint64_t reserved_36_39                                          : 4;
#define PERF_EVT_SEL5_RESERVED_36_39                                 0xF000000000
    uint64_t hg_only                                                 : 2;
#define PERF_EVT_SEL5_HG_ONLY                                        0x30000000000
    uint64_t reserved_42                                             : 1;
#define PERF_EVT_SEL5_RESERVED_42                                    0x40000000000
    uint64_t reserved_43                                             : 1;
#define PERF_EVT_SEL5_RESERVED_43                                    0x80000000000
    uint64_t reserved_44_63                                          : 20;
#define PERF_EVT_SEL5_RESERVED_44_63                                 0xFFFFF00000000000
  };

  uint64_t Flags;
} perf_evt_sel5;

typedef union {
  struct {
    uint64_t en                                                      : 6;
#define PERF_CNTR_GLOBAL_CTL_EN                                      0x3F
    uint64_t reserved_6_63                                           : 58;
#define PERF_CNTR_GLOBAL_CTL_RESERVED_6_63                           0xFFFFFFFFFFFFFFC0
  };

  uint64_t Flags;
} perf_cntr_global_ctl;

typedef union {
  struct {
    uint64_t cnt_of                                                  : 6;
#define PERF_CNTR_GLOBAL_STATUS_CNT_OF                               0x3F
    uint64_t reserved_6_57                                           : 52;
#define PERF_CNTR_GLOBAL_STATUS_RESERVED_6_57                        0x3FFFFFFFFFFFFC0
    uint64_t lbrsf                                                   : 1;
#define PERF_CNTR_GLOBAL_STATUS_LBRSF                                0x400000000000000
    uint64_t pmcf                                                    : 1;
#define PERF_CNTR_GLOBAL_STATUS_PMCF                                 0x800000000000000
    uint64_t reserved_60_63                                          : 4;
#define PERF_CNTR_GLOBAL_STATUS_RESERVED_60_63                       0xF000000000000000
  };

  uint64_t Flags;
} perf_cntr_global_status;

typedef union {
  struct {
    uint64_t s_cnt_of                                                : 6;
#define PERF_CNTR_GLOBAL_STATUS_SET_S_CNT_OF                         0x3F
    uint64_t reserved_6_57                                           : 52;
#define PERF_CNTR_GLOBAL_STATUS_SET_RESERVED_6_57                    0x3FFFFFFFFFFFFC0
    uint64_t s_lbrsf                                                 : 1;
#define PERF_CNTR_GLOBAL_STATUS_SET_S_LBRSF                          0x400000000000000
    uint64_t s_pmcf                                                  : 1;
#define PERF_CNTR_GLOBAL_STATUS_SET_S_PMCF                           0x800000000000000
    uint64_t reserved_60_63                                          : 4;
#define PERF_CNTR_GLOBAL_STATUS_SET_RESERVED_60_63                   0xF000000000000000
  };

  uint64_t Flags;
} perf_cntr_global_status_set;

typedef union {
  struct {
    uint64_t c_cnt_of                                                : 6;
#define PERF_CNTR_GLOBAL_STATUS_CLR_C_CNT_OF                         0x3F
    uint64_t reserved_6_57                                           : 52;
#define PERF_CNTR_GLOBAL_STATUS_CLR_RESERVED_6_57                    0x3FFFFFFFFFFFFC0
    uint64_t c_lbrsf                                                 : 1;
#define PERF_CNTR_GLOBAL_STATUS_CLR_C_LBRSF                          0x400000000000000
    uint64_t c_pmcf                                                  : 1;
#define PERF_CNTR_GLOBAL_STATUS_CLR_C_PMCF                           0x800000000000000
    uint64_t reserved_60_63                                          : 4;
#define PERF_CNTR_GLOBAL_STATUS_CLR_RESERVED_60_63                   0xF000000000000000
  };

  uint64_t Flags;
} perf_cntr_global_status_clr;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define NB_PERF_EVT_SEL0_EVENT_SELECT_7_0                            0xFF
    uint64_t unit_mask                                               : 8;
#define NB_PERF_EVT_SEL0_UNIT_MASK                                   0xFF00
    uint64_t reserved_16_19                                          : 4;
#define NB_PERF_EVT_SEL0_RESERVED_16_19                              0xF0000
    uint64_t int_                                                    : 1;
#define NB_PERF_EVT_SEL0_INT                                         0x100000
    uint64_t reserved_21                                             : 1;
#define NB_PERF_EVT_SEL0_RESERVED_21                                 0x200000
    uint64_t en                                                      : 1;
#define NB_PERF_EVT_SEL0_EN                                          0x400000
    uint64_t reserved_23_31                                          : 9;
#define NB_PERF_EVT_SEL0_RESERVED_23_31                              0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define NB_PERF_EVT_SEL0_EVENT_SELECT_11_8                           0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define NB_PERF_EVT_SEL0_RESERVED_36_63                              0xFFFFFFF000000000
  };

  uint64_t Flags;
} nb_perf_evt_sel0;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define NB_PERF_CTR0_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} nb_perf_ctr0;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define NB_PERF_EVT_SEL1_EVENT_SELECT_7_0                            0xFF
    uint64_t unit_mask                                               : 8;
#define NB_PERF_EVT_SEL1_UNIT_MASK                                   0xFF00
    uint64_t reserved_16_19                                          : 4;
#define NB_PERF_EVT_SEL1_RESERVED_16_19                              0xF0000
    uint64_t int_                                                    : 1;
#define NB_PERF_EVT_SEL1_INT                                         0x100000
    uint64_t reserved_21                                             : 1;
#define NB_PERF_EVT_SEL1_RESERVED_21                                 0x200000
    uint64_t en                                                      : 1;
#define NB_PERF_EVT_SEL1_EN                                          0x400000
    uint64_t reserved_23_31                                          : 9;
#define NB_PERF_EVT_SEL1_RESERVED_23_31                              0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define NB_PERF_EVT_SEL1_EVENT_SELECT_11_8                           0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define NB_PERF_EVT_SEL1_RESERVED_36_63                              0xFFFFFFF000000000
  };

  uint64_t Flags;
} nb_perf_evt_sel1;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define NB_PERF_CTR1_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} nb_perf_ctr1;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define NB_PERF_EVT_SEL2_EVENT_SELECT_7_0                            0xFF
    uint64_t unit_mask                                               : 8;
#define NB_PERF_EVT_SEL2_UNIT_MASK                                   0xFF00
    uint64_t reserved_16_19                                          : 4;
#define NB_PERF_EVT_SEL2_RESERVED_16_19                              0xF0000
    uint64_t int_                                                    : 1;
#define NB_PERF_EVT_SEL2_INT                                         0x100000
    uint64_t reserved_21                                             : 1;
#define NB_PERF_EVT_SEL2_RESERVED_21                                 0x200000
    uint64_t en                                                      : 1;
#define NB_PERF_EVT_SEL2_EN                                          0x400000
    uint64_t reserved_23_31                                          : 9;
#define NB_PERF_EVT_SEL2_RESERVED_23_31                              0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define NB_PERF_EVT_SEL2_EVENT_SELECT_11_8                           0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define NB_PERF_EVT_SEL2_RESERVED_36_63                              0xFFFFFFF000000000
  };

  uint64_t Flags;
} nb_perf_evt_sel2;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define NB_PERF_CTR2_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} nb_perf_ctr2;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define NB_PERF_EVT_SEL3_EVENT_SELECT_7_0                            0xFF
    uint64_t unit_mask                                               : 8;
#define NB_PERF_EVT_SEL3_UNIT_MASK                                   0xFF00
    uint64_t reserved_16_19                                          : 4;
#define NB_PERF_EVT_SEL3_RESERVED_16_19                              0xF0000
    uint64_t int_                                                    : 1;
#define NB_PERF_EVT_SEL3_INT                                         0x100000
    uint64_t reserved_21                                             : 1;
#define NB_PERF_EVT_SEL3_RESERVED_21                                 0x200000
    uint64_t en                                                      : 1;
#define NB_PERF_EVT_SEL3_EN                                          0x400000
    uint64_t reserved_23_31                                          : 9;
#define NB_PERF_EVT_SEL3_RESERVED_23_31                              0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define NB_PERF_EVT_SEL3_EVENT_SELECT_11_8                           0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define NB_PERF_EVT_SEL3_RESERVED_36_63                              0xFFFFFFF000000000
  };

  uint64_t Flags;
} nb_perf_evt_sel3;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define NB_PERF_CTR3_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} nb_perf_ctr3;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define L2I_PERF_EVT_SEL0_EVENT_SELECT_7_0                           0xFF
    uint64_t unit_mask                                               : 8;
#define L2I_PERF_EVT_SEL0_UNIT_MASK                                  0xFF00
    uint64_t reserved_16_19                                          : 4;
#define L2I_PERF_EVT_SEL0_RESERVED_16_19                             0xF0000
    uint64_t int_                                                    : 1;
#define L2I_PERF_EVT_SEL0_INT                                        0x100000
    uint64_t reserved_21                                             : 1;
#define L2I_PERF_EVT_SEL0_RESERVED_21                                0x200000
    uint64_t en                                                      : 1;
#define L2I_PERF_EVT_SEL0_EN                                         0x400000
    uint64_t reserved_23_31                                          : 9;
#define L2I_PERF_EVT_SEL0_RESERVED_23_31                             0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define L2I_PERF_EVT_SEL0_EVENT_SELECT_11_8                          0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define L2I_PERF_EVT_SEL0_RESERVED_36_63                             0xFFFFFFF000000000
  };

  uint64_t Flags;
} l2i_perf_evt_sel0;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define L2I_PERF_CTR0_COUNT                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} l2i_perf_ctr0;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define L2I_PERF_EVT_SEL1_EVENT_SELECT_7_0                           0xFF
    uint64_t unit_mask                                               : 8;
#define L2I_PERF_EVT_SEL1_UNIT_MASK                                  0xFF00
    uint64_t reserved_16_19                                          : 4;
#define L2I_PERF_EVT_SEL1_RESERVED_16_19                             0xF0000
    uint64_t int_                                                    : 1;
#define L2I_PERF_EVT_SEL1_INT                                        0x100000
    uint64_t reserved_21                                             : 1;
#define L2I_PERF_EVT_SEL1_RESERVED_21                                0x200000
    uint64_t en                                                      : 1;
#define L2I_PERF_EVT_SEL1_EN                                         0x400000
    uint64_t reserved_23_31                                          : 9;
#define L2I_PERF_EVT_SEL1_RESERVED_23_31                             0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define L2I_PERF_EVT_SEL1_EVENT_SELECT_11_8                          0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define L2I_PERF_EVT_SEL1_RESERVED_36_63                             0xFFFFFFF000000000
  };

  uint64_t Flags;
} l2i_perf_evt_sel1;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define L2I_PERF_CTR1_COUNT                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} l2i_perf_ctr1;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define L2I_PERF_EVT_SEL2_EVENT_SELECT_7_0                           0xFF
    uint64_t unit_mask                                               : 8;
#define L2I_PERF_EVT_SEL2_UNIT_MASK                                  0xFF00
    uint64_t reserved_16_19                                          : 4;
#define L2I_PERF_EVT_SEL2_RESERVED_16_19                             0xF0000
    uint64_t int_                                                    : 1;
#define L2I_PERF_EVT_SEL2_INT                                        0x100000
    uint64_t reserved_21                                             : 1;
#define L2I_PERF_EVT_SEL2_RESERVED_21                                0x200000
    uint64_t en                                                      : 1;
#define L2I_PERF_EVT_SEL2_EN                                         0x400000
    uint64_t reserved_23_31                                          : 9;
#define L2I_PERF_EVT_SEL2_RESERVED_23_31                             0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define L2I_PERF_EVT_SEL2_EVENT_SELECT_11_8                          0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define L2I_PERF_EVT_SEL2_RESERVED_36_63                             0xFFFFFFF000000000
  };

  uint64_t Flags;
} l2i_perf_evt_sel2;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define L2I_PERF_CTR2_COUNT                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} l2i_perf_ctr2;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define L2I_PERF_EVT_SEL3_EVENT_SELECT_7_0                           0xFF
    uint64_t unit_mask                                               : 8;
#define L2I_PERF_EVT_SEL3_UNIT_MASK                                  0xFF00
    uint64_t reserved_16_19                                          : 4;
#define L2I_PERF_EVT_SEL3_RESERVED_16_19                             0xF0000
    uint64_t int_                                                    : 1;
#define L2I_PERF_EVT_SEL3_INT                                        0x100000
    uint64_t reserved_21                                             : 1;
#define L2I_PERF_EVT_SEL3_RESERVED_21                                0x200000
    uint64_t en                                                      : 1;
#define L2I_PERF_EVT_SEL3_EN                                         0x400000
    uint64_t reserved_23_31                                          : 9;
#define L2I_PERF_EVT_SEL3_RESERVED_23_31                             0xFF800000
    uint64_t event_select_11_8                                       : 4;
#define L2I_PERF_EVT_SEL3_EVENT_SELECT_11_8                          0xF00000000
    uint64_t reserved_36_63                                          : 28;
#define L2I_PERF_EVT_SEL3_RESERVED_36_63                             0xFFFFFFF000000000
  };

  uint64_t Flags;
} l2i_perf_evt_sel3;

typedef union {
  struct {
    uint64_t count                                                   : 64;
#define L2I_PERF_CTR3_COUNT                                          0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} l2i_perf_ctr3;

/**
 * @}
 */

/**
 * @defgroup x87 \
 *           x87 floating-point control, status, tag, pointer, and opcode state, plus x87 enumerations and the
 *           FXSAVE/FXRSTOR save area
 * @{
 */
typedef union {
  struct {
    uint16_t im                                                      : 1;
#define FCW_IM                                                       0x01
    uint16_t dm                                                      : 1;
#define FCW_DM                                                       0x02
    uint16_t zm                                                      : 1;
#define FCW_ZM                                                       0x04
    uint16_t om                                                      : 1;
#define FCW_OM                                                       0x08
    uint16_t um                                                      : 1;
#define FCW_UM                                                       0x10
    uint16_t pm                                                      : 1;
#define FCW_PM                                                       0x20
    uint16_t reserved_1                                              : 2;
    uint16_t pc                                                      : 2;
#define FCW_PC                                                       0x300
    uint16_t rc                                                      : 2;
#define FCW_RC                                                       0xC00
    uint16_t y                                                       : 1;
#define FCW_Y                                                        0x1000
    uint16_t reserved_2                                              : 3;
  };

  uint16_t Flags;
} fcw;

typedef union {
  struct {
    uint16_t ie                                                      : 1;
#define FSW_IE                                                       0x01
    uint16_t de                                                      : 1;
#define FSW_DE                                                       0x02
    uint16_t ze                                                      : 1;
#define FSW_ZE                                                       0x04
    uint16_t oe                                                      : 1;
#define FSW_OE                                                       0x08
    uint16_t ue                                                      : 1;
#define FSW_UE                                                       0x10
    uint16_t pe                                                      : 1;
#define FSW_PE                                                       0x20
    uint16_t sf                                                      : 1;
#define FSW_SF                                                       0x40
    uint16_t es                                                      : 1;
#define FSW_ES                                                       0x80
    uint16_t c0                                                      : 1;
#define FSW_C0                                                       0x100
    uint16_t c1                                                      : 1;
#define FSW_C1                                                       0x200
    uint16_t c2                                                      : 1;
#define FSW_C2                                                       0x400
    uint16_t top                                                     : 3;
#define FSW_TOP                                                      0x3800
    uint16_t c3                                                      : 1;
#define FSW_C3                                                       0x4000
    uint16_t b                                                       : 1;
#define FSW_B                                                        0x8000
  };

  uint16_t Flags;
} fsw;

typedef union {
  struct {
    uint16_t tag0                                                    : 2;
#define FTW_TAG0                                                     0x03
    uint16_t tag1                                                    : 2;
#define FTW_TAG1                                                     0x0C
    uint16_t tag2                                                    : 2;
#define FTW_TAG2                                                     0x30
    uint16_t tag3                                                    : 2;
#define FTW_TAG3                                                     0xC0
    uint16_t tag4                                                    : 2;
#define FTW_TAG4                                                     0x300
    uint16_t tag5                                                    : 2;
#define FTW_TAG5                                                     0xC00
    uint16_t tag6                                                    : 2;
#define FTW_TAG6                                                     0x3000
    uint16_t tag7                                                    : 2;
#define FTW_TAG7                                                     0xC000
  };

  uint16_t Flags;
} ftw;

typedef union {
  struct {
    uint16_t opcode                                                  : 11;
#define FOP_OPCODE                                                   0x7FF
    uint16_t reserved_1                                              : 5;
  };

  uint16_t Flags;
} fop;

typedef union {
  struct {
    uint64_t offset                                                  : 64;
#define FIP_OFFSET                                                   0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} fip;

typedef union {
  struct {
    uint64_t offset                                                  : 64;
#define FDP_OFFSET                                                   0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} fdp;

typedef union {
  struct {
    uint16_t selector                                                : 16;
#define FCS_SELECTOR                                                 0xFFFF
  };

  uint16_t Flags;
} fcs;

typedef union {
  struct {
    uint16_t selector                                                : 16;
#define FDS_SELECTOR                                                 0xFFFF
  };

  uint16_t Flags;
} fds;

typedef union {
  struct {
    uint32_t offset                                                  : 32;
#define EIP_OFFSET                                                   0xFFFFFFFF
  };

  uint32_t Flags;
} eip;

typedef union {
  struct {
    uint32_t offset                                                  : 32;
#define DP_OFFSET                                                    0xFFFFFFFF
  };

  uint32_t Flags;
} dp;

#define VALID                                                        0x00000000
#define ZERO                                                         0x00000001
#define SPECIAL                                                      0x00000002
#define EMPTY                                                        0x00000003

#define NEAREST                                                      0x00000000
#define DOWN                                                         0x00000001
#define UP                                                           0x00000002
#define TRUNCATE                                                     0x00000003

#define X87_PRECISION_SINGLE                                         0x00000000
#define X87_PRECISION_RESERVED                                       0x00000001
#define X87_PRECISION_DOUBLE                                         0x00000002
#define X87_PRECISION_EXTENDED                                       0x00000003

#pragma pack(push, 1)
typedef struct {
  uint16_t fcw;
  uint16_t fsw;
  uint8_t ftw;
  uint8_t reserved;
  uint16_t fop;
  uint64_t fip;
  uint64_t fdp;
  uint32_t mxcsr;
  uint32_t mxcsr_mask;
  uint8_t st0[10];
  uint8_t st0_reserved[6];
  uint8_t st1[10];
  uint8_t st1_reserved[6];
  uint8_t st2[10];
  uint8_t st2_reserved[6];
  uint8_t st3[10];
  uint8_t st3_reserved[6];
  uint8_t st4[10];
  uint8_t st4_reserved[6];
  uint8_t st5[10];
  uint8_t st5_reserved[6];
  uint8_t st6[10];
  uint8_t st6_reserved[6];
  uint8_t st7[10];
  uint8_t st7_reserved[6];
  uint8_t xmm0[16];
  uint8_t xmm1[16];
  uint8_t xmm2[16];
  uint8_t xmm3[16];
  uint8_t xmm4[16];
  uint8_t xmm5[16];
  uint8_t xmm6[16];
  uint8_t xmm7[16];
  uint8_t xmm8[16];
  uint8_t xmm9[16];
  uint8_t xmm10[16];
  uint8_t xmm11[16];
  uint8_t xmm12[16];
  uint8_t xmm13[16];
  uint8_t xmm14[16];
  uint8_t xmm15[16];
  uint8_t reserved_tail[96];
} fxsave_area;
#pragma pack(pop)

/**
 * @}
 */

/**
 * @defgroup sse \
 *           SSE media control and status register state (MXCSR, MXCSR_MASK) and rounding enumeration
 * @{
 */
typedef union {
  struct {
    uint32_t ie                                                      : 1;
#define MXCSR_IE                                                     0x01
    uint32_t de                                                      : 1;
#define MXCSR_DE                                                     0x02
    uint32_t ze                                                      : 1;
#define MXCSR_ZE                                                     0x04
    uint32_t oe                                                      : 1;
#define MXCSR_OE                                                     0x08
    uint32_t ue                                                      : 1;
#define MXCSR_UE                                                     0x10
    uint32_t pe                                                      : 1;
#define MXCSR_PE                                                     0x20
    uint32_t daz                                                     : 1;
#define MXCSR_DAZ                                                    0x40
    uint32_t im                                                      : 1;
#define MXCSR_IM                                                     0x80
    uint32_t dm                                                      : 1;
#define MXCSR_DM                                                     0x100
    uint32_t zm                                                      : 1;
#define MXCSR_ZM                                                     0x200
    uint32_t om                                                      : 1;
#define MXCSR_OM                                                     0x400
    uint32_t um                                                      : 1;
#define MXCSR_UM                                                     0x800
    uint32_t pm                                                      : 1;
#define MXCSR_PM                                                     0x1000
    uint32_t rc                                                      : 2;
#define MXCSR_RC                                                     0x6000
    uint32_t fz                                                      : 1;
#define MXCSR_FZ                                                     0x8000
    uint32_t reserved_1                                              : 1;
    uint32_t mm                                                      : 1;
#define MXCSR_MM                                                     0x20000
    uint32_t reserved_2                                              : 14;
  };

  uint32_t Flags;
} mxcsr;

typedef union {
  struct {
    uint32_t ie                                                      : 1;
#define MXCSR_MASK_IE                                                0x01
    uint32_t de                                                      : 1;
#define MXCSR_MASK_DE                                                0x02
    uint32_t ze                                                      : 1;
#define MXCSR_MASK_ZE                                                0x04
    uint32_t oe                                                      : 1;
#define MXCSR_MASK_OE                                                0x08
    uint32_t ue                                                      : 1;
#define MXCSR_MASK_UE                                                0x10
    uint32_t pe                                                      : 1;
#define MXCSR_MASK_PE                                                0x20
    uint32_t daz                                                     : 1;
#define MXCSR_MASK_DAZ                                               0x40
    uint32_t im                                                      : 1;
#define MXCSR_MASK_IM                                                0x80
    uint32_t dm                                                      : 1;
#define MXCSR_MASK_DM                                                0x100
    uint32_t zm                                                      : 1;
#define MXCSR_MASK_ZM                                                0x200
    uint32_t om                                                      : 1;
#define MXCSR_MASK_OM                                                0x400
    uint32_t um                                                      : 1;
#define MXCSR_MASK_UM                                                0x800
    uint32_t pm                                                      : 1;
#define MXCSR_MASK_PM                                                0x1000
    uint32_t rc                                                      : 2;
#define MXCSR_MASK_RC                                                0x6000
    uint32_t fz                                                      : 1;
#define MXCSR_MASK_FZ                                                0x8000
    uint32_t reserved_1                                              : 1;
    uint32_t mm                                                      : 1;
#define MXCSR_MASK_MM                                                0x20000
    uint32_t reserved_2                                              : 14;
  };

  uint32_t Flags;
} mxcsr_mask;

#define MXCSR_ROUND_NEAREST                                          0x00000000
#define MXCSR_ROUND_DOWN                                             0x00000001
#define MXCSR_ROUND_UP                                               0x00000002
#define MXCSR_ROUND_TRUNCATE                                         0x00000003

/**
 * @}
 */

/**
 * @defgroup xsave \
 *           Processor extended state (XSAVE/XRSTOR): XCR0 and XSS control registers, XSTATE_BV/XCOMP_BV header bitmaps,
 *           AMD64 state component numbers, the 64-byte XSAVE header, the 512-byte legacy FPU/SSE area, and the base
 *           576-byte XSAVE area
 * @{
 */
typedef union {
  struct {
    uint64_t x87                                                     : 1;
#define XCR0_X87                                                     0x01
    uint64_t sse                                                     : 1;
#define XCR0_SSE                                                     0x02
    uint64_t ymm                                                     : 1;
#define XCR0_YMM                                                     0x04
    uint64_t reserved_1                                              : 2;
    uint64_t k                                                       : 1;
#define XCR0_K                                                       0x20
    uint64_t zmm_hi256                                               : 1;
#define XCR0_ZMM_HI256                                               0x40
    uint64_t hi16_zmm                                                : 1;
#define XCR0_HI16_ZMM                                                0x80
    uint64_t reserved_2                                              : 1;
    uint64_t mpk                                                     : 1;
#define XCR0_MPK                                                     0x200
    uint64_t reserved_3                                              : 52;
    uint64_t lwp                                                     : 1;
#define XCR0_LWP                                                     0x4000000000000000
    uint64_t x                                                       : 1;
#define XCR0_X                                                       0x8000000000000000
  };

  uint64_t Flags;
} xcr0;

typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t cet_u                                                   : 1;
#define XSS_REGISTER_CET_U                                           0x800
    uint64_t cet_s                                                   : 1;
#define XSS_REGISTER_CET_S                                           0x1000
    uint64_t reserved_2                                              : 51;
  };

  uint64_t Flags;
} xss_register;

typedef union {
  struct {
    uint64_t x87                                                     : 1;
#define XSTATE_BV_X87                                                0x01
    uint64_t sse                                                     : 1;
#define XSTATE_BV_SSE                                                0x02
    uint64_t ymm                                                     : 1;
#define XSTATE_BV_YMM                                                0x04
    uint64_t reserved_1                                              : 2;
    uint64_t k                                                       : 1;
#define XSTATE_BV_K                                                  0x20
    uint64_t zmm_hi256                                               : 1;
#define XSTATE_BV_ZMM_HI256                                          0x40
    uint64_t hi16_zmm                                                : 1;
#define XSTATE_BV_HI16_ZMM                                           0x80
    uint64_t reserved_2                                              : 1;
    uint64_t mpk                                                     : 1;
#define XSTATE_BV_MPK                                                0x200
    uint64_t reserved_3                                              : 1;
    uint64_t cet_u                                                   : 1;
#define XSTATE_BV_CET_U                                              0x800
    uint64_t cet_s                                                   : 1;
#define XSTATE_BV_CET_S                                              0x1000
    uint64_t reserved_4                                              : 49;
    uint64_t lwp                                                     : 1;
#define XSTATE_BV_LWP                                                0x4000000000000000
    uint64_t reserved_5                                              : 1;
  };

  uint64_t Flags;
} xstate_bv;

typedef union {
  struct {
    uint64_t x87                                                     : 1;
#define XCOMP_BV_X87                                                 0x01
    uint64_t sse                                                     : 1;
#define XCOMP_BV_SSE                                                 0x02
    uint64_t ymm                                                     : 1;
#define XCOMP_BV_YMM                                                 0x04
    uint64_t reserved_1                                              : 2;
    uint64_t k                                                       : 1;
#define XCOMP_BV_K                                                   0x20
    uint64_t zmm_hi256                                               : 1;
#define XCOMP_BV_ZMM_HI256                                           0x40
    uint64_t hi16_zmm                                                : 1;
#define XCOMP_BV_HI16_ZMM                                            0x80
    uint64_t reserved_2                                              : 1;
    uint64_t mpk                                                     : 1;
#define XCOMP_BV_MPK                                                 0x200
    uint64_t reserved_3                                              : 1;
    uint64_t cet_u                                                   : 1;
#define XCOMP_BV_CET_U                                               0x800
    uint64_t cet_s                                                   : 1;
#define XCOMP_BV_CET_S                                               0x1000
    uint64_t reserved_4                                              : 49;
    uint64_t lwp                                                     : 1;
#define XCOMP_BV_LWP                                                 0x4000000000000000
    uint64_t compacted_format                                        : 1;
#define XCOMP_BV_COMPACTED_FORMAT                                    0x8000000000000000
  };

  uint64_t Flags;
} xcomp_bv;

#define XSAVE_STATE_COMPONENT_X87                                    0x00000000
#define XSAVE_STATE_COMPONENT_SSE                                    0x00000001
#define XSAVE_STATE_COMPONENT_YMM                                    0x00000002
#define XSAVE_STATE_COMPONENT_K                                      0x00000005
#define XSAVE_STATE_COMPONENT_ZMM_HI256                              0x00000006
#define XSAVE_STATE_COMPONENT_HI16_ZMM                               0x00000007
#define XSAVE_STATE_COMPONENT_MPK                                    0x00000009
#define XSAVE_STATE_COMPONENT_CET_U                                  0x0000000B
#define XSAVE_STATE_COMPONENT_CET_S                                  0x0000000C
#define XSAVE_STATE_COMPONENT_LWP                                    0x0000003E

#pragma pack(push, 1)
typedef struct {
  uint64_t xstate_bv;
  uint64_t xcomp_bv;
  uint8_t reserved[48];
} xsave_header;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t fcw;
  uint16_t fsw;
  uint8_t ftw;
  uint8_t reserved_05;
  uint16_t fop;
  uint32_t fip;
  uint16_t fcs;
  uint16_t reserved_0e;
  uint32_t fdp;
  uint16_t fds;
  uint16_t reserved_16;
  uint32_t mxcsr;
  uint32_t mxcsr_mask;
  uint8_t st0[10];
  uint8_t reserved_st0[6];
  uint8_t st1[10];
  uint8_t reserved_st1[6];
  uint8_t st2[10];
  uint8_t reserved_st2[6];
  uint8_t st3[10];
  uint8_t reserved_st3[6];
  uint8_t st4[10];
  uint8_t reserved_st4[6];
  uint8_t st5[10];
  uint8_t reserved_st5[6];
  uint8_t st6[10];
  uint8_t reserved_st6[6];
  uint8_t st7[10];
  uint8_t reserved_st7[6];
  uint8_t xmm0[16];
  uint8_t xmm1[16];
  uint8_t xmm2[16];
  uint8_t xmm3[16];
  uint8_t xmm4[16];
  uint8_t xmm5[16];
  uint8_t xmm6[16];
  uint8_t xmm7[16];
  uint8_t xmm8[16];
  uint8_t xmm9[16];
  uint8_t xmm10[16];
  uint8_t xmm11[16];
  uint8_t xmm12[16];
  uint8_t xmm13[16];
  uint8_t xmm14[16];
  uint8_t xmm15[16];
  uint8_t reserved_tail[96];
} xsave_legacy_area;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t legacy_area[512];
  uint8_t header[64];
} xsave_area;
#pragma pack(pop)

#define XCR0_INITIAL_VALUE                                           0x00000001
#define MXCSR_MASK_DEFAULT                                           0x0000FFBF
/**
 * @}
 */

/**
 * @defgroup cet \
 *           Control-flow Enforcement Technology (CET) shadow stack registers, pointers, and tokens from AMD64 APM Volume
 *           2, Chapter 18. U_CET and S_CET in this manual define only SH_STK_EN (bit 0) and WR_SHSTK_EN (bit 1); bits 63:2
 *           are reserved MBZ
 * @{
 */
typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
#define U_CET_SH_STK_EN                                              0x01
    uint64_t wr_shstk_en                                             : 1;
#define U_CET_WR_SHSTK_EN                                            0x02
    uint64_t reserved                                                : 62;
#define U_CET_RESERVED                                               0xFFFFFFFFFFFFFFFC
  };

  uint64_t Flags;
} u_cet;

typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
#define S_CET_SH_STK_EN                                              0x01
    uint64_t wr_shstk_en                                             : 1;
#define S_CET_WR_SHSTK_EN                                            0x02
    uint64_t reserved                                                : 62;
#define S_CET_RESERVED                                               0xFFFFFFFFFFFFFFFC
  };

  uint64_t Flags;
} s_cet;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
#define SSP_LINEAR_ADDRESS                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
#define PL0_SSP_LINEAR_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} pl0_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
#define PL1_SSP_LINEAR_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} pl1_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
#define PL2_SSP_LINEAR_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} pl2_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
#define PL3_SSP_LINEAR_ADDRESS                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} pl3_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
#define ISST_ADDR_LINEAR_ADDRESS                                     0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} isst_addr;

typedef union {
  struct {
    uint64_t busy                                                    : 1;
#define SHADOW_STACK_SUPERVISOR_TOKEN_BUSY                           0x01
    uint64_t rsvd                                                    : 2;
#define SHADOW_STACK_SUPERVISOR_TOKEN_RSVD                           0x06
    uint64_t linear_address                                          : 61;
#define SHADOW_STACK_SUPERVISOR_TOKEN_LINEAR_ADDRESS                 0xFFFFFFFFFFFFFFF8
  };

  uint64_t Flags;
} shadow_stack_supervisor_token;

typedef union {
  struct {
    uint64_t mode                                                    : 1;
#define SHADOW_STACK_RESTORE_TOKEN_MODE                              0x01
    uint64_t busy                                                    : 1;
#define SHADOW_STACK_RESTORE_TOKEN_BUSY                              0x02
    uint64_t ssp_restore_value                                       : 62;
#define SHADOW_STACK_RESTORE_TOKEN_SSP_RESTORE_VALUE                 0xFFFFFFFFFFFFFFFC
  };

  uint64_t Flags;
} shadow_stack_restore_token;

typedef union {
  struct {
    uint64_t mode                                                    : 1;
#define SHADOW_STACK_PREVIOUS_SSP_MODE                               0x01
    uint64_t busy                                                    : 1;
#define SHADOW_STACK_PREVIOUS_SSP_BUSY                               0x02
    uint64_t previous_ssp                                            : 62;
#define SHADOW_STACK_PREVIOUS_SSP_PREVIOUS_SSP                       0xFFFFFFFFFFFFFFFC
  };

  uint64_t Flags;
} shadow_stack_previous_ssp;

/**
 * @}
 */

/**
 * @defgroup pqos \
 *           Platform Quality of Service (PQOS) Extension: PQOS Monitoring (PQM) and PQOS Enforcement (PQE) register
 *           layouts and encodings for L3 cache occupancy, bandwidth monitoring (BMEC/ABMC), L3 cache allocation (CAT/CDP),
 *           and L3 external/slow/global bandwidth enforcement. MSR addresses themselves are documented by the MSRS group
 * @{
 */
typedef union {
  struct {
    uint64_t rmid                                                    : 12;
#define PQR_ASSOC_RMID                                               0xFFF
    uint64_t reserved_1                                              : 20;
    uint64_t cos                                                     : 4;
#define PQR_ASSOC_COS                                                0xF00000000
    uint64_t reserved_2                                              : 28;
  };

  uint64_t Flags;
} pqr_assoc;

typedef union {
  struct {
    uint64_t rmid                                                    : 12;
#define PQR_PLZA_ASSOC_RMID                                          0xFFF
    uint64_t reserved_1                                              : 19;
    uint64_t rmid_en                                                 : 1;
#define PQR_PLZA_ASSOC_RMID_EN                                       0x80000000
    uint64_t cos                                                     : 4;
#define PQR_PLZA_ASSOC_COS                                           0xF00000000
    uint64_t reserved_2                                              : 11;
    uint64_t cos_en                                                  : 1;
#define PQR_PLZA_ASSOC_COS_EN                                        0x800000000000
    uint64_t reserved_3                                              : 15;
    uint64_t plza_en                                                 : 1;
#define PQR_PLZA_ASSOC_PLZA_EN                                       0x8000000000000000
  };

  uint64_t Flags;
} pqr_plza_assoc;

typedef union {
  struct {
    uint64_t evt_id                                                  : 8;
#define QM_EVTSEL_EVT_ID                                             0xFF
    uint64_t reserved_1                                              : 23;
    uint64_t ext_evt_id                                              : 1;
#define QM_EVTSEL_EXT_EVT_ID                                         0x80000000
    uint64_t rmid                                                    : 12;
#define QM_EVTSEL_RMID                                               0xFFF00000000
    uint64_t reserved_2                                              : 20;
  };

  uint64_t Flags;
} qm_evtsel;

typedef union {
  struct {
    uint64_t cnt                                                     : 62;
#define QM_CTR_CNT                                                   0x3FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define QM_CTR_U                                                     0x4000000000000000
    uint64_t e                                                       : 1;
#define QM_CTR_E                                                     0x8000000000000000
  };

  uint64_t Flags;
} qm_ctr;

typedef union {
  struct {
    uint64_t lclfill                                                 : 1;
#define QOS_EVT_CFG_N_LCLFILL                                        0x01
    uint64_t rmtfill                                                 : 1;
#define QOS_EVT_CFG_N_RMTFILL                                        0x02
    uint64_t lclntwr                                                 : 1;
#define QOS_EVT_CFG_N_LCLNTWR                                        0x04
    uint64_t rmtntwr                                                 : 1;
#define QOS_EVT_CFG_N_RMTNTWR                                        0x08
    uint64_t lclslowfill                                             : 1;
#define QOS_EVT_CFG_N_LCLSLOWFILL                                    0x10
    uint64_t rmtslowfill                                             : 1;
#define QOS_EVT_CFG_N_RMTSLOWFILL                                    0x20
    uint64_t victimbw                                                : 1;
#define QOS_EVT_CFG_N_VICTIMBW                                       0x40
    uint64_t reserved_1                                              : 57;
  };

  uint64_t Flags;
} qos_evt_cfg_n;

typedef union {
  struct {
    uint64_t bwtype                                                  : 32;
#define L3_QOS_ABMC_CFG_BWTYPE                                       0xFFFFFFFF
    uint64_t bwsrc                                                   : 15;
#define L3_QOS_ABMC_CFG_BWSRC                                        0x7FFF00000000
    uint64_t iscos                                                   : 1;
#define L3_QOS_ABMC_CFG_ISCOS                                        0x800000000000
    uint64_t ctrid                                                   : 12;
#define L3_QOS_ABMC_CFG_CTRID                                        0xFFF000000000000
    uint64_t reserved_1                                              : 2;
    uint64_t ctren                                                   : 1;
#define L3_QOS_ABMC_CFG_CTREN                                        0x4000000000000000
    uint64_t cfgen                                                   : 1;
#define L3_QOS_ABMC_CFG_CFGEN                                        0x8000000000000000
  };

  uint64_t Flags;
} l3_qos_abmc_cfg;

typedef union {
  struct {
    uint64_t bwtype                                                  : 32;
#define L3_QOS_ABMC_DSC_BWTYPE                                       0xFFFFFFFF
    uint64_t bwsrc                                                   : 15;
#define L3_QOS_ABMC_DSC_BWSRC                                        0x7FFF00000000
    uint64_t iscos                                                   : 1;
#define L3_QOS_ABMC_DSC_ISCOS                                        0x800000000000
    uint64_t ctrid                                                   : 12;
#define L3_QOS_ABMC_DSC_CTRID                                        0xFFF000000000000
    uint64_t reserved_1                                              : 2;
    uint64_t ctren                                                   : 1;
#define L3_QOS_ABMC_DSC_CTREN                                        0x4000000000000000
    uint64_t cfgerr                                                  : 1;
#define L3_QOS_ABMC_DSC_CFGERR                                       0x8000000000000000
  };

  uint64_t Flags;
} l3_qos_abmc_dsc;

typedef union {
  struct {
    uint64_t abmc_en                                                 : 1;
#define L3_QOS_EXT_CFG_ABMC_EN                                       0x01
    uint64_t sdciae_en                                               : 1;
#define L3_QOS_EXT_CFG_SDCIAE_EN                                     0x02
    uint64_t reserved_1                                              : 62;
  };

  uint64_t Flags;
} l3_qos_ext_cfg;

typedef union {
  struct {
    uint64_t mask                                                    : 32;
#define L3_MASK_N_MASK                                               0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  uint64_t Flags;
} l3_mask_n;

typedef union {
  struct {
    uint64_t cdp_en                                                  : 1;
#define L3_QOS_CFG1_CDP_EN                                           0x01
    uint64_t reserved_1                                              : 63;
  };

  uint64_t Flags;
} l3_qos_cfg1;

typedef union {
  struct {
    uint64_t bw                                                      : 63;
#define L3QOS_BW_CONTROL_N_BW                                        0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define L3QOS_BW_CONTROL_N_U                                         0x8000000000000000
  };

  uint64_t Flags;
} l3qos_bw_control_n;

typedef union {
  struct {
    uint64_t smbw                                                    : 63;
#define L3QOS_SMBW_CONTROL_N_SMBW                                    0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define L3QOS_SMBW_CONTROL_N_U                                       0x8000000000000000
  };

  uint64_t Flags;
} l3qos_smbw_control_n;

typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
#define L3QOS_GL_BW_CONTROL_N_CEILING                                0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define L3QOS_GL_BW_CONTROL_N_U                                      0x8000000000000000
  };

  uint64_t Flags;
} l3qos_gl_bw_control_n;

typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
#define L3QOS_GL_SLOWBW_CONTROL_N_CEILING                            0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define L3QOS_GL_SLOWBW_CONTROL_N_U                                  0x8000000000000000
  };

  uint64_t Flags;
} l3qos_gl_slowbw_control_n;

#define L3OCCMON                                                     0x00000001
#define L3BWMONEVT0                                                  0x00000002
#define L3BWMONEVT1                                                  0x00000003

#define L3CACHEABMC                                                  0x00000001

#define L3_CACHE                                                     0x00000001

/**
 * @}
 */

/**
 * @defgroup lwp \
 *           AMD Lightweight Profiling (LWP) control structures, event records, flags, and enumerations defined in AMD64
 *           APM Volume 2, Section 13.4
 * @{
 */
typedef union {
  struct {
    uint64_t reserved_1                                              : 1;
    uint64_t val                                                     : 1;
#define LWP_CFG_LAYOUT_VAL                                           0x02
    uint64_t ire                                                     : 1;
#define LWP_CFG_LAYOUT_IRE                                           0x04
    uint64_t bre                                                     : 1;
#define LWP_CFG_LAYOUT_BRE                                           0x08
    uint64_t dme                                                     : 1;
#define LWP_CFG_LAYOUT_DME                                           0x10
    uint64_t cnh                                                     : 1;
#define LWP_CFG_LAYOUT_CNH                                           0x20
    uint64_t rnh                                                     : 1;
#define LWP_CFG_LAYOUT_RNH                                           0x40
    uint64_t reserved_2                                              : 22;
    uint64_t cont                                                    : 1;
#define LWP_CFG_LAYOUT_CONT                                          0x20000000
    uint64_t ptsc                                                    : 1;
#define LWP_CFG_LAYOUT_PTSC                                          0x40000000
    uint64_t int_                                                    : 1;
#define LWP_CFG_LAYOUT_INT                                           0x80000000
    uint64_t coreid                                                  : 8;
#define LWP_CFG_LAYOUT_COREID                                        0xFF00000000
    uint64_t vector                                                  : 8;
#define LWP_CFG_LAYOUT_VECTOR                                        0xFF0000000000
    uint64_t reserved_3                                              : 16;
  };

  uint64_t Flags;
} lwp_cfg_layout;

typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define LWP_CBADDR_LAYOUT_ADDR                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} lwp_cbaddr_layout;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t val                                                     : 1;
#define LWPCB_FLAGS_VAL                                              0x02
    uint32_t ire                                                     : 1;
#define LWPCB_FLAGS_IRE                                              0x04
    uint32_t bre                                                     : 1;
#define LWPCB_FLAGS_BRE                                              0x08
    uint32_t dme                                                     : 1;
#define LWPCB_FLAGS_DME                                              0x10
    uint32_t cnh                                                     : 1;
#define LWPCB_FLAGS_CNH                                              0x20
    uint32_t rnh                                                     : 1;
#define LWPCB_FLAGS_RNH                                              0x40
    uint32_t reserved_2                                              : 22;
    uint32_t cont                                                    : 1;
#define LWPCB_FLAGS_CONT                                             0x20000000
    uint32_t ptsc                                                    : 1;
#define LWPCB_FLAGS_PTSC                                             0x40000000
    uint32_t int_                                                    : 1;
#define LWPCB_FLAGS_INT                                              0x80000000
  };

  uint32_t Flags;
} lwpcb_flags;

typedef union {
  struct {
    uint32_t min_latency                                             : 8;
#define LWPCB_FILTERS_MIN_LATENCY                                    0xFF
    uint32_t clf                                                     : 1;
#define LWPCB_FILTERS_CLF                                            0x100
    uint32_t nbc                                                     : 1;
#define LWPCB_FILTERS_NBC                                            0x200
    uint32_t rdc                                                     : 1;
#define LWPCB_FILTERS_RDC                                            0x400
    uint32_t ram                                                     : 1;
#define LWPCB_FILTERS_RAM                                            0x800
    uint32_t oth                                                     : 1;
#define LWPCB_FILTERS_OTH                                            0x1000
    uint32_t reserved_1                                              : 12;
    uint32_t nmb                                                     : 1;
#define LWPCB_FILTERS_NMB                                            0x2000000
    uint32_t npb                                                     : 1;
#define LWPCB_FILTERS_NPB                                            0x4000000
    uint32_t nab                                                     : 1;
#define LWPCB_FILTERS_NAB                                            0x8000000
    uint32_t ncb                                                     : 1;
#define LWPCB_FILTERS_NCB                                            0x10000000
    uint32_t nrb                                                     : 1;
#define LWPCB_FILTERS_NRB                                            0x20000000
    uint32_t ipi                                                     : 1;
#define LWPCB_FILTERS_IPI                                            0x40000000
    uint32_t ipf                                                     : 1;
#define LWPCB_FILTERS_IPF                                            0x80000000
  };

  uint32_t Flags;
} lwpcb_filters;

typedef union {
  struct {
    uint64_t event_interval                                          : 26;
#define LWPCB_EVENT_SPEC_EVENT_INTERVAL                              0x3FFFFFF
    uint64_t reserved_1                                              : 6;
    uint64_t event_counter                                           : 26;
#define LWPCB_EVENT_SPEC_EVENT_COUNTER                               0x3FFFFFF00000000
    uint64_t reserved_2                                              : 6;
  };

  uint64_t Flags;
} lwpcb_event_spec;

typedef union {
  struct {
    uint16_t reserved_1                                              : 12;
    uint16_t fus                                                     : 1;
#define LWP_BRANCH_FLAGS_FUS                                         0x1000
    uint16_t prv                                                     : 1;
#define LWP_BRANCH_FLAGS_PRV                                         0x2000
    uint16_t prd                                                     : 1;
#define LWP_BRANCH_FLAGS_PRD                                         0x4000
    uint16_t tkn                                                     : 1;
#define LWP_BRANCH_FLAGS_TKN                                         0x8000
  };

  uint16_t Flags;
} lwp_branch_flags;

typedef union {
  struct {
    uint16_t reserved_1                                              : 12;
    uint16_t dav                                                     : 1;
#define LWP_DCACHE_FLAGS_DAV                                         0x1000
    uint16_t src                                                     : 3;
#define LWP_DCACHE_FLAGS_SRC                                         0xE000
  };

  uint16_t Flags;
} lwp_dcache_flags;

typedef union {
  struct {
    uint16_t reserved_1                                              : 1;
    uint16_t counter1                                                : 1;
#define LWP_XSAVE_CNTR_FLAGS_COUNTER1                                0x02
    uint16_t countern                                                : 5;
#define LWP_XSAVE_CNTR_FLAGS_COUNTERN                                0x7C
    uint16_t reserved_2                                              : 9;
  };

  uint16_t Flags;
} lwp_xsave_cntr_flags;

typedef union {
  struct {
    uint32_t buffer_size                                             : 28;
#define LWPCB_BUFFER_SIZE_RANDOM_BUFFER_SIZE                         0xFFFFFFF
    uint32_t random                                                  : 4;
#define LWPCB_BUFFER_SIZE_RANDOM_RANDOM                              0xF0000000
  };

  uint32_t Flags;
} lwpcb_buffer_size_random;

#pragma pack(push, 1)
typedef struct {
  uint32_t flags;
  uint32_t buffer_size_random;
  uint64_t buffer_base;
  uint32_t buffer_head_offset;
  uint32_t reserved_20;
  uint64_t missed_events;
  uint32_t threshold;
  uint32_t filters;
  uint64_t base_ip;
  uint64_t limit_ip;
  uint64_t reserved_56;
  uint32_t buffer_tail_offset;
  uint32_t reserved_68;
  uint64_t reserved_sw_72;
  uint64_t reserved_sw_80;
  uint8_t reserved_gap[40];
  uint64_t event_spec1;
  uint64_t event_spec2;
  uint64_t event_spec3;
  uint64_t event_spec4;
  uint64_t event_spec5;
  uint64_t event_spec6;
} lwpcb;
#pragma pack(pop)

typedef union {
  struct {
    uint32_t buffer_size                                             : 28;
#define LWP_XSAVE_BUFFER_SIZE_RESERVED_BUFFER_SIZE                   0xFFFFFFF
    uint32_t reserved_27_31                                          : 4;
#define LWP_XSAVE_BUFFER_SIZE_RESERVED_RESERVED_27_31                0xF0000000
  };

  uint32_t Flags;
} lwp_xsave_buffer_size_reserved;

#pragma pack(push, 1)
typedef struct {
  uint64_t lwpcb_address;
  uint16_t cntr_flags;
  uint16_t reserved_10;
  uint32_t buffer_head_offset;
  uint64_t buffer_base;
  uint32_t buffer_size_reserved;
  uint32_t filters;
  uint8_t saved_event_record[32];
  uint32_t event_counter1;
  uint32_t event_counter2;
  uint32_t event_counter3;
  uint32_t event_counter4;
  uint32_t event_counter5;
  uint32_t event_counter6;
  uint8_t reserved_counters[40];
} lwp_xsave_area;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint16_t flags;
  uint32_t data;
  uint64_t instruction_address;
  uint64_t event_data;
  uint64_t time_stamp;
} lwp_generic_event_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint16_t flags;
  uint32_t data1;
  uint64_t instruction_address;
  uint64_t data2;
  uint64_t time_stamp;
} lwp_programmed_value_sample_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint8_t reserved_2_7[6];
  uint64_t instruction_address;
  uint64_t reserved_16_23;
  uint64_t time_stamp;
} lwp_instructions_retired_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint16_t flags;
  uint32_t reserved_4_7;
  uint64_t instruction_address;
  uint64_t target_address;
  uint64_t time_stamp;
} lwp_branch_retired_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint16_t flags;
  uint32_t latency;
  uint64_t instruction_address;
  uint64_t data_address;
  uint64_t time_stamp;
} lwp_dcache_miss_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint8_t reserved_2_7[6];
  uint64_t instruction_address;
  uint64_t reserved_16_23;
  uint64_t time_stamp;
} lwp_cpu_clocks_not_halted_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint8_t reserved_2_7[6];
  uint64_t instruction_address;
  uint64_t reserved_16_23;
  uint64_t time_stamp;
} lwp_cpu_reference_clocks_not_halted_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t event_id;
  uint8_t core_id;
  uint16_t flags;
  uint32_t data1;
  uint64_t instruction_address;
  uint64_t data2;
  uint64_t time_stamp;
} lwp_programmed_event_record;
#pragma pack(pop)

#define RESERVED_0                                                   0x00000000
#define PROGRAMMED_VALUE_SAMPLE                                      0x00000001
#define INSTRUCTIONS_RETIRED                                         0x00000002
#define BRANCHES_RETIRED                                             0x00000003
#define DCACHE_MISSES                                                0x00000004
#define CPU_CLOCKS_NOT_HALTED                                        0x00000005
#define CPU_REFERENCE_CLOCKS_NOT_HALTED                              0x00000006
#define PROGRAMMED_EVENT                                             0x000000FF

#define NO_VALID_STATUS                                              0x00000000
#define LOCAL_L3_CACHE                                               0x00000001
#define REMOTE_CPU_OR_L3_CACHE                                       0x00000002
#define DRAM                                                         0x00000003
#define RESERVED_REMOTE_CACHE                                        0x00000004
#define RESERVED_5                                                   0x00000005
#define RESERVED_6                                                   0x00000006
#define OTHER                                                        0x00000007

/**
 * @}
 */

/**
 * @defgroup ibs \
 *           AMD Instruction-Based Sampling (IBS) fetch, execution, memory-profiler and buffering register layouts, buffer
 *           records, and enumerations defined in AMD64 APM Volume 2, Section 13.3
 * @{
 */
typedef union {
  struct {
    uint64_t ibs_fetch_max_cnt                                       : 16;
#define IBS_FETCH_CTL_IBS_FETCH_MAX_CNT                              0xFFFF
    uint64_t ibs_fetch_cnt                                           : 16;
#define IBS_FETCH_CTL_IBS_FETCH_CNT                                  0xFFFF0000
    uint64_t ibs_fetch_lat                                           : 16;
#define IBS_FETCH_CTL_IBS_FETCH_LAT                                  0xFFFF00000000
    uint64_t ibs_fetch_en                                            : 1;
#define IBS_FETCH_CTL_IBS_FETCH_EN                                   0x1000000000000
    uint64_t ibs_fetch_val                                           : 1;
#define IBS_FETCH_CTL_IBS_FETCH_VAL                                  0x2000000000000
    uint64_t ibs_fetch_comp                                          : 1;
#define IBS_FETCH_CTL_IBS_FETCH_COMP                                 0x4000000000000
    uint64_t ibs_ic_miss                                             : 1;
#define IBS_FETCH_CTL_IBS_IC_MISS                                    0x8000000000000
    uint64_t ibs_phy_addr_valid                                      : 1;
#define IBS_FETCH_CTL_IBS_PHY_ADDR_VALID                             0x10000000000000
    uint64_t ibs_l1tlb_pg_sz                                         : 2;
#define IBS_FETCH_CTL_IBS_L1TLB_PG_SZ                                0x60000000000000
    uint64_t ibs_l1tlb_miss                                          : 1;
#define IBS_FETCH_CTL_IBS_L1TLB_MISS                                 0x80000000000000
    uint64_t ibs_fetch_l2tlb_miss                                    : 1;
#define IBS_FETCH_CTL_IBS_FETCH_L2TLB_MISS                           0x100000000000000
    uint64_t ibs_rand_en                                             : 1;
#define IBS_FETCH_CTL_IBS_RAND_EN                                    0x200000000000000
    uint64_t ibs_fetch_l2miss                                        : 1;
#define IBS_FETCH_CTL_IBS_FETCH_L2MISS                               0x400000000000000
    uint64_t ibs_l3miss_only                                         : 1;
#define IBS_FETCH_CTL_IBS_L3MISS_ONLY                                0x800000000000000
    uint64_t ibs_fetch_oc_miss                                       : 1;
#define IBS_FETCH_CTL_IBS_FETCH_OC_MISS                              0x1000000000000000
    uint64_t ibs_fetch_l3miss                                        : 1;
#define IBS_FETCH_CTL_IBS_FETCH_L3MISS                               0x2000000000000000
    uint64_t reserved_1                                              : 2;
  };

  uint64_t Flags;
} ibs_fetch_ctl;

typedef union {
  struct {
    uint64_t ibs_fetch_lin_ad                                        : 64;
#define IBS_FETCH_LIN_AD_IBS_FETCH_LIN_AD                            0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_fetch_lin_ad;

typedef union {
  struct {
    uint64_t ibs_fetch_phys_ad                                       : 52;
#define IBS_FETCH_PHYS_AD_IBS_FETCH_PHYS_AD                          0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} ibs_fetch_phys_ad;

typedef union {
  struct {
    uint64_t ibs_fetch_itlb_refill_lat                               : 16;
#define IBS_FETCH_EXTD_CTL_IBS_FETCH_ITLB_REFILL_LAT                 0xFFFF
    uint64_t reserved_1                                              : 48;
  };

  uint64_t Flags;
} ibs_fetch_extd_ctl;

typedef union {
  struct {
    uint64_t ibs_fetch_dis                                           : 1;
#define IBS_FETCH_CTL2_IBS_FETCH_DIS                                 0x01
    uint64_t ibs_fetch_lat_filter                                    : 4;
#define IBS_FETCH_CTL2_IBS_FETCH_LAT_FILTER                          0x1E
    uint64_t ibs_fetch_excl_addr63eq1                                : 1;
#define IBS_FETCH_CTL2_IBS_FETCH_EXCL_ADDR63EQ1                      0x20
    uint64_t ibs_fetch_excl_addr63eq0                                : 1;
#define IBS_FETCH_CTL2_IBS_FETCH_EXCL_ADDR63EQ0                      0x40
    uint64_t reserved_1                                              : 57;
  };

  uint64_t Flags;
} ibs_fetch_ctl2;

typedef union {
  struct {
    uint64_t ibs_ext_lvt_offset                                      : 4;
#define IBS_CTL_IBS_EXT_LVT_OFFSET                                   0x0F
    uint64_t reserved_1                                              : 4;
    uint64_t ibs_ext_lvt_offset_val                                  : 1;
#define IBS_CTL_IBS_EXT_LVT_OFFSET_VAL                               0x100
    uint64_t reserved_2                                              : 7;
    uint64_t ibs_mem_ext_lvt_offset                                  : 4;
#define IBS_CTL_IBS_MEM_EXT_LVT_OFFSET                               0xF0000
    uint64_t reserved_3                                              : 4;
    uint64_t ibs_mem_ext_lvt_offset_val                              : 1;
#define IBS_CTL_IBS_MEM_EXT_LVT_OFFSET_VAL                           0x1000000
    uint64_t reserved_4                                              : 39;
  };

  uint64_t Flags;
} ibs_ctl;

typedef union {
  struct {
    uint64_t ibs_op_max_cnt_19_4                                     : 16;
#define IBS_OP_CTL_IBS_OP_MAX_CNT_19_4                               0xFFFF
    uint64_t ibs_op_l3miss_only                                      : 1;
#define IBS_OP_CTL_IBS_OP_L3MISS_ONLY                                0x10000
    uint64_t ibs_op_en                                               : 1;
#define IBS_OP_CTL_IBS_OP_EN                                         0x20000
    uint64_t ibs_op_val                                              : 1;
#define IBS_OP_CTL_IBS_OP_VAL                                        0x40000
    uint64_t ibs_op_cnt_ctl                                          : 1;
#define IBS_OP_CTL_IBS_OP_CNT_CTL                                    0x80000
    uint64_t ibs_op_max_cnt_26_20                                    : 7;
#define IBS_OP_CTL_IBS_OP_MAX_CNT_26_20                              0x7F00000
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_op_cur_cnt                                          : 27;
#define IBS_OP_CTL_IBS_OP_CUR_CNT                                    0x7FFFFFF00000000
    uint64_t ibs_op_lat_thrsh                                        : 4;
#define IBS_OP_CTL_IBS_OP_LAT_THRSH                                  0x7800000000000000
    uint64_t ibs_op_lat_flt_en                                       : 1;
#define IBS_OP_CTL_IBS_OP_LAT_FLT_EN                                 0x8000000000000000
  };

  uint64_t Flags;
} ibs_op_ctl;

typedef union {
  struct {
    uint64_t ibs_op_rip                                              : 64;
#define IBS_OP_RIP_IBS_OP_RIP                                        0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_op_rip;

typedef union {
  struct {
    uint64_t reserved_1                                              : 34;
    uint64_t ibs_op_return                                           : 1;
#define IBS_OP_DATA1_IBS_OP_RETURN                                   0x400000000
    uint64_t ibs_op_brn_taken                                        : 1;
#define IBS_OP_DATA1_IBS_OP_BRN_TAKEN                                0x800000000
    uint64_t ibs_op_brn_misp                                         : 1;
#define IBS_OP_DATA1_IBS_OP_BRN_MISP                                 0x1000000000
    uint64_t ibs_op_brn_ret                                          : 1;
#define IBS_OP_DATA1_IBS_OP_BRN_RET                                  0x2000000000
    uint64_t ibs_rip_invalid                                         : 1;
#define IBS_OP_DATA1_IBS_RIP_INVALID                                 0x4000000000
    uint64_t reserved_2                                              : 25;
  };

  uint64_t Flags;
} ibs_op_data1;

typedef union {
  struct {
    uint64_t data                                                    : 64;
#define IBS_OP_DATA2_DATA                                            0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_op_data2;

typedef union {
  struct {
    uint64_t ibs_ld_op                                               : 1;
#define IBS_OP_DATA3_IBS_LD_OP                                       0x01
    uint64_t ibs_st_op                                               : 1;
#define IBS_OP_DATA3_IBS_ST_OP                                       0x02
    uint64_t ibs_dc_l1tlb_miss                                       : 1;
#define IBS_OP_DATA3_IBS_DC_L1TLB_MISS                               0x04
    uint64_t ibs_dc_l2tlb_miss                                       : 1;
#define IBS_OP_DATA3_IBS_DC_L2TLB_MISS                               0x08
    uint64_t ibs_dc_page_size                                        : 2;
#define IBS_OP_DATA3_IBS_DC_PAGE_SIZE                                0x30
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_dc_miss                                             : 1;
#define IBS_OP_DATA3_IBS_DC_MISS                                     0x80
    uint64_t ibs_dc_mis_acc                                          : 1;
#define IBS_OP_DATA3_IBS_DC_MIS_ACC                                  0x100
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_dc_wc_mem_acc                                       : 1;
#define IBS_OP_DATA3_IBS_DC_WC_MEM_ACC                               0x2000
    uint64_t ibs_dc_uc_mem_acc                                       : 1;
#define IBS_OP_DATA3_IBS_DC_UC_MEM_ACC                               0x4000
    uint64_t ibs_dc_locked_op                                        : 1;
#define IBS_OP_DATA3_IBS_DC_LOCKED_OP                                0x8000
    uint64_t ibs_dc_miss_no_mab_alloc                                : 1;
#define IBS_OP_DATA3_IBS_DC_MISS_NO_MAB_ALLOC                        0x10000
    uint64_t ibs_dc_lin_addr_valid                                   : 1;
#define IBS_OP_DATA3_IBS_DC_LIN_ADDR_VALID                           0x20000
    uint64_t ibs_dc_phy_addr_valid                                   : 1;
#define IBS_OP_DATA3_IBS_DC_PHY_ADDR_VALID                           0x40000
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_dc_l2miss                                           : 1;
#define IBS_OP_DATA3_IBS_DC_L2MISS                                   0x100000
    uint64_t ibs_dc_sw_pf                                            : 1;
#define IBS_OP_DATA3_IBS_DC_SW_PF                                    0x200000
    uint64_t ibs_dc_mem_width                                        : 4;
#define IBS_OP_DATA3_IBS_DC_MEM_WIDTH                                0x3C00000
    uint64_t ibs_dc_miss_open_mem_reqs                               : 6;
#define IBS_OP_DATA3_IBS_DC_MISS_OPEN_MEM_REQS                       0xFC000000
    uint64_t ibs_dc_miss_lat                                         : 16;
#define IBS_OP_DATA3_IBS_DC_MISS_LAT                                 0xFFFF00000000
    uint64_t ibs_dc_tlb_refill_lat                                   : 16;
#define IBS_OP_DATA3_IBS_DC_TLB_REFILL_LAT                           0xFFFF000000000000
  };

  uint64_t Flags;
} ibs_op_data3;

typedef union {
  struct {
    uint64_t ibs_dc_lin_ad                                           : 64;
#define IBS_DC_LIN_AD_IBS_DC_LIN_AD                                  0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_dc_lin_ad;

typedef union {
  struct {
    uint64_t ibs_dc_phys_ad                                          : 52;
#define IBS_DC_PHYS_AD_IBS_DC_PHYS_AD                                0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} ibs_dc_phys_ad;

typedef union {
  struct {
    uint64_t ibs_br_target                                           : 64;
#define IBS_BR_TARGET_IBS_BR_TARGET                                  0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_br_target;

typedef union {
  struct {
    uint64_t ibs_op_dis                                              : 1;
#define IBS_OP_CTL2_IBS_OP_DIS                                       0x01
    uint64_t ibs_op_excl_rip63eq0                                    : 1;
#define IBS_OP_CTL2_IBS_OP_EXCL_RIP63EQ0                             0x02
    uint64_t ibs_op_excl_rip63eq1                                    : 1;
#define IBS_OP_CTL2_IBS_OP_EXCL_RIP63EQ1                             0x04
    uint64_t ibs_op_strm_st_filter                                   : 1;
#define IBS_OP_CTL2_IBS_OP_STRM_ST_FILTER                            0x08
    uint64_t reserved_1                                              : 60;
  };

  uint64_t Flags;
} ibs_op_ctl2;

typedef union {
  struct {
    uint64_t ibs_buffer_en                                           : 1;
#define IBS_BUFFER_BASE_IBS_BUFFER_EN                                0x01
    uint64_t tsc_record_en                                           : 1;
#define IBS_BUFFER_BASE_TSC_RECORD_EN                                0x02
    uint64_t reserved_1                                              : 10;
    uint64_t ibs_buffer_lin_addr                                     : 52;
#define IBS_BUFFER_BASE_IBS_BUFFER_LIN_ADDR                          0xFFFFFFFFFFFFF000
  };

  uint64_t Flags;
} ibs_buffer_base;

typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t ibs_buffer_size                                         : 17;
#define IBS_BUFFER_SIZE_IBS_BUFFER_SIZE                              0xFFFF8
    uint64_t reserved_2                                              : 44;
  };

  uint64_t Flags;
} ibs_buffer_size;

typedef union {
  struct {
    uint64_t ibs_buffer_full                                         : 1;
#define IBS_BUFFER_TAIL_IBS_BUFFER_FULL                              0x01
    uint64_t ibs_buffer_fail                                         : 1;
#define IBS_BUFFER_TAIL_IBS_BUFFER_FAIL                              0x02
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_buffer_tail                                         : 17;
#define IBS_BUFFER_TAIL_IBS_BUFFER_TAIL                              0xFFFF8
    uint64_t reserved_2                                              : 44;
  };

  uint64_t Flags;
} ibs_buffer_tail;

typedef union {
  struct {
    uint64_t ibs_mem_max_cnt_19_4                                    : 16;
#define IBS_MEM_CTL_IBS_MEM_MAX_CNT_19_4                             0xFFFF
    uint64_t ibs_mem_l3miss_only                                     : 1;
#define IBS_MEM_CTL_IBS_MEM_L3MISS_ONLY                              0x10000
    uint64_t ibs_mem_en                                              : 1;
#define IBS_MEM_CTL_IBS_MEM_EN                                       0x20000
    uint64_t ibs_mem_val                                             : 1;
#define IBS_MEM_CTL_IBS_MEM_VAL                                      0x40000
    uint64_t ibs_mem_cnt_ctl                                         : 1;
#define IBS_MEM_CTL_IBS_MEM_CNT_CTL                                  0x80000
    uint64_t ibs_mem_max_cnt_26_20                                   : 7;
#define IBS_MEM_CTL_IBS_MEM_MAX_CNT_26_20                            0x7F00000
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_cur_cnt                                         : 27;
#define IBS_MEM_CTL_IBS_MEM_CUR_CNT                                  0x7FFFFFF00000000
    uint64_t ibs_mem_lat_thrsh                                       : 4;
#define IBS_MEM_CTL_IBS_MEM_LAT_THRSH                                0x7800000000000000
    uint64_t ibs_mem_lat_flt_en                                      : 1;
#define IBS_MEM_CTL_IBS_MEM_LAT_FLT_EN                               0x8000000000000000
  };

  uint64_t Flags;
} ibs_mem_ctl;

typedef union {
  struct {
    uint64_t ibs_mem_dis                                             : 1;
#define IBS_MEM_CTL2_IBS_MEM_DIS                                     0x01
    uint64_t ibs_mem_excl_rip63eq0                                   : 1;
#define IBS_MEM_CTL2_IBS_MEM_EXCL_RIP63EQ0                           0x02
    uint64_t ibs_mem_excl_rip63eq1                                   : 1;
#define IBS_MEM_CTL2_IBS_MEM_EXCL_RIP63EQ1                           0x04
    uint64_t ibs_mem_strm_st_filter                                  : 1;
#define IBS_MEM_CTL2_IBS_MEM_STRM_ST_FILTER                          0x08
    uint64_t reserved_1                                              : 60;
  };

  uint64_t Flags;
} ibs_mem_ctl2;

typedef union {
  struct {
    uint64_t data                                                    : 64;
#define IBS_MEM_DATA2_DATA                                           0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_mem_data2;

typedef union {
  struct {
    uint64_t ibs_mem_ld_op                                           : 1;
#define IBS_MEM_DATA3_IBS_MEM_LD_OP                                  0x01
    uint64_t ibs_mem_st_op                                           : 1;
#define IBS_MEM_DATA3_IBS_MEM_ST_OP                                  0x02
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_dc_miss                                         : 1;
#define IBS_MEM_DATA3_IBS_MEM_DC_MISS                                0x80
    uint64_t ibs_mem_mis_acc                                         : 1;
#define IBS_MEM_DATA3_IBS_MEM_MIS_ACC                                0x100
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_mem_wc_mem_acc                                      : 1;
#define IBS_MEM_DATA3_IBS_MEM_WC_MEM_ACC                             0x2000
    uint64_t ibs_mem_uc_mem_acc                                      : 1;
#define IBS_MEM_DATA3_IBS_MEM_UC_MEM_ACC                             0x4000
    uint64_t ibs_mem_locked_op                                       : 1;
#define IBS_MEM_DATA3_IBS_MEM_LOCKED_OP                              0x8000
    uint64_t ibs_mem_miss_no_mab_alloc                               : 1;
#define IBS_MEM_DATA3_IBS_MEM_MISS_NO_MAB_ALLOC                      0x10000
    uint64_t ibs_mem_dc_lin_addr_valid                               : 1;
#define IBS_MEM_DATA3_IBS_MEM_DC_LIN_ADDR_VALID                      0x20000
    uint64_t ibs_mem_dc_phy_addr_valid                               : 1;
#define IBS_MEM_DATA3_IBS_MEM_DC_PHY_ADDR_VALID                      0x40000
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_mem_l2miss                                          : 1;
#define IBS_MEM_DATA3_IBS_MEM_L2MISS                                 0x100000
    uint64_t ibs_mem_sw_pf                                           : 1;
#define IBS_MEM_DATA3_IBS_MEM_SW_PF                                  0x200000
    uint64_t ibs_mem_width                                           : 4;
#define IBS_MEM_DATA3_IBS_MEM_WIDTH                                  0x3C00000
    uint64_t ibs_mem_dc_miss_open_reqs                               : 6;
#define IBS_MEM_DATA3_IBS_MEM_DC_MISS_OPEN_REQS                      0xFC000000
    uint64_t ibs_mem_dc_miss_lat                                     : 16;
#define IBS_MEM_DATA3_IBS_MEM_DC_MISS_LAT                            0xFFFF00000000
    uint64_t reserved_4                                              : 16;
  };

  uint64_t Flags;
} ibs_mem_data3;

typedef union {
  struct {
    uint64_t ibs_mem_rip                                             : 64;
#define IBS_MEM_RIP_IBS_MEM_RIP                                      0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_mem_rip;

typedef union {
  struct {
    uint64_t ibs_mem_lin_ad                                          : 64;
#define IBS_MEM_LIN_AD_IBS_MEM_LIN_AD                                0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} ibs_mem_lin_ad;

typedef union {
  struct {
    uint64_t ibs_mem_phys_ad                                         : 52;
#define IBS_MEM_PHYS_AD_IBS_MEM_PHYS_AD                              0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} ibs_mem_phys_ad;

typedef union {
  struct {
    uint64_t type                                                    : 8;
#define IBS_BUFFER_RECORD_HEADER_TYPE                                0xFF
    uint64_t size                                                    : 8;
#define IBS_BUFFER_RECORD_HEADER_SIZE                                0xFF00
    uint64_t reserved_1                                              : 48;
  };

  uint64_t Flags;
} ibs_buffer_record_header;

#pragma pack(push, 1)
typedef struct {
  uint64_t header;
  uint64_t ibs_fetch_ctl;
  uint64_t ibs_fetch_lin_ad;
  uint64_t ibs_fetch_phys_ad;
  uint64_t ibs_fetch_extd_ctl;
} ibs_fetch_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint64_t header;
  uint64_t ibs_op_rip;
  uint64_t ibs_op_data1;
  uint64_t ibs_op_data2;
  uint64_t ibs_op_data3;
  uint64_t ibs_dc_lin_ad;
  uint64_t ibs_dc_phys_ad;
  uint64_t ibs_br_target;
} ibs_op_record;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint64_t header;
  uint64_t tsc;
} ibs_tsc_record;
#pragma pack(pop)

#define IBS_L1_TLB_PAGE_SIZE_SIZE_4K                                 0x00000000
#define IBS_L1_TLB_PAGE_SIZE_SIZE_2M                                 0x00000001
#define IBS_L1_TLB_PAGE_SIZE_SIZE_1G                                 0x00000002
#define IBS_L1_TLB_PAGE_SIZE_SIZE_4K_COALESCED                       0x00000003

#define IBS_DC_PAGE_SIZE_SIZE_4K                                     0x00000000
#define IBS_DC_PAGE_SIZE_SIZE_2M                                     0x00000001
#define IBS_DC_PAGE_SIZE_SIZE_1G                                     0x00000002
#define IBS_DC_PAGE_SIZE_RESERVED_3                                  0x00000003

#define IBS_DC_MEM_WIDTH_NO_INFO                                     0x00000000
#define IBS_DC_MEM_WIDTH_BYTE                                        0x00000001
#define IBS_DC_MEM_WIDTH_WORD                                        0x00000002
#define IBS_DC_MEM_WIDTH_DWORD                                       0x00000003
#define IBS_DC_MEM_WIDTH_QWORD                                       0x00000004
#define IBS_DC_MEM_WIDTH_OCTWORD                                     0x00000005
#define IBS_DC_MEM_WIDTH_SIZE_32                                     0x00000006
#define IBS_DC_MEM_WIDTH_SIZE_64                                     0x00000007

#define IBS_MEM_WIDTH_NO_INFO                                        0x00000000
#define IBS_MEM_WIDTH_BYTE                                           0x00000001
#define IBS_MEM_WIDTH_WORD                                           0x00000002
#define IBS_MEM_WIDTH_DWORD                                          0x00000003
#define IBS_MEM_WIDTH_QWORD                                          0x00000004
#define IBS_MEM_WIDTH_OCTWORD                                        0x00000005
#define IBS_MEM_WIDTH_SIZE_32                                        0x00000006
#define IBS_MEM_WIDTH_SIZE_64                                        0x00000007

#define FETCH                                                        0x00000001
#define EXECUTION                                                    0x00000002
#define TSC                                                          0x00000003

/**
 * @}
 */

/**
 * @defgroup svm \
 *           AMD Secure Virtual Machine (SVM) VMCB/VMSA fields and exit codes defined in AMD64 APM Volume 2, Chapter 15 and
 *           Appendix C
 * @{
 */
typedef union {
  struct {
    uint64_t smisrc                                                  : 1;
#define VMCB_EXITINFO1_SMI_SMISRC                                    0x01
    uint64_t mcredir                                                 : 1;
#define VMCB_EXITINFO1_SMI_MCREDIR                                   0x02
    uint64_t reserved_1                                              : 8;
    uint64_t seg                                                     : 3;
#define VMCB_EXITINFO1_SMI_SEG                                       0x1C00
    uint64_t reserved_2                                              : 19;
    uint64_t type                                                    : 1;
#define VMCB_EXITINFO1_SMI_TYPE                                      0x100000000
    uint64_t val                                                     : 1;
#define VMCB_EXITINFO1_SMI_VAL                                       0x200000000
    uint64_t str                                                     : 1;
#define VMCB_EXITINFO1_SMI_STR                                       0x400000000
    uint64_t rep                                                     : 1;
#define VMCB_EXITINFO1_SMI_REP                                       0x800000000
    uint64_t sz8                                                     : 1;
#define VMCB_EXITINFO1_SMI_SZ8                                       0x1000000000
    uint64_t sz16                                                    : 1;
#define VMCB_EXITINFO1_SMI_SZ16                                      0x2000000000
    uint64_t sz32                                                    : 1;
#define VMCB_EXITINFO1_SMI_SZ32                                      0x4000000000
    uint64_t a16                                                     : 1;
#define VMCB_EXITINFO1_SMI_A16                                       0x8000000000
    uint64_t a32                                                     : 1;
#define VMCB_EXITINFO1_SMI_A32                                       0x10000000000
    uint64_t a64                                                     : 1;
#define VMCB_EXITINFO1_SMI_A64                                       0x20000000000
    uint64_t reserved_3                                              : 1;
    uint64_t tf                                                      : 1;
#define VMCB_EXITINFO1_SMI_TF                                        0x80000000000
    uint64_t brp                                                     : 4;
#define VMCB_EXITINFO1_SMI_BRP                                       0xF00000000000
    uint64_t port                                                    : 16;
#define VMCB_EXITINFO1_SMI_PORT                                      0xFFFF000000000000
  };

  uint64_t Flags;
} vmcb_exitinfo1_smi;

typedef union {
  struct {
    uint64_t icrl_value_written                                      : 32;
#define VMCB_EXITINFO1_AVIC_INCOMPLETE_IPI_ICRL_VALUE_WRITTEN        0xFFFFFFFF
    uint64_t icrh_value_written                                      : 32;
#define VMCB_EXITINFO1_AVIC_INCOMPLETE_IPI_ICRH_VALUE_WRITTEN        0xFFFFFFFF00000000
  };

  uint64_t Flags;
} vmcb_exitinfo1_avic_incomplete_ipi;

typedef union {
  struct {
    uint64_t reserved_1                                              : 32;
    uint64_t r_w_if_set_write                                        : 1;
#define VMCB_EXITINFO1_AVIC_NO_ACCEL_R_W_IF_SET_WRITE                0x100000000
    uint64_t reserved_2                                              : 31;
  };

  uint64_t Flags;
} vmcb_exitinfo1_avic_no_accel;

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint16_t attributes;
  uint32_t limit;
  uint64_t base;
} vmcb_segment;
#pragma pack(pop)

typedef union {
  struct {
    uint32_t cr0_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR0_READ                              0x01
    uint32_t cr1_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR1_READ                              0x02
    uint32_t cr2_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR2_READ                              0x04
    uint32_t cr3_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR3_READ                              0x08
    uint32_t cr4_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR4_READ                              0x10
    uint32_t cr5_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR5_READ                              0x20
    uint32_t cr6_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR6_READ                              0x40
    uint32_t cr7_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR7_READ                              0x80
    uint32_t cr8_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR8_READ                              0x100
    uint32_t cr9_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR0_CR9_READ                              0x200
    uint32_t cr10_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR10_READ                             0x400
    uint32_t cr11_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR11_READ                             0x800
    uint32_t cr12_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR12_READ                             0x1000
    uint32_t cr13_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR13_READ                             0x2000
    uint32_t cr14_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR14_READ                             0x4000
    uint32_t cr15_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR15_READ                             0x8000
    uint32_t cr0_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR0_WRITE                             0x10000
    uint32_t cr1_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR1_WRITE                             0x20000
    uint32_t cr2_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR2_WRITE                             0x40000
    uint32_t cr3_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR3_WRITE                             0x80000
    uint32_t cr4_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR4_WRITE                             0x100000
    uint32_t cr5_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR5_WRITE                             0x200000
    uint32_t cr6_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR6_WRITE                             0x400000
    uint32_t cr7_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR7_WRITE                             0x800000
    uint32_t cr8_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR8_WRITE                             0x1000000
    uint32_t cr9_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR0_CR9_WRITE                             0x2000000
    uint32_t cr10_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR0_CR10_WRITE                            0x4000000
    uint32_t cr11_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR0_CR11_WRITE                            0x8000000
    uint32_t cr12_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR0_CR12_WRITE                            0x10000000
    uint32_t cr13_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR0_CR13_WRITE                            0x20000000
    uint32_t cr14_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR0_CR14_WRITE                            0x40000000
    uint32_t cr15_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR0_CR15_WRITE                            0x80000000
  };

  uint32_t Flags;
} vmcb_intercept_vector0;

typedef union {
  struct {
    uint32_t dr0_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR0_READ                              0x01
    uint32_t dr1_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR1_READ                              0x02
    uint32_t dr2_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR2_READ                              0x04
    uint32_t dr3_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR3_READ                              0x08
    uint32_t dr4_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR4_READ                              0x10
    uint32_t dr5_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR5_READ                              0x20
    uint32_t dr6_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR6_READ                              0x40
    uint32_t dr7_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR7_READ                              0x80
    uint32_t dr8_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR8_READ                              0x100
    uint32_t dr9_read                                                : 1;
#define VMCB_INTERCEPT_VECTOR1_DR9_READ                              0x200
    uint32_t dr10_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR10_READ                             0x400
    uint32_t dr11_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR11_READ                             0x800
    uint32_t dr12_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR12_READ                             0x1000
    uint32_t dr13_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR13_READ                             0x2000
    uint32_t dr14_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR14_READ                             0x4000
    uint32_t dr15_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR15_READ                             0x8000
    uint32_t dr0_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR0_WRITE                             0x10000
    uint32_t dr1_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR1_WRITE                             0x20000
    uint32_t dr2_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR2_WRITE                             0x40000
    uint32_t dr3_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR3_WRITE                             0x80000
    uint32_t dr4_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR4_WRITE                             0x100000
    uint32_t dr5_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR5_WRITE                             0x200000
    uint32_t dr6_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR6_WRITE                             0x400000
    uint32_t dr7_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR7_WRITE                             0x800000
    uint32_t dr8_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR8_WRITE                             0x1000000
    uint32_t dr9_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR1_DR9_WRITE                             0x2000000
    uint32_t dr10_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR1_DR10_WRITE                            0x4000000
    uint32_t dr11_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR1_DR11_WRITE                            0x8000000
    uint32_t dr12_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR1_DR12_WRITE                            0x10000000
    uint32_t dr13_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR1_DR13_WRITE                            0x20000000
    uint32_t dr14_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR1_DR14_WRITE                            0x40000000
    uint32_t dr15_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR1_DR15_WRITE                            0x80000000
  };

  uint32_t Flags;
} vmcb_intercept_vector1;

typedef union {
  struct {
    uint32_t vector_0                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_0                              0x01
    uint32_t vector_1                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_1                              0x02
    uint32_t vector_2                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_2                              0x04
    uint32_t vector_3                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_3                              0x08
    uint32_t vector_4                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_4                              0x10
    uint32_t vector_5                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_5                              0x20
    uint32_t vector_6                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_6                              0x40
    uint32_t vector_7                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_7                              0x80
    uint32_t vector_8                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_8                              0x100
    uint32_t vector_9                                                : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_9                              0x200
    uint32_t vector_10                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_10                             0x400
    uint32_t vector_11                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_11                             0x800
    uint32_t vector_12                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_12                             0x1000
    uint32_t vector_13                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_13                             0x2000
    uint32_t vector_14                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_14                             0x4000
    uint32_t vector_15                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_15                             0x8000
    uint32_t vector_16                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_16                             0x10000
    uint32_t vector_17                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_17                             0x20000
    uint32_t vector_18                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_18                             0x40000
    uint32_t vector_19                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_19                             0x80000
    uint32_t vector_20                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_20                             0x100000
    uint32_t vector_21                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_21                             0x200000
    uint32_t vector_22                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_22                             0x400000
    uint32_t vector_23                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_23                             0x800000
    uint32_t vector_24                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_24                             0x1000000
    uint32_t vector_25                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_25                             0x2000000
    uint32_t vector_26                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_26                             0x4000000
    uint32_t vector_27                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_27                             0x8000000
    uint32_t vector_28                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_28                             0x10000000
    uint32_t vector_29                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_29                             0x20000000
    uint32_t vector_30                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_30                             0x40000000
    uint32_t vector_31                                               : 1;
#define VMCB_INTERCEPT_VECTOR2_VECTOR_31                             0x80000000
  };

  uint32_t Flags;
} vmcb_intercept_vector2;

typedef union {
  struct {
    uint32_t intr                                                    : 1;
#define VMCB_INTERCEPT_VECTOR3_INTR                                  0x01
    uint32_t nmi                                                     : 1;
#define VMCB_INTERCEPT_VECTOR3_NMI                                   0x02
    uint32_t smi                                                     : 1;
#define VMCB_INTERCEPT_VECTOR3_SMI                                   0x04
    uint32_t init                                                    : 1;
#define VMCB_INTERCEPT_VECTOR3_INIT                                  0x08
    uint32_t vintr                                                   : 1;
#define VMCB_INTERCEPT_VECTOR3_VINTR                                 0x10
    uint32_t cr0_write                                               : 1;
#define VMCB_INTERCEPT_VECTOR3_CR0_WRITE                             0x20
    uint32_t idtr_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR3_IDTR_READ                             0x40
    uint32_t gdtr_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR3_GDTR_READ                             0x80
    uint32_t ldtr_read                                               : 1;
#define VMCB_INTERCEPT_VECTOR3_LDTR_READ                             0x100
    uint32_t tr_read                                                 : 1;
#define VMCB_INTERCEPT_VECTOR3_TR_READ                               0x200
    uint32_t idtr_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR3_IDTR_WRITE                            0x400
    uint32_t gdtr_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR3_GDTR_WRITE                            0x800
    uint32_t ldtr_write                                              : 1;
#define VMCB_INTERCEPT_VECTOR3_LDTR_WRITE                            0x1000
    uint32_t tr_write                                                : 1;
#define VMCB_INTERCEPT_VECTOR3_TR_WRITE                              0x2000
    uint32_t rdtsc                                                   : 1;
#define VMCB_INTERCEPT_VECTOR3_RDTSC                                 0x4000
    uint32_t rdpmc                                                   : 1;
#define VMCB_INTERCEPT_VECTOR3_RDPMC                                 0x8000
    uint32_t pushf                                                   : 1;
#define VMCB_INTERCEPT_VECTOR3_PUSHF                                 0x10000
    uint32_t popf                                                    : 1;
#define VMCB_INTERCEPT_VECTOR3_POPF                                  0x20000
    uint32_t cpuid                                                   : 1;
#define VMCB_INTERCEPT_VECTOR3_CPUID                                 0x40000
    uint32_t rsm                                                     : 1;
#define VMCB_INTERCEPT_VECTOR3_RSM                                   0x80000
    uint32_t iret                                                    : 1;
#define VMCB_INTERCEPT_VECTOR3_IRET                                  0x100000
    uint32_t intn                                                    : 1;
#define VMCB_INTERCEPT_VECTOR3_INTN                                  0x200000
    uint32_t invd                                                    : 1;
#define VMCB_INTERCEPT_VECTOR3_INVD                                  0x400000
    uint32_t pause                                                   : 1;
#define VMCB_INTERCEPT_VECTOR3_PAUSE                                 0x800000
    uint32_t hlt                                                     : 1;
#define VMCB_INTERCEPT_VECTOR3_HLT                                   0x1000000
    uint32_t invlpg                                                  : 1;
#define VMCB_INTERCEPT_VECTOR3_INVLPG                                0x2000000
    uint32_t invlpga                                                 : 1;
#define VMCB_INTERCEPT_VECTOR3_INVLPGA                               0x4000000
    uint32_t ioio_prot                                               : 1;
#define VMCB_INTERCEPT_VECTOR3_IOIO_PROT                             0x8000000
    uint32_t msr_prot                                                : 1;
#define VMCB_INTERCEPT_VECTOR3_MSR_PROT                              0x10000000
    uint32_t task_switch                                             : 1;
#define VMCB_INTERCEPT_VECTOR3_TASK_SWITCH                           0x20000000
    uint32_t ferr_freeze                                             : 1;
#define VMCB_INTERCEPT_VECTOR3_FERR_FREEZE                           0x40000000
    uint32_t shutdown                                                : 1;
#define VMCB_INTERCEPT_VECTOR3_SHUTDOWN                              0x80000000
  };

  uint32_t Flags;
} vmcb_intercept_vector3;

typedef union {
  struct {
    uint32_t vmrun                                                   : 1;
#define VMCB_INTERCEPT_VECTOR4_VMRUN                                 0x01
    uint32_t vmmcall                                                 : 1;
#define VMCB_INTERCEPT_VECTOR4_VMMCALL                               0x02
    uint32_t vmload                                                  : 1;
#define VMCB_INTERCEPT_VECTOR4_VMLOAD                                0x04
    uint32_t vmsave                                                  : 1;
#define VMCB_INTERCEPT_VECTOR4_VMSAVE                                0x08
    uint32_t stgi                                                    : 1;
#define VMCB_INTERCEPT_VECTOR4_STGI                                  0x10
    uint32_t clgi                                                    : 1;
#define VMCB_INTERCEPT_VECTOR4_CLGI                                  0x20
    uint32_t skinit                                                  : 1;
#define VMCB_INTERCEPT_VECTOR4_SKINIT                                0x40
    uint32_t rdtscp                                                  : 1;
#define VMCB_INTERCEPT_VECTOR4_RDTSCP                                0x80
    uint32_t icebp                                                   : 1;
#define VMCB_INTERCEPT_VECTOR4_ICEBP                                 0x100
    uint32_t wbinvd                                                  : 1;
#define VMCB_INTERCEPT_VECTOR4_WBINVD                                0x200
    uint32_t monitor                                                 : 1;
#define VMCB_INTERCEPT_VECTOR4_MONITOR                               0x400
    uint32_t mwait                                                   : 1;
#define VMCB_INTERCEPT_VECTOR4_MWAIT                                 0x800
    uint32_t mwait_armed                                             : 1;
#define VMCB_INTERCEPT_VECTOR4_MWAIT_ARMED                           0x1000
    uint32_t xsetbv                                                  : 1;
#define VMCB_INTERCEPT_VECTOR4_XSETBV                                0x2000
    uint32_t rdpru                                                   : 1;
#define VMCB_INTERCEPT_VECTOR4_RDPRU                                 0x4000
    uint32_t efer_write_trap                                         : 1;
#define VMCB_INTERCEPT_VECTOR4_EFER_WRITE_TRAP                       0x8000
    uint32_t cr0_write_trap                                          : 1;
#define VMCB_INTERCEPT_VECTOR4_CR0_WRITE_TRAP                        0x10000
    uint32_t reserved_1                                              : 2;
    uint32_t cr3_write_trap                                          : 1;
#define VMCB_INTERCEPT_VECTOR4_CR3_WRITE_TRAP                        0x80000
    uint32_t cr4_write_trap                                          : 1;
#define VMCB_INTERCEPT_VECTOR4_CR4_WRITE_TRAP                        0x100000
    uint32_t reserved_2                                              : 11;
  };

  uint32_t Flags;
} vmcb_intercept_vector4;

typedef union {
  struct {
    uint32_t invlpgb_all                                             : 1;
#define VMCB_INTERCEPT_VECTOR5_INVLPGB_ALL                           0x01
    uint32_t invlpgb_illegal                                         : 1;
#define VMCB_INTERCEPT_VECTOR5_INVLPGB_ILLEGAL                       0x02
    uint32_t invpcid                                                 : 1;
#define VMCB_INTERCEPT_VECTOR5_INVPCID                               0x04
    uint32_t mcommit                                                 : 1;
#define VMCB_INTERCEPT_VECTOR5_MCOMMIT                               0x08
    uint32_t tlbsync                                                 : 1;
#define VMCB_INTERCEPT_VECTOR5_TLBSYNC                               0x10
    uint32_t bus_lock                                                : 1;
#define VMCB_INTERCEPT_VECTOR5_BUS_LOCK                              0x20
    uint32_t hlt_virtual_interrupt                                   : 1;
#define VMCB_INTERCEPT_VECTOR5_HLT_VIRTUAL_INTERRUPT                 0x40
    uint32_t reserved_1                                              : 25;
  };

  uint32_t Flags;
} vmcb_intercept_vector5;

typedef union {
  struct {
    uint64_t asid                                                    : 32;
#define VMCB_ASID_TLB_CONTROL_ASID                                   0xFFFFFFFF
    uint64_t tlb_control                                             : 8;
#define VMCB_ASID_TLB_CONTROL_TLB_CONTROL                            0xFF00000000
    uint64_t allow_larger_rap                                        : 1;
#define VMCB_ASID_TLB_CONTROL_ALLOW_LARGER_RAP                       0x10000000000
    uint64_t clear_rap                                               : 1;
#define VMCB_ASID_TLB_CONTROL_CLEAR_RAP                              0x20000000000
    uint64_t reserved_1                                              : 22;
  };

  uint64_t Flags;
} vmcb_asid_tlb_control;

typedef union {
  struct {
    uint64_t v_tpr                                                   : 8;
#define VMCB_VIRQ_V_TPR                                              0xFF
    uint64_t v_irq                                                   : 1;
#define VMCB_VIRQ_V_IRQ                                              0x100
    uint64_t vgif                                                    : 1;
#define VMCB_VIRQ_VGIF                                               0x200
    uint64_t reserved_1                                              : 1;
    uint64_t v_nmi                                                   : 1;
#define VMCB_VIRQ_V_NMI                                              0x800
    uint64_t v_nmi_mask                                              : 1;
#define VMCB_VIRQ_V_NMI_MASK                                         0x1000
    uint64_t reserved_2                                              : 3;
    uint64_t v_intr_prio                                             : 4;
#define VMCB_VIRQ_V_INTR_PRIO                                        0xF0000
    uint64_t v_ign_tpr                                               : 1;
#define VMCB_VIRQ_V_IGN_TPR                                          0x100000
    uint64_t reserved_3                                              : 3;
    uint64_t v_intr_masking                                          : 1;
#define VMCB_VIRQ_V_INTR_MASKING                                     0x1000000
    uint64_t vgif_en                                                 : 1;
#define VMCB_VIRQ_VGIF_EN                                            0x2000000
    uint64_t v_nmi_enable                                            : 1;
#define VMCB_VIRQ_V_NMI_ENABLE                                       0x4000000
    uint64_t reserved_4                                              : 3;
    uint64_t x2avic_enable                                           : 1;
#define VMCB_VIRQ_X2AVIC_ENABLE                                      0x40000000
    uint64_t avic_enable                                             : 1;
#define VMCB_VIRQ_AVIC_ENABLE                                        0x80000000
    uint64_t v_intr_vector                                           : 8;
#define VMCB_VIRQ_V_INTR_VECTOR                                      0xFF00000000
    uint64_t reserved_5                                              : 24;
  };

  uint64_t Flags;
} vmcb_virq;

typedef union {
  struct {
    uint64_t interrupt_shadow                                        : 1;
#define VMCB_CONTROL_FLAGS_INTERRUPT_SHADOW                          0x01
    uint64_t guest_interrupt_mask                                    : 1;
#define VMCB_CONTROL_FLAGS_GUEST_INTERRUPT_MASK                      0x02
    uint64_t reserved_1                                              : 62;
  };

  uint64_t Flags;
} vmcb_control_flags;

typedef union {
  struct {
    uint64_t np_enable                                               : 1;
#define VMCB_NP_FLAGS_NP_ENABLE                                      0x01
    uint64_t sev_enable                                              : 1;
#define VMCB_NP_FLAGS_SEV_ENABLE                                     0x02
    uint64_t sev_es_enable                                           : 1;
#define VMCB_NP_FLAGS_SEV_ES_ENABLE                                  0x04
    uint64_t gmet                                                    : 1;
#define VMCB_NP_FLAGS_GMET                                           0x08
    uint64_t sss_check_en                                            : 1;
#define VMCB_NP_FLAGS_SSS_CHECK_EN                                   0x10
    uint64_t vte                                                     : 1;
#define VMCB_NP_FLAGS_VTE                                            0x20
    uint64_t rogpt_en                                                : 1;
#define VMCB_NP_FLAGS_ROGPT_EN                                       0x40
    uint64_t invlpgb_en                                              : 1;
#define VMCB_NP_FLAGS_INVLPGB_EN                                     0x80
    uint64_t gaat_en                                                 : 1;
#define VMCB_NP_FLAGS_GAAT_EN                                        0x100
    uint64_t paging_write_en                                         : 1;
#define VMCB_NP_FLAGS_PAGING_WRITE_EN                                0x200
    uint64_t verify_paging_write_en                                  : 1;
#define VMCB_NP_FLAGS_VERIFY_PAGING_WRITE_EN                         0x400
    uint64_t pml_en                                                  : 1;
#define VMCB_NP_FLAGS_PML_EN                                         0x800
    uint64_t reserved_1                                              : 52;
  };

  uint64_t Flags;
} vmcb_np_flags;

typedef union {
  struct {
    uint64_t apic_bar                                                : 52;
#define VMCB_AVIC_BAR_APIC_BAR                                       0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} vmcb_avic_bar;

typedef union {
  struct {
    uint64_t vector                                                  : 8;
#define VMCB_EVENTINJ_VECTOR                                         0xFF
    uint64_t type                                                    : 3;
#define VMCB_EVENTINJ_TYPE                                           0x700
    uint64_t ev                                                      : 1;
#define VMCB_EVENTINJ_EV                                             0x800
    uint64_t reserved_1                                              : 19;
    uint64_t v                                                       : 1;
#define VMCB_EVENTINJ_V                                              0x80000000
    uint64_t errorcode                                               : 32;
#define VMCB_EVENTINJ_ERRORCODE                                      0xFFFFFFFF00000000
  };

  uint64_t Flags;
} vmcb_eventinj;

typedef union {
  struct {
    uint64_t lbr_virt_en                                             : 1;
#define VMCB_MISC_FLAGS_LBR_VIRT_EN                                  0x01
    uint64_t vmsave_vmload_virt_en                                   : 1;
#define VMCB_MISC_FLAGS_VMSAVE_VMLOAD_VIRT_EN                        0x02
    uint64_t ibs_virt_en                                             : 1;
#define VMCB_MISC_FLAGS_IBS_VIRT_EN                                  0x04
    uint64_t pmc_virt_en                                             : 1;
#define VMCB_MISC_FLAGS_PMC_VIRT_EN                                  0x08
    uint64_t reserved_1                                              : 60;
  };

  uint64_t Flags;
} vmcb_misc_flags;

typedef union {
  struct {
    uint64_t apic_backing_page                                       : 52;
#define VMCB_AVIC_APIC_BACKING_PAGE_APIC_BACKING_PAGE                0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} vmcb_avic_apic_backing_page;

typedef union {
  struct {
    uint64_t reserved_1                                              : 12;
    uint64_t pointer                                                 : 40;
#define VMCB_AVIC_LOGICAL_TABLE_POINTER                              0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} vmcb_avic_logical_table;

typedef union {
  struct {
    uint64_t physical_max_index                                      : 12;
#define VMCB_AVIC_PHYSICAL_TABLE_PHYSICAL_MAX_INDEX                  0xFFF
    uint64_t pointer                                                 : 40;
#define VMCB_AVIC_PHYSICAL_TABLE_POINTER                             0xFFFFFFFFFF000
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} vmcb_avic_physical_table;

typedef union {
  struct {
    uint64_t reserved_1                                              : 12;
    uint64_t pointer                                                 : 40;
#define VMCB_VMSA_POINTER_POINTER                                    0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  uint64_t Flags;
} vmcb_vmsa_pointer;

typedef union {
  struct {
    uint64_t cpl                                                     : 8;
#define VMCB_VMGEXIT_CPL_CPL                                         0xFF
    uint64_t reserved_1                                              : 56;
  };

  uint64_t Flags;
} vmcb_vmgexit_cpl;

typedef union {
  struct {
    uint64_t count                                                   : 16;
#define VMCB_BUS_LOCK_THRESHOLD_COUNTER_COUNT                        0xFFFF
    uint64_t reserved_1                                              : 48;
  };

  uint64_t Flags;
} vmcb_bus_lock_threshold_counter;

typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t pwt                                                     : 1;
#define VMCB_GAAT_POINTER_PWT                                        0x08
    uint64_t pcd                                                     : 1;
#define VMCB_GAAT_POINTER_PCD                                        0x10
    uint64_t reserved_2                                              : 7;
    uint64_t pointer                                                 : 40;
#define VMCB_GAAT_POINTER_POINTER                                    0xFFFFFFFFFF000
    uint64_t reserved_3                                              : 12;
  };

  uint64_t Flags;
} vmcb_gaat_pointer;

typedef union {
  struct {
    uint64_t prefix_width                                            : 6;
#define VMCB_GAAT_PREFIX_PREFIX_WIDTH                                0x3F
    uint64_t reserved_1                                              : 58;
  };

  uint64_t Flags;
} vmcb_gaat_prefix;

typedef union {
  struct {
    uint32_t update_irr                                              : 1;
#define VMCB_UPDATE_IRR_UPDATE_IRR                                   0x01
    uint32_t reserved_1                                              : 31;
  };

  uint32_t Flags;
} vmcb_update_irr;

typedef union {
  struct {
    uint64_t features                                                : 62;
#define VMCB_ALLOWED_SEV_FEATURES_FEATURES                           0x3FFFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 1;
    uint64_t enable                                                  : 1;
#define VMCB_ALLOWED_SEV_FEATURES_ENABLE                             0x8000000000000000
  };

  uint64_t Flags;
} vmcb_allowed_sev_features;

typedef union {
  struct {
    uint64_t features                                                : 62;
#define VMCB_GUEST_SEV_FEATURES_FEATURES                             0x3FFFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 2;
  };

  uint64_t Flags;
} vmcb_guest_sev_features;

typedef union {
  struct {
    uint64_t intercepts                                              : 1;
#define VMCB_CLEAN_INTERCEPTS                                        0x01
    uint64_t iopm                                                    : 1;
#define VMCB_CLEAN_IOPM                                              0x02
    uint64_t asid                                                    : 1;
#define VMCB_CLEAN_ASID                                              0x04
    uint64_t tpr                                                     : 1;
#define VMCB_CLEAN_TPR                                               0x08
    uint64_t np                                                      : 1;
#define VMCB_CLEAN_NP                                                0x10
    uint64_t crx                                                     : 1;
#define VMCB_CLEAN_CRX                                               0x20
    uint64_t drx                                                     : 1;
#define VMCB_CLEAN_DRX                                               0x40
    uint64_t dt                                                      : 1;
#define VMCB_CLEAN_DT                                                0x80
    uint64_t seg                                                     : 1;
#define VMCB_CLEAN_SEG                                               0x100
    uint64_t cr2                                                     : 1;
#define VMCB_CLEAN_CR2                                               0x200
    uint64_t lbr                                                     : 1;
#define VMCB_CLEAN_LBR                                               0x400
    uint64_t avic                                                    : 1;
#define VMCB_CLEAN_AVIC                                              0x800
    uint64_t cet                                                     : 1;
#define VMCB_CLEAN_CET                                               0x1000
    uint64_t reserved_1                                              : 51;
  };

  uint64_t Flags;
} vmcb_clean;

typedef union {
  struct {
    uint64_t vector                                                  : 8;
#define VMCB_EXITINTINFO_VECTOR                                      0xFF
    uint64_t type                                                    : 3;
#define VMCB_EXITINTINFO_TYPE                                        0x700
    uint64_t ev                                                      : 1;
#define VMCB_EXITINTINFO_EV                                          0x800
    uint64_t reserved_1                                              : 19;
    uint64_t v                                                       : 1;
#define VMCB_EXITINTINFO_V                                           0x80000000
    uint64_t errorcode                                               : 32;
#define VMCB_EXITINTINFO_ERRORCODE                                   0xFFFFFFFF00000000
  };

  uint64_t Flags;
} vmcb_exitintinfo;

typedef union {
  struct {
    uint64_t exitcode                                                : 64;
#define VMCB_EXITCODE_EXITCODE                                       0xFFFFFFFFFFFFFFFF
  };

  uint64_t Flags;
} vmcb_exitcode;

typedef union {
  struct {
    uint64_t p                                                       : 1;
#define VMCB_EXITINFO1_NPF_P                                         0x01
    uint64_t rw                                                      : 1;
#define VMCB_EXITINFO1_NPF_RW                                        0x02
    uint64_t us                                                      : 1;
#define VMCB_EXITINFO1_NPF_US                                        0x04
    uint64_t rsv                                                     : 1;
#define VMCB_EXITINFO1_NPF_RSV                                       0x08
    uint64_t id                                                      : 1;
#define VMCB_EXITINFO1_NPF_ID                                        0x10
    uint64_t reserved_1                                              : 1;
    uint64_t ss                                                      : 1;
#define VMCB_EXITINFO1_NPF_SS                                        0x40
    uint64_t reserved_2                                              : 24;
    uint64_t rmp                                                     : 1;
#define VMCB_EXITINFO1_NPF_RMP                                       0x80000000
    uint64_t final_gpa                                               : 1;
#define VMCB_EXITINFO1_NPF_FINAL_GPA                                 0x100000000
    uint64_t guest_page_table                                        : 1;
#define VMCB_EXITINFO1_NPF_GUEST_PAGE_TABLE                          0x200000000
    uint64_t enc                                                     : 1;
#define VMCB_EXITINFO1_NPF_ENC                                       0x400000000
    uint64_t sizem                                                   : 1;
#define VMCB_EXITINFO1_NPF_SIZEM                                     0x800000000
    uint64_t vmpl                                                    : 1;
#define VMCB_EXITINFO1_NPF_VMPL                                      0x1000000000
    uint64_t sss                                                     : 1;
#define VMCB_EXITINFO1_NPF_SSS                                       0x2000000000
    uint64_t vpw                                                     : 1;
#define VMCB_EXITINFO1_NPF_VPW                                       0x4000000000
    uint64_t reserved_3                                              : 25;
  };

  uint64_t Flags;
} vmcb_exitinfo1_npf;

typedef union {
  struct {
    uint64_t index                                                   : 12;
#define VMCB_EXITINFO2_AVIC_INCOMPLETE_IPI_INDEX                     0xFFF
    uint64_t reserved_1                                              : 20;
    uint64_t id                                                      : 32;
#define VMCB_EXITINFO2_AVIC_INCOMPLETE_IPI_ID                        0xFFFFFFFF00000000
  };

  uint64_t Flags;
} vmcb_exitinfo2_avic_incomplete_ipi;

typedef union {
  struct {
    uint64_t vector                                                  : 8;
#define VMCB_EXITINFO2_AVIC_NOACCEL_VECTOR                           0xFF
    uint64_t reserved_1                                              : 56;
  };

  uint64_t Flags;
} vmcb_exitinfo2_avic_noaccel;

typedef union {
  struct {
    uint64_t physical_apic_id                                        : 8;
#define AVIC_DOORBELL_PHYSICAL_APIC_ID                               0xFF
    uint64_t reserved_1                                              : 56;
  };

  uint64_t Flags;
} avic_doorbell;

typedef union {
  struct {
    uint64_t host_physical_apic_id                                   : 12;
#define AVIC_PHYSICAL_TABLE_ENTRY_HOST_PHYSICAL_APIC_ID              0xFFF
    uint64_t backing_page_pointer                                    : 40;
#define AVIC_PHYSICAL_TABLE_ENTRY_BACKING_PAGE_POINTER               0xFFFFFFFFFF000
    uint64_t reserved_1                                              : 10;
    uint64_t ir                                                      : 1;
#define AVIC_PHYSICAL_TABLE_ENTRY_IR                                 0x4000000000000000
    uint64_t v                                                       : 1;
#define AVIC_PHYSICAL_TABLE_ENTRY_V                                  0x8000000000000000
  };

  uint64_t Flags;
} avic_physical_table_entry;

typedef union {
  struct {
    uint32_t guest_physical_apic_id                                  : 8;
#define AVIC_LOGICAL_TABLE_ENTRY_GUEST_PHYSICAL_APIC_ID              0xFF
    uint32_t reserved_1                                              : 23;
    uint32_t v                                                       : 1;
#define AVIC_LOGICAL_TABLE_ENTRY_V                                   0x80000000
  };

  uint32_t Flags;
} avic_logical_table_entry;

typedef union {
  struct {
    uint8_t vmpl                                                    : 8;
#define VMPL_VMPL                                                    0xFF
  };

  uint8_t Flags;
} vmpl;

typedef union {
  struct {
    uint8_t rd                                                      : 1;
#define VMPL_PERMISSION_RD                                           0x01
    uint8_t wr                                                      : 1;
#define VMPL_PERMISSION_WR                                           0x02
    uint8_t xu                                                      : 1;
#define VMPL_PERMISSION_XU                                           0x04
    uint8_t xs                                                      : 1;
#define VMPL_PERMISSION_XS                                           0x08
    uint8_t sss                                                     : 1;
#define VMPL_PERMISSION_SSS                                          0x10
    uint8_t reserved_1                                              : 3;
  };

  uint8_t Flags;
} vmpl_permission;

typedef union {
  struct {
    uint64_t covered_size                                            : 20;
#define RMP_SEGMENT_TABLE_ENTRY_COVERED_SIZE                         0xFFFFF
    uint64_t seg_rmp_base                                            : 32;
#define RMP_SEGMENT_TABLE_ENTRY_SEG_RMP_BASE                         0xFFFFFFFF00000
    uint64_t reserved_1                                              : 12;
  };

  uint64_t Flags;
} rmp_segment_table_entry;

#define INVALID_INTERRUPT_TYPE                                       0x00000000
#define IPI_TARGET_NOT_RUNNING                                       0x00000001
#define INVALID_IPI_TARGET                                           0x00000002
#define INVALID_BACKING_PAGE_POINTER                                 0x00000003
#define INVALID_IPI_VECTOR                                           0x00000004
#define UNACCELERATED_IPI                                            0x00000005

typedef union {
  struct {
    uint64_t snp_active                                              : 1;
#define SEV_FEATURES_SNP_ACTIVE                                      0x01
    uint64_t vtom                                                    : 1;
#define SEV_FEATURES_VTOM                                            0x02
    uint64_t reflect_vc                                              : 1;
#define SEV_FEATURES_REFLECT_VC                                      0x04
    uint64_t restricted_injection                                    : 1;
#define SEV_FEATURES_RESTRICTED_INJECTION                            0x08
    uint64_t alternate_injection                                     : 1;
#define SEV_FEATURES_ALTERNATE_INJECTION                             0x10
    uint64_t debug_virtualization                                    : 1;
#define SEV_FEATURES_DEBUG_VIRTUALIZATION                            0x20
    uint64_t prevent_host_ibs                                        : 1;
#define SEV_FEATURES_PREVENT_HOST_IBS                                0x40
    uint64_t btb_isolation                                           : 1;
#define SEV_FEATURES_BTB_ISOLATION                                   0x80
    uint64_t vmpl_sss                                                : 1;
#define SEV_FEATURES_VMPL_SSS                                        0x100
    uint64_t secure_tsc                                              : 1;
#define SEV_FEATURES_SECURE_TSC                                      0x200
    uint64_t vmgexit_parameter                                       : 1;
#define SEV_FEATURES_VMGEXIT_PARAMETER                               0x400
    uint64_t pmc_virtualization                                      : 1;
#define SEV_FEATURES_PMC_VIRTUALIZATION                              0x800
    uint64_t ibs_virtualization                                      : 1;
#define SEV_FEATURES_IBS_VIRTUALIZATION                              0x1000
    uint64_t guest_intercept_ctl                                     : 1;
#define SEV_FEATURES_GUEST_INTERCEPT_CTL                             0x2000
    uint64_t vmsa_reg_prot                                           : 1;
#define SEV_FEATURES_VMSA_REG_PROT                                   0x4000
    uint64_t smt_protection                                          : 1;
#define SEV_FEATURES_SMT_PROTECTION                                  0x8000
    uint64_t secure_avic                                             : 1;
#define SEV_FEATURES_SECURE_AVIC                                     0x10000
    uint64_t enhanced_smt_protection                                 : 1;
#define SEV_FEATURES_ENHANCED_SMT_PROTECTION                         0x20000
    uint64_t reserved_1                                              : 3;
    uint64_t ibpb_on_entry                                           : 1;
#define SEV_FEATURES_IBPB_ON_ENTRY                                   0x200000
    uint64_t reserved_2                                              : 42;
  };

  uint64_t Flags;
} sev_features;

typedef union {
  struct {
    uint64_t v_tpr                                                   : 8;
#define VMSA_VINTR_CTRL_V_TPR                                        0xFF
    uint64_t v_irq                                                   : 1;
#define VMSA_VINTR_CTRL_V_IRQ                                        0x100
    uint64_t vgif                                                    : 1;
#define VMSA_VINTR_CTRL_VGIF                                         0x200
    uint64_t int_shadow                                              : 1;
#define VMSA_VINTR_CTRL_INT_SHADOW                                   0x400
    uint64_t v_nmi                                                   : 1;
#define VMSA_VINTR_CTRL_V_NMI                                        0x800
    uint64_t v_nmi_mask                                              : 1;
#define VMSA_VINTR_CTRL_V_NMI_MASK                                   0x1000
    uint64_t reserved_1                                              : 3;
    uint64_t v_intr_prio                                             : 4;
#define VMSA_VINTR_CTRL_V_INTR_PRIO                                  0xF0000
    uint64_t v_ign_tpr                                               : 1;
#define VMSA_VINTR_CTRL_V_IGN_TPR                                    0x100000
    uint64_t reserved_2                                              : 5;
    uint64_t v_nmi_enable                                            : 1;
#define VMSA_VINTR_CTRL_V_NMI_ENABLE                                 0x4000000
    uint64_t reserved_3                                              : 5;
    uint64_t v_intr_vector                                           : 8;
#define VMSA_VINTR_CTRL_V_INTR_VECTOR                                0xFF00000000
    uint64_t reserved_4                                              : 23;
    uint64_t busy                                                    : 1;
#define VMSA_VINTR_CTRL_BUSY                                         0x8000000000000000
  };

  uint64_t Flags;
} vmsa_vintr_ctrl;

typedef union {
  struct {
    uint64_t rdmsr_fs_base                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_FS_BASE                        0x01
    uint64_t wrmsr_fs_base                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_FS_BASE                        0x02
    uint64_t rdmsr_gs_base                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_GS_BASE                        0x04
    uint64_t wrmsr_gs_base                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_GS_BASE                        0x08
    uint64_t rdmsr_kernel_gs_base                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_KERNEL_GS_BASE                 0x10
    uint64_t wrmsr_kernel_gs_base                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_KERNEL_GS_BASE                 0x20
    uint64_t rdmsr_efer                                              : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_EFER                           0x40
    uint64_t wrmsr_efer                                              : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_EFER                           0x80
    uint64_t rdmsr_star                                              : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_STAR                           0x100
    uint64_t wrmsr_star                                              : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_STAR                           0x200
    uint64_t rdmsr_lstar                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_LSTAR                          0x400
    uint64_t wrmsr_lstar                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_LSTAR                          0x800
    uint64_t rdmsr_cstar                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_CSTAR                          0x1000
    uint64_t wrmsr_cstar                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_CSTAR                          0x2000
    uint64_t rdmsr_sf_mask                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_SF_MASK                        0x4000
    uint64_t wrmsr_sf_mask                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_SF_MASK                        0x8000
    uint64_t rdmsr_sysenter_cs                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_SYSENTER_CS                    0x10000
    uint64_t wrmsr_sysenter_cs                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_SYSENTER_CS                    0x20000
    uint64_t rdmsr_sysenter_rsp                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_SYSENTER_RSP                   0x40000
    uint64_t wrmsr_sysenter_rsp                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_SYSENTER_RSP                   0x80000
    uint64_t rdmsr_sysenter_rip                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_SYSENTER_RIP                   0x100000
    uint64_t wrmsr_sysenter_rip                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_SYSENTER_RIP                   0x200000
    uint64_t rdmsr_cet_u                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_CET_U                          0x400000
    uint64_t wrmsr_cet_u                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_CET_U                          0x800000
    uint64_t rdmsr_cet_s                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_CET_S                          0x1000000
    uint64_t wrmsr_cet_s                                             : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_CET_S                          0x2000000
    uint64_t rdmsr_pl0_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_PL0_SSP                        0x4000000
    uint64_t wrmsr_pl0_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_PL0_SSP                        0x8000000
    uint64_t rdmsr_pl1_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_PL1_SSP                        0x10000000
    uint64_t wrmsr_pl1_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_PL1_SSP                        0x20000000
    uint64_t rdmsr_pl2_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_PL2_SSP                        0x40000000
    uint64_t wrmsr_pl2_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_PL2_SSP                        0x80000000
    uint64_t rdmsr_pl3_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_PL3_SSP                        0x100000000
    uint64_t wrmsr_pl3_ssp                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_PL3_SSP                        0x200000000
    uint64_t rdmsr_isst_addr                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_ISST_ADDR                      0x400000000
    uint64_t wrmsr_isst_addr                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_ISST_ADDR                      0x800000000
    uint64_t rdmsr_xss                                               : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_XSS                            0x1000000000
    uint64_t wrmsr_xss                                               : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_XSS                            0x2000000000
    uint64_t rdmsr_dbg_ctl                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_DBG_CTL                        0x4000000000
    uint64_t wrmsr_dbg_ctl                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_DBG_CTL                        0x8000000000
    uint64_t rdmsr_last_br_from_ip                                   : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_LAST_BR_FROM_IP                0x10000000000
    uint64_t wrmsr_last_br_from_ip                                   : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_LAST_BR_FROM_IP                0x20000000000
    uint64_t rdmsr_last_br_to_ip                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_LAST_BR_TO_IP                  0x40000000000
    uint64_t wrmsr_last_br_to_ip                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_LAST_BR_TO_IP                  0x80000000000
    uint64_t rdmsr_last_int_from_ip                                  : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_LAST_INT_FROM_IP               0x100000000000
    uint64_t wrmsr_last_int_from_ip                                  : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_LAST_INT_FROM_IP               0x200000000000
    uint64_t rdmsr_last_int_to_ip                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_LAST_INT_TO_IP                 0x400000000000
    uint64_t wrmsr_last_int_to_ip                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_LAST_INT_TO_IP                 0x800000000000
    uint64_t rdmsr_lbr_select                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_LBR_SELECT                     0x1000000000000
    uint64_t wrmsr_lbr_select                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_LBR_SELECT                     0x2000000000000
    uint64_t rdmsr_debugextnctl                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_DEBUGEXTNCTL                   0x4000000000000
    uint64_t wrmsr_debugextnctl                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_DEBUGEXTNCTL                   0x8000000000000
    uint64_t rdmsr_dr0_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_DR0_ADDR_MASK                  0x10000000000000
    uint64_t wrmsr_dr0_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_DR0_ADDR_MASK                  0x20000000000000
    uint64_t rdmsr_dr1_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_DR1_ADDR_MASK                  0x40000000000000
    uint64_t wrmsr_dr1_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_DR1_ADDR_MASK                  0x80000000000000
    uint64_t rdmsr_dr2_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_DR2_ADDR_MASK                  0x100000000000000
    uint64_t wrmsr_dr2_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_DR2_ADDR_MASK                  0x200000000000000
    uint64_t rdmsr_dr3_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_DR3_ADDR_MASK                  0x400000000000000
    uint64_t wrmsr_dr3_addr_mask                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_DR3_ADDR_MASK                  0x800000000000000
    uint64_t rdmsr_spec_ctrl                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_SPEC_CTRL                      0x1000000000000000
    uint64_t wrmsr_spec_ctrl                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_SPEC_CTRL                      0x2000000000000000
    uint64_t rdmsr_pred_cmd                                          : 1;
#define VMSA_INTERCEPT_MSR_VEC0_RDMSR_PRED_CMD                       0x4000000000000000
    uint64_t wrmsr_pred_cmd                                          : 1;
#define VMSA_INTERCEPT_MSR_VEC0_WRMSR_PRED_CMD                       0x8000000000000000
  };

  uint64_t Flags;
} vmsa_intercept_msr_vec0;

typedef union {
  struct {
    uint64_t rdmsr_perf_ctl0                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTL0                      0x01
    uint64_t wrmsr_perf_ctl0                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTL0                      0x02
    uint64_t rdmsr_perf_ctr0                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTR0                      0x04
    uint64_t wrmsr_perf_ctr0                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTR0                      0x08
    uint64_t rdmsr_perf_ctl1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTL1                      0x10
    uint64_t wrmsr_perf_ctl1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTL1                      0x20
    uint64_t rdmsr_perf_ctr1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTR1                      0x40
    uint64_t wrmsr_perf_ctr1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTR1                      0x80
    uint64_t rdmsr_perf_ctl2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTL2                      0x100
    uint64_t wrmsr_perf_ctl2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTL2                      0x200
    uint64_t rdmsr_perf_ctr2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTR2                      0x400
    uint64_t wrmsr_perf_ctr2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTR2                      0x800
    uint64_t rdmsr_perf_ctl3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTL3                      0x1000
    uint64_t wrmsr_perf_ctl3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTL3                      0x2000
    uint64_t rdmsr_perf_ctr3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTR3                      0x4000
    uint64_t wrmsr_perf_ctr3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTR3                      0x8000
    uint64_t rdmsr_perf_ctl4                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTL4                      0x10000
    uint64_t wrmsr_perf_ctl4                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTL4                      0x20000
    uint64_t rdmsr_perf_ctr4                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTR4                      0x40000
    uint64_t wrmsr_perf_ctr4                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTR4                      0x80000
    uint64_t rdmsr_perf_ctl5                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTL5                      0x100000
    uint64_t wrmsr_perf_ctl5                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTL5                      0x200000
    uint64_t rdmsr_perf_ctr5                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_CTR5                      0x400000
    uint64_t wrmsr_perf_ctr5                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_CTR5                      0x800000
    uint64_t reserved_1                                              : 8;
    uint64_t rdmsr_inst_ret_cnt                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_INST_RET_CNT                   0x100000000
    uint64_t wrmsr_inst_ret_cnt                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_INST_RET_CNT                   0x200000000
    uint64_t rdmsr_ibs_fetch_ctl                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_FETCH_CTL                  0x400000000
    uint64_t wrmsr_ibs_fetch_ctl                                     : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_FETCH_CTL                  0x800000000
    uint64_t rdmsr_ibs_fetch_lin_addr                                : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_FETCH_LIN_ADDR             0x1000000000
    uint64_t wrmsr_ibs_fetch_lin_addr                                : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_FETCH_LIN_ADDR             0x2000000000
    uint64_t rdmsr_ibs_op_ctl                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_OP_CTL                     0x4000000000
    uint64_t wrmsr_ibs_op_ctl                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_OP_CTL                     0x8000000000
    uint64_t rdmsr_ibs_op_rip                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_OP_RIP                     0x10000000000
    uint64_t wrmsr_ibs_op_rip                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_OP_RIP                     0x20000000000
    uint64_t rdmsr_ibs_op_data                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_OP_DATA                    0x40000000000
    uint64_t wrmsr_ibs_op_data                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_OP_DATA                    0x80000000000
    uint64_t rdmsr_ibs_op_data2                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_OP_DATA2                   0x100000000000
    uint64_t wrmsr_ibs_op_data2                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_OP_DATA2                   0x200000000000
    uint64_t rdmsr_ibs_op_data3                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_OP_DATA3                   0x400000000000
    uint64_t wrmsr_ibs_op_data3                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_OP_DATA3                   0x800000000000
    uint64_t rdmsr_ibs_dc_linaddr                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_DC_LINADDR                 0x1000000000000
    uint64_t wrmsr_ibs_dc_linaddr                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_DC_LINADDR                 0x2000000000000
    uint64_t rdmsr_ibs_br_tgt_rip                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_BR_TGT_RIP                 0x4000000000000
    uint64_t wrmsr_ibs_br_tgt_rip                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_BR_TGT_RIP                 0x8000000000000
    uint64_t rdmsr_ibs_fetch_extd_ctl                                : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_IBS_FETCH_EXTD_CTL             0x10000000000000
    uint64_t wrmsr_ibs_fetch_extd_ctl                                : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_IBS_FETCH_EXTD_CTL             0x20000000000000
    uint64_t rdmsr_last_branch_stack_from_to                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_LAST_BRANCH_STACK_FROM_TO      0x40000000000000
    uint64_t wrmsr_last_branch_stack_from_to                         : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_LAST_BRANCH_STACK_FROM_TO      0x80000000000000
    uint64_t rdmsr_perf_global_sts                                   : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_GLOBAL_STS                0x100000000000000
    uint64_t wrmsr_perf_global_sts                                   : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_GLOBAL_STS                0x200000000000000
    uint64_t rdmsr_perf_global_ctl                                   : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_GLOBAL_CTL                0x400000000000000
    uint64_t wrmsr_perf_global_ctl                                   : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_GLOBAL_CTL                0x800000000000000
    uint64_t rdmsr_perf_global_sts_clr                               : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_GLOBAL_STS_CLR            0x1000000000000000
    uint64_t wrmsr_perf_global_sts_clr                               : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_GLOBAL_STS_CLR            0x2000000000000000
    uint64_t rdmsr_perf_global_sts_set                               : 1;
#define VMSA_INTERCEPT_MSR_VEC1_RDMSR_PERF_GLOBAL_STS_SET            0x4000000000000000
    uint64_t wrmsr_perf_global_sts_set                               : 1;
#define VMSA_INTERCEPT_MSR_VEC1_WRMSR_PERF_GLOBAL_STS_SET            0x8000000000000000
  };

  uint64_t Flags;
} vmsa_intercept_msr_vec1;

typedef union {
  struct {
    uint64_t rdmsr_pat                                               : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_PAT                            0x01
    uint64_t wrmsr_pat                                               : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_PAT                            0x02
    uint64_t rdmsr_tsc_aux                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_TSC_AUX                        0x04
    uint64_t wrmsr_tsc_aux                                           : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_TSC_AUX                        0x08
    uint64_t rdmsr_ghcb                                              : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_GHCB                           0x10
    uint64_t wrmsr_ghcb                                              : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_GHCB                           0x20
    uint64_t rdmsr_guest_tsc_freq                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_GUEST_TSC_FREQ                 0x40
    uint64_t wrmsr_guest_tsc_freq                                    : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_GUEST_TSC_FREQ                 0x80
    uint64_t rdmsr_sev_status                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_SEV_STATUS                     0x100
    uint64_t wrmsr_sev_status                                        : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_SEV_STATUS                     0x200
    uint64_t rdmsr_virtual_tom                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_VIRTUAL_TOM                    0x400
    uint64_t wrmsr_virtual_tom                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_VIRTUAL_TOM                    0x800
    uint64_t rdmsr_fred_rsp0                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_RSP0                      0x1000
    uint64_t wrmsr_fred_rsp0                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_RSP0                      0x2000
    uint64_t rdmsr_fred_rsp1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_RSP1                      0x4000
    uint64_t wrmsr_fred_rsp1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_RSP1                      0x8000
    uint64_t rdmsr_fred_rsp2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_RSP2                      0x10000
    uint64_t wrmsr_fred_rsp2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_RSP2                      0x20000
    uint64_t rdmsr_fred_rsp3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_RSP3                      0x40000
    uint64_t wrmsr_fred_rsp3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_RSP3                      0x80000
    uint64_t rdmsr_fred_stklvls                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_STKLVLS                   0x100000
    uint64_t wrmsr_fred_stklvls                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_STKLVLS                   0x200000
    uint64_t rdmsr_fred_ssp1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_SSP1                      0x400000
    uint64_t wrmsr_fred_ssp1                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_SSP1                      0x800000
    uint64_t rdmsr_fred_ssp2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_SSP2                      0x1000000
    uint64_t wrmsr_fred_ssp2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_SSP2                      0x2000000
    uint64_t rdmsr_fred_ssp3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_SSP3                      0x4000000
    uint64_t wrmsr_fred_ssp3                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_SSP3                      0x8000000
    uint64_t rdmsr_fred_config                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_FRED_CONFIG                    0x10000000
    uint64_t wrmsr_fred_config                                       : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_FRED_CONFIG                    0x20000000
    uint64_t reserved_1                                              : 4;
    uint64_t rdmsr_ibsopctl2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_IBSOPCTL2                      0x400000000
    uint64_t wrmsr_ibsopctl2                                         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_IBSOPCTL2                      0x800000000
    uint64_t rdmsr_ibsfetchctl2                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_IBSFETCHCTL2                   0x1000000000
    uint64_t wrmsr_ibsfetchctl2                                      : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_IBSFETCHCTL2                   0x2000000000
    uint64_t rdmsr_ibsbufferbase_ibsbuffersize_ibsbuffertail         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_RDMSR_IBSBUFFERBASE_IBSBUFFERSIZE_IBSBUFFERTAIL 0x4000000000
    uint64_t wrmsr_ibsbufferbase_ibsbuffersize_ibsbuffertail         : 1;
#define VMSA_INTERCEPT_MSR_VEC2_WRMSR_IBSBUFFERBASE_IBSBUFFERSIZE_IBSBUFFERTAIL 0x8000000000
    uint64_t reserved_2                                              : 24;
  };

  uint64_t Flags;
} vmsa_intercept_msr_vec2;

#pragma pack(push, 1)
typedef struct {
  uint16_t selector;
  uint16_t attributes;
  uint32_t limit;
  uint64_t base;
} vmcb_dtr;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t reserved0[32];
  uint32_t apic_id;
  uint8_t reserved1[12];
  uint32_t apic_version;
  uint8_t reserved2[76];
  uint32_t tpr;
  uint8_t reserved3[12];
  uint32_t apr;
  uint8_t reserved4[12];
  uint32_t ppr;
  uint8_t reserved5[12];
  uint32_t eoi;
  uint8_t reserved6[12];
  uint32_t rrd;
  uint8_t reserved7[12];
  uint32_t ldr;
  uint8_t reserved8[12];
  uint32_t dfr;
  uint8_t reserved9[12];
  uint32_t svr;
  uint8_t reserved10[12];
  uint32_t isr0;
  uint8_t reserved11[12];
  uint32_t isr1;
  uint8_t reserved12[12];
  uint32_t isr2;
  uint8_t reserved13[12];
  uint32_t isr3;
  uint8_t reserved14[12];
  uint32_t isr4;
  uint8_t reserved15[12];
  uint32_t isr5;
  uint8_t reserved16[12];
  uint32_t isr6;
  uint8_t reserved17[12];
  uint32_t isr7;
  uint8_t reserved18[12];
  uint32_t tmr0;
  uint8_t reserved19[12];
  uint32_t tmr1;
  uint8_t reserved20[12];
  uint32_t tmr2;
  uint8_t reserved21[12];
  uint32_t tmr3;
  uint8_t reserved22[12];
  uint32_t tmr4;
  uint8_t reserved23[12];
  uint32_t tmr5;
  uint8_t reserved24[12];
  uint32_t tmr6;
  uint8_t reserved25[12];
  uint32_t tmr7;
  uint8_t reserved26[12];
  uint32_t irr0;
  uint8_t reserved27[12];
  uint32_t irr1;
  uint8_t reserved28[12];
  uint32_t irr2;
  uint8_t reserved29[12];
  uint32_t irr3;
  uint8_t reserved30[12];
  uint32_t irr4;
  uint8_t reserved31[12];
  uint32_t irr5;
  uint8_t reserved32[12];
  uint32_t irr6;
  uint8_t reserved33[12];
  uint32_t irr7;
  uint32_t reserved34;
  uint32_t nmi_req;
  uint32_t reserved35;
  uint32_t esr;
  uint8_t reserved36[124];
  uint32_t icrl;
  uint8_t reserved37[12];
  uint32_t icrh;
  uint8_t reserved38[12];
  uint32_t lvt_timer;
  uint8_t reserved39[12];
  uint32_t lvt_thermal;
  uint8_t reserved40[12];
  uint32_t lvt_perf;
  uint8_t reserved41[12];
  uint32_t lvt_lint0;
  uint8_t reserved42[12];
  uint32_t lvt_lint1;
  uint8_t reserved43[12];
  uint32_t lvt_error;
  uint8_t reserved44[12];
  uint32_t timer_initial_count;
  uint8_t reserved45[12];
  uint32_t timer_current_count;
  uint8_t reserved46[76];
  uint32_t timer_divide_config;
  uint8_t reserved47[28];
  uint32_t ext_apic_feature;
  uint8_t reserved48[12];
  uint32_t ext_apic_control;
  uint8_t reserved49[12];
  uint32_t seoi;
  uint8_t reserved50[92];
  uint32_t ier0;
  uint8_t reserved51[12];
  uint32_t ier1;
  uint8_t reserved52[12];
  uint32_t ier2;
  uint8_t reserved53[12];
  uint32_t ier3;
  uint8_t reserved54[12];
  uint32_t ier4;
  uint8_t reserved55[12];
  uint32_t ier5;
  uint8_t reserved56[12];
  uint32_t ier6;
  uint8_t reserved57[12];
  uint32_t ier7;
  uint8_t reserved58[12];
  uint32_t ext_lvt0;
  uint8_t reserved59[12];
  uint32_t ext_lvt1;
  uint8_t reserved60[12];
  uint32_t ext_lvt2;
  uint8_t reserved61[12];
  uint32_t ext_lvt3;
  uint8_t reserved62[12];
  uint32_t ext_lvt4;
  uint8_t reserved63[12];
  uint32_t ext_lvt5;
  uint8_t reserved64[12];
  uint32_t ext_lvt6;
  uint8_t reserved65[12];
  uint32_t ext_lvt7;
  uint8_t reserved66[2700];
} avic_page;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint32_t intercept_vector0;
  uint32_t intercept_vector1;
  uint32_t intercept_vector2;
  uint32_t intercept_vector3;
  uint32_t intercept_vector4;
  uint32_t intercept_vector5;
  uint8_t reserved0[36];
  uint16_t pause_filter_threshold;
  uint16_t pause_filter_count;
  uint64_t iopm_base_pa;
  uint64_t msrpm_base_pa;
  uint64_t tsc_offset;
  uint64_t asid_tlb_control;
  uint64_t virq;
  uint64_t control_flags;
  uint64_t exitcode;
  uint64_t exitinfo1;
  uint64_t exitinfo2;
  uint64_t exitintinfo;
  uint64_t np_flags;
  uint64_t avic_apic_bar;
  uint64_t ghcb_pa;
  uint64_t eventinj;
  uint64_t n_cr3;
  uint64_t misc_flags;
  uint64_t clean_bits;
  uint64_t n_rip;
  uint8_t instruction_bytes[16];
  uint64_t avic_apic_backing_page;
  uint64_t reserved1;
  uint64_t avic_logical_table;
  uint64_t avic_physical_table;
  uint64_t reserved2;
  uint64_t vmsa_pointer;
  uint64_t vmgexit_rax;
  uint64_t vmgexit_cpl;
  uint64_t bus_lock_threshold_counter;
  uint64_t gaat_pointer;
  uint32_t gaat_prefix;
  uint32_t update_irr;
  uint64_t allowed_sev_features;
  uint64_t guest_sev_features;
  uint64_t esmtp_timeout_ctl;
  uint8_t requested_irr[32];
  uint64_t exitintdata;
  uint64_t eventinjdata;
  uint64_t allowed_perf_ctl0;
  uint64_t allowed_perf_ctl1;
  uint64_t allowed_perf_ctl2;
  uint64_t allowed_perf_ctl3;
  uint64_t allowed_perf_ctl4;
  uint64_t allowed_perf_ctl5;
  uint8_t reserved3[16];
  uint64_t allowed_perf_ctl_mask;
  uint64_t pml_base;
  uint16_t pml_index;
  uint8_t reserved4[526];
  uint8_t reserved_host[32];
} vmcb_control_area;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t es;
  uint16_t es_attrib;
  uint32_t es_limit;
  uint64_t es_base;
  uint16_t cs;
  uint16_t cs_attrib;
  uint32_t cs_limit;
  uint64_t cs_base;
  uint16_t ss;
  uint16_t ss_attrib;
  uint32_t ss_limit;
  uint64_t ss_base;
  uint16_t ds;
  uint16_t ds_attrib;
  uint32_t ds_limit;
  uint64_t ds_base;
  uint16_t fs;
  uint16_t fs_attrib;
  uint32_t fs_limit;
  uint64_t fs_base;
  uint16_t gs;
  uint16_t gs_attrib;
  uint32_t gs_limit;
  uint64_t gs_base;
  uint16_t gdtr;
  uint16_t gdtr_attrib;
  uint32_t gdtr_limit;
  uint64_t gdtr_base;
  uint16_t ldtr;
  uint16_t ldtr_attrib;
  uint32_t ldtr_limit;
  uint64_t ldtr_base;
  uint16_t idtr;
  uint16_t idtr_attrib;
  uint32_t idtr_limit;
  uint64_t idtr_base;
  uint16_t tr;
  uint16_t tr_attrib;
  uint32_t tr_limit;
  uint64_t tr_base;
  uint8_t reserved0[43];
  uint8_t cpl;
  uint32_t reserved1;
  uint64_t efer;
  uint64_t reserved2;
  uint64_t perf_ctl0;
  uint64_t perf_ctr0;
  uint64_t perf_ctl1;
  uint64_t perf_ctr1;
  uint64_t perf_ctl2;
  uint64_t perf_ctr2;
  uint64_t perf_ctl3;
  uint64_t perf_ctr3;
  uint64_t perf_ctl4;
  uint64_t perf_ctr4;
  uint64_t perf_ctl5;
  uint64_t perf_ctr5;
  uint64_t reserved3;
  uint64_t cr4;
  uint64_t cr3;
  uint64_t cr0;
  uint64_t dr7;
  uint64_t dr6;
  uint64_t rflags;
  uint64_t rip;
  uint8_t reserved4[64];
  uint64_t instr_retired_ctr;
  uint64_t perf_ctr_global_sts;
  uint64_t perf_ctr_global_ctl;
  uint64_t rsp;
  uint64_t s_cet;
  uint64_t ssp;
  uint64_t isst_addr;
  uint64_t rax;
  uint64_t star;
  uint64_t lstar;
  uint64_t cstar;
  uint64_t sfmask;
  uint64_t kernelgsbase;
  uint64_t sysenter_cs;
  uint64_t sysenter_esp;
  uint64_t sysenter_eip;
  uint64_t cr2;
  uint8_t reserved5[32];
  uint64_t g_pat;
  uint64_t dbgctl;
  uint64_t br_from;
  uint64_t br_to;
  uint64_t lastexcpfrom;
  uint64_t lastexcpto;
  uint64_t dbgextnctl;
  uint8_t reserved6[64];
  uint64_t spec_ctrl;
  uint8_t reserved7[904];
  uint8_t lbr_stack_from[128];
  uint8_t lbr_stack_to[128];
  uint64_t lbr_select;
  uint64_t ibs_fetch_ctl;
  uint64_t ibs_fetch_linaddr;
  uint64_t ibs_op_ctl;
  uint64_t ibs_op_rip;
  uint64_t ibs_op_data;
  uint64_t ibs_op_data2;
  uint64_t ibs_op_data3;
  uint64_t ibs_dc_linaddr;
  uint64_t ibs_brtgt_rip;
  uint64_t ibs_fetch_extd_ctl;
  uint64_t ibs_fetch_ctl2;
  uint64_t ibs_op_ctl2;
  uint64_t ibs_buffer_base;
  uint32_t ibs_buffer_size;
  uint32_t ibs_buffer_tail;
  uint8_t reserved8[216];
  uint64_t fred_rsp1;
  uint64_t fred_rsp2;
  uint64_t fred_rsp3;
  uint64_t fred_stklvls;
  uint64_t fred_ssp1;
  uint64_t fred_ssp2;
  uint64_t fred_ssp3;
  uint64_t fred_config;
  uint8_t reserved9[768];
} vmcb_state_save_area;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint16_t es_selector;
  uint16_t es_attributes;
  uint32_t es_limit;
  uint64_t es_base;
  uint16_t cs_selector;
  uint16_t cs_attributes;
  uint32_t cs_limit;
  uint64_t cs_base;
  uint16_t ss_selector;
  uint16_t ss_attributes;
  uint32_t ss_limit;
  uint64_t ss_base;
  uint16_t ds_selector;
  uint16_t ds_attributes;
  uint32_t ds_limit;
  uint64_t ds_base;
  uint16_t fs_selector;
  uint16_t fs_attributes;
  uint32_t fs_limit;
  uint64_t fs_base;
  uint16_t gs_selector;
  uint16_t gs_attributes;
  uint32_t gs_limit;
  uint64_t gs_base;
  uint16_t gdtr_selector;
  uint16_t gdtr_attributes;
  uint32_t gdtr_limit;
  uint64_t gdtr_base;
  uint16_t ldtr_selector;
  uint16_t ldtr_attributes;
  uint32_t ldtr_limit;
  uint64_t ldtr_base;
  uint16_t idtr_selector;
  uint16_t idtr_attributes;
  uint32_t idtr_limit;
  uint64_t idtr_base;
  uint16_t tr_selector;
  uint16_t tr_attributes;
  uint32_t tr_limit;
  uint64_t tr_base;
  uint64_t pl0_ssp;
  uint64_t pl1_ssp;
  uint64_t pl2_ssp;
  uint64_t pl3_ssp;
  uint64_t u_cet;
  uint16_t reserved0;
  uint8_t vmpl;
  uint8_t cpl;
  uint32_t reserved1;
  uint64_t efer;
  uint64_t reserved2;
  uint64_t perf_ctl0;
  uint64_t perf_ctr0;
  uint64_t perf_ctl1;
  uint64_t perf_ctr1;
  uint64_t perf_ctl2;
  uint64_t perf_ctr2;
  uint64_t perf_ctl3;
  uint64_t perf_ctr3;
  uint64_t perf_ctl4;
  uint64_t perf_ctr4;
  uint64_t perf_ctl5;
  uint64_t perf_ctr5;
  uint64_t xss;
  uint64_t cr4;
  uint64_t cr3;
  uint64_t cr0;
  uint64_t dr7;
  uint64_t dr6;
  uint64_t rflags;
  uint64_t rip;
  uint64_t dr0;
  uint64_t dr1;
  uint64_t dr2;
  uint64_t dr3;
  uint64_t dr0_addr_mask;
  uint64_t dr1_addr_mask;
  uint64_t dr2_addr_mask;
  uint64_t dr3_addr_mask;
  uint64_t instr_retired_ctr;
  uint64_t perf_ctr_global_sts;
  uint64_t perf_ctr_global_ctl;
  uint64_t rsp;
  uint64_t s_cet;
  uint64_t ssp;
  uint64_t isst_addr;
  uint64_t rax;
  uint64_t star;
  uint64_t lstar;
  uint64_t cstar;
  uint64_t sfmask;
  uint64_t kernelgsbase;
  uint64_t sysenter_cs;
  uint64_t sysenter_esp;
  uint64_t sysenter_eip;
  uint64_t cr2;
  uint8_t reserved3[32];
  uint64_t g_pat;
  uint64_t dbgctl;
  uint64_t br_from;
  uint64_t br_to;
  uint64_t lastexcpfrom;
  uint64_t lastexcpto;
  uint64_t dbgextnctl;
  uint8_t reserved4[64];
  uint64_t spec_ctrl;
  uint32_t pkru;
  uint32_t tsc_aux;
  uint64_t guest_tsc_scale;
  uint64_t guest_tsc_offset;
  uint64_t reg_prot_nonce;
  uint64_t rcx;
  uint64_t rdx;
  uint64_t rbx;
  uint64_t secure_avic_ctl;
  uint64_t rbp;
  uint64_t rsi;
  uint64_t rdi;
  uint64_t r8;
  uint64_t r9;
  uint64_t r10;
  uint64_t r11;
  uint64_t r12;
  uint64_t r13;
  uint64_t r14;
  uint64_t r15;
  uint8_t reserved5[16];
  uint64_t guest_exitinfo1;
  uint64_t guest_exitinfo2;
  uint64_t guest_exitintinfo;
  uint64_t guest_nrip;
  uint64_t sev_features;
  uint64_t vintr_ctrl;
  uint64_t guest_exitcode;
  uint64_t virtual_tom;
  uint64_t tlb_id;
  uint64_t pcpu_id;
  uint64_t eventinj;
  uint64_t xcr0;
  uint8_t reserved6[16];
  uint64_t x87_dp;
  uint32_t mxcsr;
  uint16_t x87_ftw;
  uint16_t x87_fsw;
  uint16_t x87_fcw;
  uint16_t x87_fop;
  uint16_t x87_ds;
  uint16_t x87_cs;
  uint64_t x87_rip;
  uint8_t x87_reg[80];
  uint8_t xmm_reg[256];
  uint8_t ymm_hi_reg[256];
  uint8_t lbr_stack_from[128];
  uint8_t lbr_stack_to[128];
  uint64_t lbr_select;
  uint64_t ibs_fetch_ctl;
  uint64_t ibs_fetch_linaddr;
  uint64_t ibs_op_ctl;
  uint64_t ibs_op_rip;
  uint64_t ibs_op_data;
  uint64_t ibs_op_data2;
  uint64_t ibs_op_data3;
  uint64_t ibs_dc_linaddr;
  uint64_t ibs_brtgt_rip;
  uint64_t ibs_fetch_extd_ctl;
  uint64_t ibs_fetch_ctl2;
  uint64_t ibs_op_ctl2;
  uint64_t ibs_buffer_base;
  uint32_t ibs_buffer_size;
  uint32_t ibs_buffer_tail;
  uint8_t reserved7[184];
  uint32_t vcpu_id;
  uint32_t vcpu_sibling_mask;
  uint64_t guest_exitintdata;
  uint64_t guest_eventinjdata;
  uint64_t fred_rsp0;
  uint64_t fred_rsp1;
  uint64_t fred_rsp2;
  uint64_t fred_rsp3;
  uint64_t fred_stklvls;
  uint64_t fred_ssp1;
  uint64_t fred_ssp2;
  uint64_t fred_ssp3;
  uint64_t fred_config;
  uint32_t intercept_vec_0;
  uint32_t intercept_vec_1;
  uint32_t intercept_vec_2;
  uint32_t intercept_vec_3;
  uint32_t intercept_vec_4;
  uint32_t intercept_vec_5;
  uint32_t intercept_vec_6;
  uint32_t intercept_vec_7;
  uint64_t intercept_msr_vec_0;
  uint64_t intercept_msr_vec_1;
  uint64_t intercept_msr_vec_2;
  uint64_t intercept_msr_vec_3;
  uint8_t reserved8[64];
  uint8_t fpreg_k[64];
  uint8_t fpreg_zmmhi[512];
  uint8_t fpreg_hizmm[1024];
  uint8_t reserved9[64];
} vmsa;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct {
  uint8_t control_area[1024];
  uint8_t state_save_area[3072];
} vmcb;
#pragma pack(pop)

#define VMEXIT_CR_0_15_READ                                          0x00000000
#define VMEXIT_CR_0_15_WRITE                                         0x00000010
#define VMEXIT_DR_0_15_READ                                          0x00000020
#define VMEXIT_DR_0_15_WRITE                                         0x00000030
#define VMEXIT_EXCP_0_31                                             0x00000040
#define VMEXIT_INTR                                                  0x00000060
#define VMEXIT_NMI                                                   0x00000061
#define VMEXIT_SMI                                                   0x00000062
#define VMEXIT_INIT                                                  0x00000063
#define VMEXIT_VINTR                                                 0x00000064
#define VMEXIT_CR0_SEL_WRITE                                         0x00000065
#define VMEXIT_IDTR_READ                                             0x00000066
#define VMEXIT_GDTR_READ                                             0x00000067
#define VMEXIT_LDTR_READ                                             0x00000068
#define VMEXIT_TR_READ                                               0x00000069
#define VMEXIT_IDTR_WRITE                                            0x0000006A
#define VMEXIT_GDTR_WRITE                                            0x0000006B
#define VMEXIT_LDTR_WRITE                                            0x0000006C
#define VMEXIT_TR_WRITE                                              0x0000006D
#define VMEXIT_RDTSC                                                 0x0000006E
#define VMEXIT_RDPMC                                                 0x0000006F
#define VMEXIT_PUSHF                                                 0x00000070
#define VMEXIT_POPF                                                  0x00000071
#define VMEXIT_CPUID                                                 0x00000072
#define VMEXIT_RSM                                                   0x00000073
#define VMEXIT_IRET                                                  0x00000074
#define VMEXIT_SWINT                                                 0x00000075
#define VMEXIT_INVD                                                  0x00000076
#define VMEXIT_PAUSE                                                 0x00000077
#define VMEXIT_HLT                                                   0x00000078
#define VMEXIT_INVLPG                                                0x00000079
#define VMEXIT_INVLPGA                                               0x0000007A
#define VMEXIT_IOIO                                                  0x0000007B
#define VMEXIT_MSR                                                   0x0000007C
#define VMEXIT_TASK_SWITCH                                           0x0000007D
#define VMEXIT_FERR_FREEZE                                           0x0000007E
#define VMEXIT_SHUTDOWN                                              0x0000007F
#define VMEXIT_VMRUN                                                 0x00000080
#define VMEXIT_VMMCALL                                               0x00000081
#define VMEXIT_VMLOAD                                                0x00000082
#define VMEXIT_VMSAVE                                                0x00000083
#define VMEXIT_STGI                                                  0x00000084
#define VMEXIT_CLGI                                                  0x00000085
#define VMEXIT_SKINIT                                                0x00000086
#define VMEXIT_RDTSCP                                                0x00000087
#define VMEXIT_ICEBP                                                 0x00000088
#define VMEXIT_WBINVD                                                0x00000089
#define VMEXIT_MONITOR                                               0x0000008A
#define VMEXIT_MWAIT                                                 0x0000008B
#define VMEXIT_MWAIT_CONDITIONAL                                     0x0000008C
#define VMEXIT_XSETBV                                                0x0000008D
#define VMEXIT_RDPRU                                                 0x0000008E
#define VMEXIT_EFER_WRITE_TRAP                                       0x0000008F
#define VMEXIT_CR0_WRITE_TRAP                                        0x00000090
#define VMEXIT_CR3_WRITE_TRAP                                        0x00000093
#define VMEXIT_CR4_WRITE_TRAP                                        0x00000094
#define VMEXIT_INVLPGB                                               0x000000A0
#define VMEXIT_INVLPGB_ILLEGAL                                       0x000000A1
#define VMEXIT_INVPCID                                               0x000000A2
#define VMEXIT_MCOMMIT                                               0x000000A3
#define VMEXIT_TLBSYNC                                               0x000000A4
#define VMEXIT_BUSLOCK                                               0x000000A5
#define VMEXIT_IDLE_HLT                                              0x000000A6
#define VMEXIT_NPF                                                   0x00000400
#define VMEXIT_AVIC_INCOMPLETE_IPI                                   0x00000401
#define VMEXIT_AVIC_NOACCEL                                          0x00000402
#define VMEXIT_VMGEXIT                                               0x00000403
#define VMEXIT_PML_FULL                                              0x00000407

#define VMEXIT_INVALID                                               0xFFFFFFFFFFFFFFFF
/**
 * @}
 */

/**
 * @defgroup enums \
 *           AMD64 register, operand-size, and encoding enumerations
 * @{
 */
#define RAX                                                          0x00000000
#define RCX                                                          0x00000001
#define RDX                                                          0x00000002
#define RBX                                                          0x00000003
#define RSP                                                          0x00000004
#define RBP                                                          0x00000005
#define RSI                                                          0x00000006
#define RDI                                                          0x00000007
#define R8                                                           0x00000008
#define R9                                                           0x00000009
#define R10                                                          0x0000000A
#define R11                                                          0x0000000B
#define R12                                                          0x0000000C
#define R13                                                          0x0000000D
#define R14                                                          0x0000000E
#define R15                                                          0x0000000F

#define REGISTER_SIZE_BITS_8                                         0x00000008
#define REGISTER_SIZE_BITS_16                                        0x00000010
#define REGISTER_SIZE_BITS_32                                        0x00000020
#define REGISTER_SIZE_BITS_64                                        0x00000040
#define REGISTER_SIZE_BITS_128                                       0x00000080
#define REGISTER_SIZE_BITS_256                                       0x00000100
#define REGISTER_SIZE_BITS_512                                       0x00000200

#define SEG_ES                                                       0x00000000
#define SEG_CS                                                       0x00000001
#define SEG_SS                                                       0x00000002
#define SEG_DS                                                       0x00000003
#define SEG_FS                                                       0x00000004
#define SEG_GS                                                       0x00000005

#define ST0                                                          0x00000000
#define ST1                                                          0x00000001
#define ST2                                                          0x00000002
#define ST3                                                          0x00000003
#define ST4                                                          0x00000004
#define ST5                                                          0x00000005
#define ST6                                                          0x00000006
#define ST7                                                          0x00000007

#define CR0                                                          0x00000000
#define CR2                                                          0x00000002
#define CR3                                                          0x00000003
#define CR4                                                          0x00000004
#define CR8                                                          0x00000008

#define DR0                                                          0x00000000
#define DR1                                                          0x00000001
#define DR2                                                          0x00000002
#define DR3                                                          0x00000003
#define DR4                                                          0x00000004
#define DR5                                                          0x00000005
#define DR6                                                          0x00000006
#define DR7                                                          0x00000007

/**
 * @}
 */

/**
 * @defgroup cpuid \
 *           CPUID function and register definitions for AMD64 processors
 * @{
 */
#define CPUID_FN00000000                                             0x00000000
typedef union {
  struct {
    uint32_t l_func_std                                              : 32;
#define CPUID_FN00000000_EAX_L_FUNC_STD                              0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn00000000_eax;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
#define CPUID_FN00000000_EBX_VENDOR                                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn00000000_ebx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
#define CPUID_FN00000000_ECX_VENDOR                                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn00000000_ecx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
#define CPUID_FN00000000_EDX_VENDOR                                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn00000000_edx;

#define CPUID_FN00000001                                             0x00000001
typedef union {
  struct {
    uint32_t stepping                                                : 4;
#define CPUID_FN00000001_EAX_STEPPING                                0x0F
    uint32_t base_model                                              : 4;
#define CPUID_FN00000001_EAX_BASE_MODEL                              0xF0
    uint32_t base_family                                             : 4;
#define CPUID_FN00000001_EAX_BASE_FAMILY                             0xF00
    uint32_t reserved_1                                              : 4;
    uint32_t ext_model                                               : 4;
#define CPUID_FN00000001_EAX_EXT_MODEL                               0xF0000
    uint32_t ext_family                                              : 8;
#define CPUID_FN00000001_EAX_EXT_FAMILY                              0xFF00000
    uint32_t reserved_2                                              : 4;
  };

  uint32_t Flags;
} cpuid_fn00000001_eax;

typedef union {
  struct {
    uint32_t field_8bit_brand_id                                     : 8;
#define CPUID_FN00000001_EBX_FIELD_8BIT_BRAND_ID                     0xFF
    uint32_t cl_flush                                                : 8;
#define CPUID_FN00000001_EBX_CL_FLUSH                                0xFF00
    uint32_t logical_processor_count                                 : 8;
#define CPUID_FN00000001_EBX_LOGICAL_PROCESSOR_COUNT                 0xFF0000
    uint32_t local_apic_id                                           : 8;
#define CPUID_FN00000001_EBX_LOCAL_APIC_ID                           0xFF000000
  };

  uint32_t Flags;
} cpuid_fn00000001_ebx;

typedef union {
  struct {
    uint32_t sse3                                                    : 1;
#define CPUID_FN00000001_ECX_SSE3                                    0x01
    uint32_t pclmulqdq                                               : 1;
#define CPUID_FN00000001_ECX_PCLMULQDQ                               0x02
    uint32_t reserved_1                                              : 1;
    uint32_t monitor                                                 : 1;
#define CPUID_FN00000001_ECX_MONITOR                                 0x08
    uint32_t reserved_2                                              : 5;
    uint32_t ssse3                                                   : 1;
#define CPUID_FN00000001_ECX_SSSE3                                   0x200
    uint32_t reserved_3                                              : 2;
    uint32_t fma                                                     : 1;
#define CPUID_FN00000001_ECX_FMA                                     0x1000
    uint32_t cmpxchg16b                                              : 1;
#define CPUID_FN00000001_ECX_CMPXCHG16B                              0x2000
    uint32_t reserved_4                                              : 5;
    uint32_t sse41                                                   : 1;
#define CPUID_FN00000001_ECX_SSE41                                   0x80000
    uint32_t sse42                                                   : 1;
#define CPUID_FN00000001_ECX_SSE42                                   0x100000
    uint32_t x2apic                                                  : 1;
#define CPUID_FN00000001_ECX_X2APIC                                  0x200000
    uint32_t movbe                                                   : 1;
#define CPUID_FN00000001_ECX_MOVBE                                   0x400000
    uint32_t popcnt                                                  : 1;
#define CPUID_FN00000001_ECX_POPCNT                                  0x800000
    uint32_t reserved_5                                              : 1;
    uint32_t aes                                                     : 1;
#define CPUID_FN00000001_ECX_AES                                     0x2000000
    uint32_t xsave                                                   : 1;
#define CPUID_FN00000001_ECX_XSAVE                                   0x4000000
    uint32_t osxsave                                                 : 1;
#define CPUID_FN00000001_ECX_OSXSAVE                                 0x8000000
    uint32_t avx                                                     : 1;
#define CPUID_FN00000001_ECX_AVX                                     0x10000000
    uint32_t f16c                                                    : 1;
#define CPUID_FN00000001_ECX_F16C                                    0x20000000
    uint32_t rdrand                                                  : 1;
#define CPUID_FN00000001_ECX_RDRAND                                  0x40000000
    uint32_t reserved_6                                              : 1;
  };

  uint32_t Flags;
} cpuid_fn00000001_ecx;

typedef union {
  struct {
    uint32_t fpu                                                     : 1;
#define CPUID_FN00000001_EDX_FPU                                     0x01
    uint32_t vme                                                     : 1;
#define CPUID_FN00000001_EDX_VME                                     0x02
    uint32_t de                                                      : 1;
#define CPUID_FN00000001_EDX_DE                                      0x04
    uint32_t pse                                                     : 1;
#define CPUID_FN00000001_EDX_PSE                                     0x08
    uint32_t tsc                                                     : 1;
#define CPUID_FN00000001_EDX_TSC                                     0x10
    uint32_t msr                                                     : 1;
#define CPUID_FN00000001_EDX_MSR                                     0x20
    uint32_t pae                                                     : 1;
#define CPUID_FN00000001_EDX_PAE                                     0x40
    uint32_t mce                                                     : 1;
#define CPUID_FN00000001_EDX_MCE                                     0x80
    uint32_t cmpxchg8b                                               : 1;
#define CPUID_FN00000001_EDX_CMPXCHG8B                               0x100
    uint32_t apic                                                    : 1;
#define CPUID_FN00000001_EDX_APIC                                    0x200
    uint32_t reserved_1                                              : 1;
    uint32_t sys_enter_sys_exit                                      : 1;
#define CPUID_FN00000001_EDX_SYS_ENTER_SYS_EXIT                      0x800
    uint32_t mtrr                                                    : 1;
#define CPUID_FN00000001_EDX_MTRR                                    0x1000
    uint32_t pge                                                     : 1;
#define CPUID_FN00000001_EDX_PGE                                     0x2000
    uint32_t mca                                                     : 1;
#define CPUID_FN00000001_EDX_MCA                                     0x4000
    uint32_t cmov                                                    : 1;
#define CPUID_FN00000001_EDX_CMOV                                    0x8000
    uint32_t pat                                                     : 1;
#define CPUID_FN00000001_EDX_PAT                                     0x10000
    uint32_t pse36                                                   : 1;
#define CPUID_FN00000001_EDX_PSE36                                   0x20000
    uint32_t reserved_2                                              : 1;
    uint32_t clfsh                                                   : 1;
#define CPUID_FN00000001_EDX_CLFSH                                   0x80000
    uint32_t reserved_3                                              : 3;
    uint32_t mmx                                                     : 1;
#define CPUID_FN00000001_EDX_MMX                                     0x800000
    uint32_t fxsr                                                    : 1;
#define CPUID_FN00000001_EDX_FXSR                                    0x1000000
    uint32_t sse                                                     : 1;
#define CPUID_FN00000001_EDX_SSE                                     0x2000000
    uint32_t sse2                                                    : 1;
#define CPUID_FN00000001_EDX_SSE2                                    0x4000000
    uint32_t reserved_4                                              : 1;
    uint32_t htt                                                     : 1;
#define CPUID_FN00000001_EDX_HTT                                     0x10000000
    uint32_t reserved_5                                              : 3;
  };

  uint32_t Flags;
} cpuid_fn00000001_edx;

#define CPUID_FN00000002_00000004                                    0x00000002
#define CPUID_FN00000005                                             0x00000005
typedef union {
  struct {
    uint32_t mon_line_size_min                                       : 16;
#define CPUID_FN00000005_EAX_MON_LINE_SIZE_MIN                       0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn00000005_eax;

typedef union {
  struct {
    uint32_t mon_line_size_max                                       : 16;
#define CPUID_FN00000005_EBX_MON_LINE_SIZE_MAX                       0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn00000005_ebx;

typedef union {
  struct {
    uint32_t emx                                                     : 1;
#define CPUID_FN00000005_ECX_EMX                                     0x01
    uint32_t ibe                                                     : 1;
#define CPUID_FN00000005_ECX_IBE                                     0x02
    uint32_t reserved_1                                              : 30;
  };

  uint32_t Flags;
} cpuid_fn00000005_ecx;

#define CPUID_FN00000006                                             0x00000006
typedef union {
  struct {
    uint32_t reserved_1                                              : 2;
    uint32_t arat                                                    : 1;
#define CPUID_FN00000006_EAX_ARAT                                    0x04
    uint32_t reserved_2                                              : 29;
  };

  uint32_t Flags;
} cpuid_fn00000006_eax;

typedef union {
  struct {
    uint32_t eff_freq                                                : 1;
#define CPUID_FN00000006_ECX_EFF_FREQ                                0x01
    uint32_t reserved_1                                              : 31;
  };

  uint32_t Flags;
} cpuid_fn00000006_ecx;

#define CPUID_FN00000007                                             0x00000007
typedef union {
  struct {
    uint32_t max_sub_fn                                              : 32;
#define CPUID_FN00000007_X0_EAX_MAX_SUB_FN                           0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn00000007_x0_eax;

typedef union {
  struct {
    uint32_t fsgsbase                                                : 1;
#define CPUID_FN00000007_X0_EBX_FSGSBASE                             0x01
    uint32_t tscadjust                                               : 1;
#define CPUID_FN00000007_X0_EBX_TSCADJUST                            0x02
    uint32_t reserved_1                                              : 1;
    uint32_t bmi1                                                    : 1;
#define CPUID_FN00000007_X0_EBX_BMI1                                 0x08
    uint32_t reserved_2                                              : 1;
    uint32_t avx2                                                    : 1;
#define CPUID_FN00000007_X0_EBX_AVX2                                 0x20
    uint32_t reserved_3                                              : 1;
    uint32_t smep                                                    : 1;
#define CPUID_FN00000007_X0_EBX_SMEP                                 0x80
    uint32_t bmi2                                                    : 1;
#define CPUID_FN00000007_X0_EBX_BMI2                                 0x100
    uint32_t erms                                                    : 1;
#define CPUID_FN00000007_X0_EBX_ERMS                                 0x200
    uint32_t invpcid                                                 : 1;
#define CPUID_FN00000007_X0_EBX_INVPCID                              0x400
    uint32_t reserved_4                                              : 1;
    uint32_t pqm                                                     : 1;
#define CPUID_FN00000007_X0_EBX_PQM                                  0x1000
    uint32_t reserved_5                                              : 2;
    uint32_t pqe                                                     : 1;
#define CPUID_FN00000007_X0_EBX_PQE                                  0x8000
    uint32_t avx512f                                                 : 1;
#define CPUID_FN00000007_X0_EBX_AVX512F                              0x10000
    uint32_t avx512dq                                                : 1;
#define CPUID_FN00000007_X0_EBX_AVX512DQ                             0x20000
    uint32_t rdseed                                                  : 1;
#define CPUID_FN00000007_X0_EBX_RDSEED                               0x40000
    uint32_t adx                                                     : 1;
#define CPUID_FN00000007_X0_EBX_ADX                                  0x80000
    uint32_t smap                                                    : 1;
#define CPUID_FN00000007_X0_EBX_SMAP                                 0x100000
    uint32_t avx512_ifma                                             : 1;
#define CPUID_FN00000007_X0_EBX_AVX512_IFMA                          0x200000
    uint32_t reserved_6                                              : 1;
    uint32_t clflushopt                                              : 1;
#define CPUID_FN00000007_X0_EBX_CLFLUSHOPT                           0x800000
    uint32_t clwb                                                    : 1;
#define CPUID_FN00000007_X0_EBX_CLWB                                 0x1000000
    uint32_t reserved_7                                              : 3;
    uint32_t avx512cd                                                : 1;
#define CPUID_FN00000007_X0_EBX_AVX512CD                             0x10000000
    uint32_t sha                                                     : 1;
#define CPUID_FN00000007_X0_EBX_SHA                                  0x20000000
    uint32_t avx512bw                                                : 1;
#define CPUID_FN00000007_X0_EBX_AVX512BW                             0x40000000
    uint32_t avx512vl                                                : 1;
#define CPUID_FN00000007_X0_EBX_AVX512VL                             0x80000000
  };

  uint32_t Flags;
} cpuid_fn00000007_x0_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t avx512_vbmi                                             : 1;
#define CPUID_FN00000007_X0_ECX_AVX512_VBMI                          0x02
    uint32_t umip                                                    : 1;
#define CPUID_FN00000007_X0_ECX_UMIP                                 0x04
    uint32_t pku                                                     : 1;
#define CPUID_FN00000007_X0_ECX_PKU                                  0x08
    uint32_t ospke                                                   : 1;
#define CPUID_FN00000007_X0_ECX_OSPKE                                0x10
    uint32_t reserved_2                                              : 1;
    uint32_t avx512_vbmi2                                            : 1;
#define CPUID_FN00000007_X0_ECX_AVX512_VBMI2                         0x40
    uint32_t cet_ss                                                  : 1;
#define CPUID_FN00000007_X0_ECX_CET_SS                               0x80
    uint32_t gfni                                                    : 1;
#define CPUID_FN00000007_X0_ECX_GFNI                                 0x100
    uint32_t vaes                                                    : 1;
#define CPUID_FN00000007_X0_ECX_VAES                                 0x200
    uint32_t vpcmulqdq                                               : 1;
#define CPUID_FN00000007_X0_ECX_VPCMULQDQ                            0x400
    uint32_t avx512_vnni                                             : 1;
#define CPUID_FN00000007_X0_ECX_AVX512_VNNI                          0x800
    uint32_t avx512_bitalg                                           : 1;
#define CPUID_FN00000007_X0_ECX_AVX512_BITALG                        0x1000
    uint32_t reserved_3                                              : 1;
    uint32_t avx512_vpopc_ntdq                                       : 1;
#define CPUID_FN00000007_X0_ECX_AVX512_VPOPC_NTDQ                    0x4000
    uint32_t reserved_4                                              : 1;
    uint32_t la57                                                    : 1;
#define CPUID_FN00000007_X0_ECX_LA57                                 0x10000
    uint32_t reserved_5                                              : 5;
    uint32_t rdpid                                                   : 1;
#define CPUID_FN00000007_X0_ECX_RDPID                                0x400000
    uint32_t reserved_6                                              : 1;
    uint32_t buslocktrap                                             : 1;
#define CPUID_FN00000007_X0_ECX_BUSLOCKTRAP                          0x1000000
    uint32_t reserved_7                                              : 2;
    uint32_t movdiri                                                 : 1;
#define CPUID_FN00000007_X0_ECX_MOVDIRI                              0x8000000
    uint32_t movdir64b                                               : 1;
#define CPUID_FN00000007_X0_ECX_MOVDIR64B                            0x10000000
    uint32_t reserved_8                                              : 3;
  };

  uint32_t Flags;
} cpuid_fn00000007_x0_ecx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 23;
    uint32_t avx512_fp16                                             : 1;
#define CPUID_FN00000007_X0_EDX_AVX512_FP16                          0x800000
    uint32_t reserved_2                                              : 4;
    uint32_t l1d_flush                                               : 1;
#define CPUID_FN00000007_X0_EDX_L1D_FLUSH                            0x10000000
    uint32_t reserved_3                                              : 3;
  };

  uint32_t Flags;
} cpuid_fn00000007_x0_edx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 4;
    uint32_t avx_vnni                                                : 1;
#define CPUID_FN00000007_X1_EAX_AVX_VNNI                             0x10
    uint32_t avx512_bf16                                             : 1;
#define CPUID_FN00000007_X1_EAX_AVX512_BF16                          0x20
    uint32_t reserved_2                                              : 11;
    uint32_t fred                                                    : 1;
#define CPUID_FN00000007_X1_EAX_FRED                                 0x20000
    uint32_t lkgs                                                    : 1;
#define CPUID_FN00000007_X1_EAX_LKGS                                 0x40000
    uint32_t reserved_3                                              : 4;
    uint32_t avx_ifma                                                : 1;
#define CPUID_FN00000007_X1_EAX_AVX_IFMA                             0x800000
    uint32_t reserved_4                                              : 8;
  };

  uint32_t Flags;
} cpuid_fn00000007_x1_eax;

typedef union {
  struct {
    uint32_t reserved_1                                              : 4;
    uint32_t avx_vnni_int8                                           : 1;
#define CPUID_FN00000007_X1_EDX_AVX_VNNI_INT8                        0x10
    uint32_t avx_ne_convert                                          : 1;
#define CPUID_FN00000007_X1_EDX_AVX_NE_CONVERT                       0x20
    uint32_t reserved_2                                              : 26;
  };

  uint32_t Flags;
} cpuid_fn00000007_x1_edx;

#define CPUID_FN00000007_SUBLEAF_X0                                  0x00000000
#define CPUID_FN00000007_SUBLEAF_X1                                  0x00000001
#define CPUID_FN00000008_0000000A                                    0x00000008
#define CPUID_FN0000000B                                             0x0000000B
typedef union {
  struct {
    uint32_t thread_mask_width                                       : 5;
#define CPUID_FN0000000B_X0_EAX_THREAD_MASK_WIDTH                    0x1F
    uint32_t reserved_1                                              : 27;
  };

  uint32_t Flags;
} cpuid_fn0000000b_x0_eax;

typedef union {
  struct {
    uint32_t num_log_proc                                            : 16;
#define CPUID_FN0000000B_X0_EBX_NUM_LOG_PROC                         0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn0000000b_x0_ebx;

typedef union {
  struct {
    uint32_t input_ecx                                               : 8;
#define CPUID_FN0000000B_X0_ECX_INPUT_ECX                            0xFF
    uint32_t hierarchy_level                                         : 8;
#define CPUID_FN0000000B_X0_ECX_HIERARCHY_LEVEL                      0xFF00
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn0000000b_x0_ecx;

typedef union {
  struct {
    uint32_t x2apic_id                                               : 32;
#define CPUID_FN0000000B_X0_EDX_X2APIC_ID                            0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000b_x0_edx;

typedef union {
  struct {
    uint32_t core_mask_width                                         : 5;
#define CPUID_FN0000000B_X1_EAX_CORE_MASK_WIDTH                      0x1F
    uint32_t reserved_1                                              : 27;
  };

  uint32_t Flags;
} cpuid_fn0000000b_x1_eax;

typedef union {
  struct {
    uint32_t num_log_cores                                           : 16;
#define CPUID_FN0000000B_X1_EBX_NUM_LOG_CORES                        0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn0000000b_x1_ebx;

typedef union {
  struct {
    uint32_t input_ecx                                               : 8;
#define CPUID_FN0000000B_X1_ECX_INPUT_ECX                            0xFF
    uint32_t hierarchy_level                                         : 8;
#define CPUID_FN0000000B_X1_ECX_HIERARCHY_LEVEL                      0xFF00
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn0000000b_x1_ecx;

typedef union {
  struct {
    uint32_t x2apic_id                                               : 32;
#define CPUID_FN0000000B_X1_EDX_X2APIC_ID                            0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000b_x1_edx;

#define CPUID_FN0000000B_SUBLEAF_X0                                  0x00000000
#define CPUID_FN0000000B_SUBLEAF_X1                                  0x00000001
#define CPUID_FN0000000C                                             0x0000000C
#define CPUID_FN0000000D                                             0x0000000D
typedef union {
  struct {
    uint32_t x_feature_supported_mask_31_0                           : 32;
#define CPUID_FN0000000D_X0_EAX_X_FEATURE_SUPPORTED_MASK_31_0        0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0_eax;

typedef union {
  struct {
    uint32_t x_feature_enabled_size_max                              : 32;
#define CPUID_FN0000000D_X0_EBX_X_FEATURE_ENABLED_SIZE_MAX           0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0_ebx;

typedef union {
  struct {
    uint32_t x_feature_supported_size_max                            : 32;
#define CPUID_FN0000000D_X0_ECX_X_FEATURE_SUPPORTED_SIZE_MAX         0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0_ecx;

typedef union {
  struct {
    uint32_t x_feature_supported_mask_63_32                          : 32;
#define CPUID_FN0000000D_X0_EDX_X_FEATURE_SUPPORTED_MASK_63_32       0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0_edx;

typedef union {
  struct {
    uint32_t xsaveopt                                                : 1;
#define CPUID_FN0000000D_X1_EAX_XSAVEOPT                             0x01
    uint32_t xsavec                                                  : 1;
#define CPUID_FN0000000D_X1_EAX_XSAVEC                               0x02
    uint32_t xgetbv                                                  : 1;
#define CPUID_FN0000000D_X1_EAX_XGETBV                               0x04
    uint32_t xsaves                                                  : 1;
#define CPUID_FN0000000D_X1_EAX_XSAVES                               0x08
    uint32_t reserved_1                                              : 28;
  };

  uint32_t Flags;
} cpuid_fn0000000d_x1_eax;

typedef union {
  struct {
    uint32_t reserved_1                                              : 11;
    uint32_t cet_u                                                   : 1;
#define CPUID_FN0000000D_X1_ECX_CET_U                                0x800
    uint32_t cet_s                                                   : 1;
#define CPUID_FN0000000D_X1_ECX_CET_S                                0x1000
    uint32_t reserved_2                                              : 19;
  };

  uint32_t Flags;
} cpuid_fn0000000d_x1_ecx;

typedef union {
  struct {
    uint32_t ymm_save_state_size                                     : 32;
#define CPUID_FN0000000D_X2_EAX_YMM_SAVE_STATE_SIZE                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x2_eax;

typedef union {
  struct {
    uint32_t ymm_save_state_offset                                   : 32;
#define CPUID_FN0000000D_X2_EBX_YMM_SAVE_STATE_OFFSET                0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x2_ebx;

typedef union {
  struct {
    uint32_t cet_user_size                                           : 32;
#define CPUID_FN0000000D_X0B_EAX_CET_USER_SIZE                       0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0b_eax;

typedef union {
  struct {
    uint32_t cet_user_offset                                         : 32;
#define CPUID_FN0000000D_X0B_EBX_CET_USER_OFFSET                     0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0b_ebx;

typedef union {
  struct {
    uint32_t u_s                                                     : 1;
#define CPUID_FN0000000D_X0B_ECX_U_S                                 0x01
    uint32_t reserved_1                                              : 31;
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0b_ecx;

typedef union {
  struct {
    uint32_t cet_supervisor_size                                     : 32;
#define CPUID_FN0000000D_X0C_EAX_CET_SUPERVISOR_SIZE                 0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0c_eax;

typedef union {
  struct {
    uint32_t cet_supervisor_offset                                   : 32;
#define CPUID_FN0000000D_X0C_EBX_CET_SUPERVISOR_OFFSET               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0c_ebx;

typedef union {
  struct {
    uint32_t u_s                                                     : 1;
#define CPUID_FN0000000D_X0C_ECX_U_S                                 0x01
    uint32_t reserved_1                                              : 31;
  };

  uint32_t Flags;
} cpuid_fn0000000d_x0c_ecx;

typedef union {
  struct {
    uint32_t lwp_save_state_size                                     : 32;
#define CPUID_FN0000000D_X3E_EAX_LWP_SAVE_STATE_SIZE                 0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x3e_eax;

typedef union {
  struct {
    uint32_t lwp_save_state_offset                                   : 32;
#define CPUID_FN0000000D_X3E_EBX_LWP_SAVE_STATE_OFFSET               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000d_x3e_ebx;

#define CPUID_FN0000000D_SUBLEAF_X0                                  0x00000000
#define CPUID_FN0000000D_SUBLEAF_X1                                  0x00000001
#define CPUID_FN0000000D_SUBLEAF_X2                                  0x00000002
#define CPUID_FN0000000D_SUBLEAF_X0B                                 0x0000000B
#define CPUID_FN0000000D_SUBLEAF_X0C                                 0x0000000C
#define CPUID_FN0000000D_SUBLEAF_X3E                                 0x0000003E
#define CPUID_FN0000000D_SUBLEAF_X5                                  0x00000005
#define CPUID_FN0000000D_SUBLEAF_X6                                  0x00000006
#define CPUID_FN0000000D_SUBLEAF_X7                                  0x00000007
#define CPUID_FN0000000D_SUBLEAF_X9                                  0x00000009
#define CPUID_FN0000000E                                             0x0000000E
#define CPUID_FN0000000F                                             0x0000000F
typedef union {
  struct {
    uint32_t max_rmid                                                : 32;
#define CPUID_FN0000000F_X0_EBX_MAX_RMID                             0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000f_x0_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t l3cache_mon                                             : 1;
#define CPUID_FN0000000F_X0_EDX_L3CACHE_MON                          0x02
    uint32_t reserved_2                                              : 30;
  };

  uint32_t Flags;
} cpuid_fn0000000f_x0_edx;

typedef union {
  struct {
    uint32_t counter_size                                            : 8;
#define CPUID_FN0000000F_X1_EAX_COUNTER_SIZE                         0xFF
    uint32_t overflow_bit                                            : 1;
#define CPUID_FN0000000F_X1_EAX_OVERFLOW_BIT                         0x100
    uint32_t reserved_1                                              : 23;
  };

  uint32_t Flags;
} cpuid_fn0000000f_x1_eax;

typedef union {
  struct {
    uint32_t scale_factor                                            : 32;
#define CPUID_FN0000000F_X1_EBX_SCALE_FACTOR                         0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000f_x1_ebx;

typedef union {
  struct {
    uint32_t max_rmid                                                : 32;
#define CPUID_FN0000000F_X1_ECX_MAX_RMID                             0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn0000000f_x1_ecx;

typedef union {
  struct {
    uint32_t l3cache_occ_mon                                         : 1;
#define CPUID_FN0000000F_X1_EDX_L3CACHE_OCC_MON                      0x01
    uint32_t l3cache_bw_mon_evt0                                     : 1;
#define CPUID_FN0000000F_X1_EDX_L3CACHE_BW_MON_EVT0                  0x02
    uint32_t l3cache_bw_mon_evt1                                     : 1;
#define CPUID_FN0000000F_X1_EDX_L3CACHE_BW_MON_EVT1                  0x04
    uint32_t reserved_1                                              : 29;
  };

  uint32_t Flags;
} cpuid_fn0000000f_x1_edx;

#define CPUID_FN0000000F_SUBLEAF_X0                                  0x00000000
#define CPUID_FN0000000F_SUBLEAF_X1                                  0x00000001
#define CPUID_FN00000010                                             0x00000010
typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t l3alloc                                                 : 1;
#define CPUID_FN00000010_X0_EDX_L3ALLOC                              0x02
    uint32_t reserved_2                                              : 30;
  };

  uint32_t Flags;
} cpuid_fn00000010_x0_edx;

typedef union {
  struct {
    uint32_t cbm_len                                                 : 5;
#define CPUID_FN00000010_X1_EAX_CBM_LEN                              0x1F
    uint32_t reserved_1                                              : 27;
  };

  uint32_t Flags;
} cpuid_fn00000010_x1_eax;

typedef union {
  struct {
    uint32_t l3share_alloc_mask                                      : 32;
#define CPUID_FN00000010_X1_EBX_L3SHARE_ALLOC_MASK                   0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn00000010_x1_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 2;
    uint32_t cdp                                                     : 1;
#define CPUID_FN00000010_X1_ECX_CDP                                  0x04
    uint32_t reserved_2                                              : 29;
  };

  uint32_t Flags;
} cpuid_fn00000010_x1_ecx;

typedef union {
  struct {
    uint32_t cos_max                                                 : 16;
#define CPUID_FN00000010_X1_EDX_COS_MAX                              0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn00000010_x1_edx;

#define CPUID_FN00000010_SUBLEAF_X0                                  0x00000000
#define CPUID_FN00000010_SUBLEAF_X1                                  0x00000001
#define CPUID_FN40000000_400000FF                                    0x40000000
#define CPUID_FN80000000                                             0x80000000
typedef union {
  struct {
    uint32_t l_func_ext                                              : 32;
#define CPUID_FN80000000_EAX_L_FUNC_EXT                              0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000000_eax;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
#define CPUID_FN80000000_EBX_VENDOR                                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000000_ebx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
#define CPUID_FN80000000_ECX_VENDOR                                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000000_ecx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
#define CPUID_FN80000000_EDX_VENDOR                                  0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000000_edx;

#define CPUID_FN80000001                                             0x80000001
typedef union {
  struct {
    uint32_t family_model_stepping                                   : 32;
#define CPUID_FN80000001_EAX_FAMILY_MODEL_STEPPING                   0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000001_eax;

typedef union {
  struct {
    uint32_t brand_id                                                : 16;
#define CPUID_FN80000001_EBX_BRAND_ID                                0xFFFF
    uint32_t reserved_1                                              : 12;
    uint32_t pkg_type                                                : 4;
#define CPUID_FN80000001_EBX_PKG_TYPE                                0xF0000000
  };

  uint32_t Flags;
} cpuid_fn80000001_ebx;

typedef union {
  struct {
    uint32_t lahf_sahf                                               : 1;
#define CPUID_FN80000001_ECX_LAHF_SAHF                               0x01
    uint32_t cmp_legacy                                              : 1;
#define CPUID_FN80000001_ECX_CMP_LEGACY                              0x02
    uint32_t svm                                                     : 1;
#define CPUID_FN80000001_ECX_SVM                                     0x04
    uint32_t ext_apic_space                                          : 1;
#define CPUID_FN80000001_ECX_EXT_APIC_SPACE                          0x08
    uint32_t alt_mov_cr8                                             : 1;
#define CPUID_FN80000001_ECX_ALT_MOV_CR8                             0x10
    uint32_t abm                                                     : 1;
#define CPUID_FN80000001_ECX_ABM                                     0x20
    uint32_t sse4a                                                   : 1;
#define CPUID_FN80000001_ECX_SSE4A                                   0x40
    uint32_t mis_align_sse                                           : 1;
#define CPUID_FN80000001_ECX_MIS_ALIGN_SSE                           0x80
    uint32_t field_3d_now_prefetch                                   : 1;
#define CPUID_FN80000001_ECX_FIELD_3D_NOW_PREFETCH                   0x100
    uint32_t osvw                                                    : 1;
#define CPUID_FN80000001_ECX_OSVW                                    0x200
    uint32_t ibs                                                     : 1;
#define CPUID_FN80000001_ECX_IBS                                     0x400
    uint32_t xop                                                     : 1;
#define CPUID_FN80000001_ECX_XOP                                     0x800
    uint32_t skinit                                                  : 1;
#define CPUID_FN80000001_ECX_SKINIT                                  0x1000
    uint32_t wdt                                                     : 1;
#define CPUID_FN80000001_ECX_WDT                                     0x2000
    uint32_t reserved_1                                              : 1;
    uint32_t lwp                                                     : 1;
#define CPUID_FN80000001_ECX_LWP                                     0x8000
    uint32_t fma4                                                    : 1;
#define CPUID_FN80000001_ECX_FMA4                                    0x10000
    uint32_t tce                                                     : 1;
#define CPUID_FN80000001_ECX_TCE                                     0x20000
    uint32_t reserved_2                                              : 3;
    uint32_t tbm                                                     : 1;
#define CPUID_FN80000001_ECX_TBM                                     0x200000
    uint32_t topology_extensions                                     : 1;
#define CPUID_FN80000001_ECX_TOPOLOGY_EXTENSIONS                     0x400000
    uint32_t perf_ctr_ext_core                                       : 1;
#define CPUID_FN80000001_ECX_PERF_CTR_EXT_CORE                       0x800000
    uint32_t perf_ctr_ext_nb                                         : 1;
#define CPUID_FN80000001_ECX_PERF_CTR_EXT_NB                         0x1000000
    uint32_t reserved_3                                              : 1;
    uint32_t data_bkpt_ext                                           : 1;
#define CPUID_FN80000001_ECX_DATA_BKPT_EXT                           0x4000000
    uint32_t perf_tsc                                                : 1;
#define CPUID_FN80000001_ECX_PERF_TSC                                0x8000000
    uint32_t perf_ctr_ext_llc                                        : 1;
#define CPUID_FN80000001_ECX_PERF_CTR_EXT_LLC                        0x10000000
    uint32_t monitorx                                                : 1;
#define CPUID_FN80000001_ECX_MONITORX                                0x20000000
    uint32_t addr_mask_ext                                           : 1;
#define CPUID_FN80000001_ECX_ADDR_MASK_EXT                           0x40000000
    uint32_t reserved_4                                              : 1;
  };

  uint32_t Flags;
} cpuid_fn80000001_ecx;

typedef union {
  struct {
    uint32_t fpu                                                     : 1;
#define CPUID_FN80000001_EDX_FPU                                     0x01
    uint32_t vme                                                     : 1;
#define CPUID_FN80000001_EDX_VME                                     0x02
    uint32_t de                                                      : 1;
#define CPUID_FN80000001_EDX_DE                                      0x04
    uint32_t pse                                                     : 1;
#define CPUID_FN80000001_EDX_PSE                                     0x08
    uint32_t tsc                                                     : 1;
#define CPUID_FN80000001_EDX_TSC                                     0x10
    uint32_t msr                                                     : 1;
#define CPUID_FN80000001_EDX_MSR                                     0x20
    uint32_t pae                                                     : 1;
#define CPUID_FN80000001_EDX_PAE                                     0x40
    uint32_t mce                                                     : 1;
#define CPUID_FN80000001_EDX_MCE                                     0x80
    uint32_t cmpxchg8b                                               : 1;
#define CPUID_FN80000001_EDX_CMPXCHG8B                               0x100
    uint32_t apic                                                    : 1;
#define CPUID_FN80000001_EDX_APIC                                    0x200
    uint32_t reserved_1                                              : 1;
    uint32_t sys_call_sys_ret                                        : 1;
#define CPUID_FN80000001_EDX_SYS_CALL_SYS_RET                        0x800
    uint32_t mtrr                                                    : 1;
#define CPUID_FN80000001_EDX_MTRR                                    0x1000
    uint32_t pge                                                     : 1;
#define CPUID_FN80000001_EDX_PGE                                     0x2000
    uint32_t mca                                                     : 1;
#define CPUID_FN80000001_EDX_MCA                                     0x4000
    uint32_t cmov                                                    : 1;
#define CPUID_FN80000001_EDX_CMOV                                    0x8000
    uint32_t pat                                                     : 1;
#define CPUID_FN80000001_EDX_PAT                                     0x10000
    uint32_t pse36                                                   : 1;
#define CPUID_FN80000001_EDX_PSE36                                   0x20000
    uint32_t reserved_2                                              : 2;
    uint32_t nx                                                      : 1;
#define CPUID_FN80000001_EDX_NX                                      0x100000
    uint32_t reserved_3                                              : 1;
    uint32_t mmx_ext                                                 : 1;
#define CPUID_FN80000001_EDX_MMX_EXT                                 0x400000
    uint32_t mmx                                                     : 1;
#define CPUID_FN80000001_EDX_MMX                                     0x800000
    uint32_t fxsr                                                    : 1;
#define CPUID_FN80000001_EDX_FXSR                                    0x1000000
    uint32_t ffxsr                                                   : 1;
#define CPUID_FN80000001_EDX_FFXSR                                   0x2000000
    uint32_t page1gb                                                 : 1;
#define CPUID_FN80000001_EDX_PAGE1GB                                 0x4000000
    uint32_t rdtscp                                                  : 1;
#define CPUID_FN80000001_EDX_RDTSCP                                  0x8000000
    uint32_t reserved_4                                              : 1;
    uint32_t lm                                                      : 1;
#define CPUID_FN80000001_EDX_LM                                      0x20000000
    uint32_t field_3d_now_ext                                        : 1;
#define CPUID_FN80000001_EDX_FIELD_3D_NOW_EXT                        0x40000000
    uint32_t field_3d_now                                            : 1;
#define CPUID_FN80000001_EDX_FIELD_3D_NOW                            0x80000000
  };

  uint32_t Flags;
} cpuid_fn80000001_edx;

#define CPUID_FN80000002_80000004                                    0x80000002
typedef union {
  struct {
    uint32_t proc_name                                               : 32;
#define CPUID_FN80000002_80000004_EAX_PROC_NAME                      0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000002_80000004_eax;

typedef union {
  struct {
    uint32_t proc_name                                               : 32;
#define CPUID_FN80000002_80000004_EBX_PROC_NAME                      0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000002_80000004_ebx;

typedef union {
  struct {
    uint32_t proc_name                                               : 32;
#define CPUID_FN80000002_80000004_ECX_PROC_NAME                      0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000002_80000004_ecx;

typedef union {
  struct {
    uint32_t proc_name                                               : 32;
#define CPUID_FN80000002_80000004_EDX_PROC_NAME                      0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000002_80000004_edx;

#define CPUID_FN80000005                                             0x80000005
typedef union {
  struct {
    uint32_t l1i_tlb2and4m_size                                      : 8;
#define CPUID_FN80000005_EAX_L1I_TLB2AND4M_SIZE                      0xFF
    uint32_t l1i_tlb2and4m_assoc                                     : 8;
#define CPUID_FN80000005_EAX_L1I_TLB2AND4M_ASSOC                     0xFF00
    uint32_t l1d_tlb2and4m_size                                      : 8;
#define CPUID_FN80000005_EAX_L1D_TLB2AND4M_SIZE                      0xFF0000
    uint32_t l1d_tlb2and4m_assoc                                     : 8;
#define CPUID_FN80000005_EAX_L1D_TLB2AND4M_ASSOC                     0xFF000000
  };

  uint32_t Flags;
} cpuid_fn80000005_eax;

typedef union {
  struct {
    uint32_t l1i_tlb4k_size                                          : 8;
#define CPUID_FN80000005_EBX_L1I_TLB4K_SIZE                          0xFF
    uint32_t l1i_tlb4k_assoc                                         : 8;
#define CPUID_FN80000005_EBX_L1I_TLB4K_ASSOC                         0xFF00
    uint32_t l1d_tlb4k_size                                          : 8;
#define CPUID_FN80000005_EBX_L1D_TLB4K_SIZE                          0xFF0000
    uint32_t l1d_tlb4k_assoc                                         : 8;
#define CPUID_FN80000005_EBX_L1D_TLB4K_ASSOC                         0xFF000000
  };

  uint32_t Flags;
} cpuid_fn80000005_ebx;

typedef union {
  struct {
    uint32_t l1dc_line_size                                          : 8;
#define CPUID_FN80000005_ECX_L1DC_LINE_SIZE                          0xFF
    uint32_t l1dc_lines_per_tag                                      : 8;
#define CPUID_FN80000005_ECX_L1DC_LINES_PER_TAG                      0xFF00
    uint32_t l1dc_assoc                                              : 8;
#define CPUID_FN80000005_ECX_L1DC_ASSOC                              0xFF0000
    uint32_t l1dc_size                                               : 8;
#define CPUID_FN80000005_ECX_L1DC_SIZE                               0xFF000000
  };

  uint32_t Flags;
} cpuid_fn80000005_ecx;

typedef union {
  struct {
    uint32_t l1ic_line_size                                          : 8;
#define CPUID_FN80000005_EDX_L1IC_LINE_SIZE                          0xFF
    uint32_t l1ic_lines_per_tag                                      : 8;
#define CPUID_FN80000005_EDX_L1IC_LINES_PER_TAG                      0xFF00
    uint32_t l1ic_assoc                                              : 8;
#define CPUID_FN80000005_EDX_L1IC_ASSOC                              0xFF0000
    uint32_t l1ic_size                                               : 8;
#define CPUID_FN80000005_EDX_L1IC_SIZE                               0xFF000000
  };

  uint32_t Flags;
} cpuid_fn80000005_edx;

#define CPUID_FN80000006                                             0x80000006
typedef union {
  struct {
    uint32_t l2i_tlb2and4m_size                                      : 12;
#define CPUID_FN80000006_EAX_L2I_TLB2AND4M_SIZE                      0xFFF
    uint32_t l2i_tlb2and4m_assoc                                     : 4;
#define CPUID_FN80000006_EAX_L2I_TLB2AND4M_ASSOC                     0xF000
    uint32_t l2d_tlb2and4m_size                                      : 12;
#define CPUID_FN80000006_EAX_L2D_TLB2AND4M_SIZE                      0xFFF0000
    uint32_t l2d_tlb2and4m_assoc                                     : 4;
#define CPUID_FN80000006_EAX_L2D_TLB2AND4M_ASSOC                     0xF0000000
  };

  uint32_t Flags;
} cpuid_fn80000006_eax;

typedef union {
  struct {
    uint32_t l2i_tlb4k_size                                          : 12;
#define CPUID_FN80000006_EBX_L2I_TLB4K_SIZE                          0xFFF
    uint32_t l2i_tlb4k_assoc                                         : 4;
#define CPUID_FN80000006_EBX_L2I_TLB4K_ASSOC                         0xF000
    uint32_t l2d_tlb4k_size                                          : 12;
#define CPUID_FN80000006_EBX_L2D_TLB4K_SIZE                          0xFFF0000
    uint32_t l2d_tlb4k_assoc                                         : 4;
#define CPUID_FN80000006_EBX_L2D_TLB4K_ASSOC                         0xF0000000
  };

  uint32_t Flags;
} cpuid_fn80000006_ebx;

typedef union {
  struct {
    uint32_t l2line_size                                             : 8;
#define CPUID_FN80000006_ECX_L2LINE_SIZE                             0xFF
    uint32_t l2lines_per_tag                                         : 4;
#define CPUID_FN80000006_ECX_L2LINES_PER_TAG                         0xF00
    uint32_t l2assoc                                                 : 4;
#define CPUID_FN80000006_ECX_L2ASSOC                                 0xF000
    uint32_t l2size                                                  : 16;
#define CPUID_FN80000006_ECX_L2SIZE                                  0xFFFF0000
  };

  uint32_t Flags;
} cpuid_fn80000006_ecx;

typedef union {
  struct {
    uint32_t l3line_size                                             : 8;
#define CPUID_FN80000006_EDX_L3LINE_SIZE                             0xFF
    uint32_t l3lines_per_tag                                         : 4;
#define CPUID_FN80000006_EDX_L3LINES_PER_TAG                         0xF00
    uint32_t l3assoc                                                 : 4;
#define CPUID_FN80000006_EDX_L3ASSOC                                 0xF000
    uint32_t reserved_1                                              : 2;
    uint32_t l3size                                                  : 14;
#define CPUID_FN80000006_EDX_L3SIZE                                  0xFFFC0000
  };

  uint32_t Flags;
} cpuid_fn80000006_edx;

#define CPUID_FN80000007                                             0x80000007
typedef union {
  struct {
    uint32_t mca_overflow_recov                                      : 1;
#define CPUID_FN80000007_EBX_MCA_OVERFLOW_RECOV                      0x01
    uint32_t succor                                                  : 1;
#define CPUID_FN80000007_EBX_SUCCOR                                  0x02
    uint32_t hwa                                                     : 1;
#define CPUID_FN80000007_EBX_HWA                                     0x04
    uint32_t scalable_mca                                            : 1;
#define CPUID_FN80000007_EBX_SCALABLE_MCA                            0x08
    uint32_t reserved_1                                              : 11;
    uint32_t mca_query_msr                                           : 1;
#define CPUID_FN80000007_EBX_MCA_QUERY_MSR                           0x8000
    uint32_t reserved_2                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000007_ebx;

typedef union {
  struct {
    uint32_t cpu_pwr_sample_time_ratio                               : 32;
#define CPUID_FN80000007_ECX_CPU_PWR_SAMPLE_TIME_RATIO               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000007_ecx;

typedef union {
  struct {
    uint32_t ts                                                      : 1;
#define CPUID_FN80000007_EDX_TS                                      0x01
    uint32_t fid                                                     : 1;
#define CPUID_FN80000007_EDX_FID                                     0x02
    uint32_t vid                                                     : 1;
#define CPUID_FN80000007_EDX_VID                                     0x04
    uint32_t ttp                                                     : 1;
#define CPUID_FN80000007_EDX_TTP                                     0x08
    uint32_t tm                                                      : 1;
#define CPUID_FN80000007_EDX_TM                                      0x10
    uint32_t reserved_1                                              : 1;
    uint32_t field_100m_hz_steps                                     : 1;
#define CPUID_FN80000007_EDX_FIELD_100M_HZ_STEPS                     0x40
    uint32_t hw_pstate                                               : 1;
#define CPUID_FN80000007_EDX_HW_PSTATE                               0x80
    uint32_t tsc_invariant                                           : 1;
#define CPUID_FN80000007_EDX_TSC_INVARIANT                           0x100
    uint32_t cpb                                                     : 1;
#define CPUID_FN80000007_EDX_CPB                                     0x200
    uint32_t eff_freq_ro                                             : 1;
#define CPUID_FN80000007_EDX_EFF_FREQ_RO                             0x400
    uint32_t proc_feedback_interface                                 : 1;
#define CPUID_FN80000007_EDX_PROC_FEEDBACK_INTERFACE                 0x800
    uint32_t proc_power_reporting                                    : 1;
#define CPUID_FN80000007_EDX_PROC_POWER_REPORTING                    0x1000
    uint32_t reserved_2                                              : 3;
    uint32_t cppc_perf_priority                                      : 1;
#define CPUID_FN80000007_EDX_CPPC_PERF_PRIORITY                      0x10000
    uint32_t reserved_3                                              : 15;
  };

  uint32_t Flags;
} cpuid_fn80000007_edx;

#define CPUID_FN80000008                                             0x80000008
typedef union {
  struct {
    uint32_t phys_addr_size                                          : 8;
#define CPUID_FN80000008_EAX_PHYS_ADDR_SIZE                          0xFF
    uint32_t lin_addr_size                                           : 8;
#define CPUID_FN80000008_EAX_LIN_ADDR_SIZE                           0xFF00
    uint32_t guest_phys_addr_size                                    : 8;
#define CPUID_FN80000008_EAX_GUEST_PHYS_ADDR_SIZE                    0xFF0000
    uint32_t reserved_1                                              : 8;
  };

  uint32_t Flags;
} cpuid_fn80000008_eax;

typedef union {
  struct {
    uint32_t clzero                                                  : 1;
#define CPUID_FN80000008_EBX_CLZERO                                  0x01
    uint32_t inst_ret_cnt_msr                                        : 1;
#define CPUID_FN80000008_EBX_INST_RET_CNT_MSR                        0x02
    uint32_t rstr_fp_err_ptrs                                        : 1;
#define CPUID_FN80000008_EBX_RSTR_FP_ERR_PTRS                        0x04
    uint32_t invlpgb                                                 : 1;
#define CPUID_FN80000008_EBX_INVLPGB                                 0x08
    uint32_t rdpru                                                   : 1;
#define CPUID_FN80000008_EBX_RDPRU                                   0x10
    uint32_t reserved_1                                              : 1;
    uint32_t be                                                      : 1;
#define CPUID_FN80000008_EBX_BE                                      0x40
    uint32_t reserved_2                                              : 1;
    uint32_t mcommit                                                 : 1;
#define CPUID_FN80000008_EBX_MCOMMIT                                 0x100
    uint32_t wbnoinvd                                                : 1;
#define CPUID_FN80000008_EBX_WBNOINVD                                0x200
    uint32_t reserved_3                                              : 2;
    uint32_t ibpb                                                    : 1;
#define CPUID_FN80000008_EBX_IBPB                                    0x1000
    uint32_t int_wbinvd                                              : 1;
#define CPUID_FN80000008_EBX_INT_WBINVD                              0x2000
    uint32_t ibrs                                                    : 1;
#define CPUID_FN80000008_EBX_IBRS                                    0x4000
    uint32_t stibp                                                   : 1;
#define CPUID_FN80000008_EBX_STIBP                                   0x8000
    uint32_t ibrs_always_on                                          : 1;
#define CPUID_FN80000008_EBX_IBRS_ALWAYS_ON                          0x10000
    uint32_t stibp_always_on                                         : 1;
#define CPUID_FN80000008_EBX_STIBP_ALWAYS_ON                         0x20000
    uint32_t ibrs_preferred                                          : 1;
#define CPUID_FN80000008_EBX_IBRS_PREFERRED                          0x40000
    uint32_t ibrs_same_mode                                          : 1;
#define CPUID_FN80000008_EBX_IBRS_SAME_MODE                          0x80000
    uint32_t efer_lmsle_unsupported                                  : 1;
#define CPUID_FN80000008_EBX_EFER_LMSLE_UNSUPPORTED                  0x100000
    uint32_t invlpg_bnested_pages                                    : 1;
#define CPUID_FN80000008_EBX_INVLPG_BNESTED_PAGES                    0x200000
    uint32_t reserved_4                                              : 2;
    uint32_t ssbd                                                    : 1;
#define CPUID_FN80000008_EBX_SSBD                                    0x1000000
    uint32_t ssbd_virt_spec_ctrl                                     : 1;
#define CPUID_FN80000008_EBX_SSBD_VIRT_SPEC_CTRL                     0x2000000
    uint32_t ssbd_not_required                                       : 1;
#define CPUID_FN80000008_EBX_SSBD_NOT_REQUIRED                       0x4000000
    uint32_t cppc                                                    : 1;
#define CPUID_FN80000008_EBX_CPPC                                    0x8000000
    uint32_t psfd                                                    : 1;
#define CPUID_FN80000008_EBX_PSFD                                    0x10000000
    uint32_t btc_no                                                  : 1;
#define CPUID_FN80000008_EBX_BTC_NO                                  0x20000000
    uint32_t ibpb_ret                                                : 1;
#define CPUID_FN80000008_EBX_IBPB_RET                                0x40000000
    uint32_t reserved_5                                              : 1;
  };

  uint32_t Flags;
} cpuid_fn80000008_ebx;

typedef union {
  struct {
    uint32_t nc                                                      : 8;
#define CPUID_FN80000008_ECX_NC                                      0xFF
    uint32_t reserved_1                                              : 4;
    uint32_t apic_id_size                                            : 4;
#define CPUID_FN80000008_ECX_APIC_ID_SIZE                            0xF000
    uint32_t perf_tsc_size                                           : 2;
#define CPUID_FN80000008_ECX_PERF_TSC_SIZE                           0x30000
    uint32_t reserved_2                                              : 14;
  };

  uint32_t Flags;
} cpuid_fn80000008_ecx;

typedef union {
  struct {
    uint32_t invlpgb_count_max                                       : 16;
#define CPUID_FN80000008_EDX_INVLPGB_COUNT_MAX                       0xFFFF
    uint32_t max_rdpru_id                                            : 16;
#define CPUID_FN80000008_EDX_MAX_RDPRU_ID                            0xFFFF0000
  };

  uint32_t Flags;
} cpuid_fn80000008_edx;

#define CPUID_FN80000009                                             0x80000009
#define CPUID_FN8000000A                                             0x8000000A
typedef union {
  struct {
    uint32_t svm_rev                                                 : 8;
#define CPUID_FN8000000A_EAX_SVM_REV                                 0xFF
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} cpuid_fn8000000a_eax;

typedef union {
  struct {
    uint32_t nasid                                                   : 32;
#define CPUID_FN8000000A_EBX_NASID                                   0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn8000000a_ebx;

typedef union {
  struct {
    uint32_t gaat                                                    : 1;
#define CPUID_FN8000000A_ECX_GAAT                                    0x01
    uint32_t pw                                                      : 1;
#define CPUID_FN8000000A_ECX_PW                                      0x02
    uint32_t vpw                                                     : 1;
#define CPUID_FN8000000A_ECX_VPW                                     0x04
    uint32_t guest_pmc_filtering                                     : 1;
#define CPUID_FN8000000A_ECX_GUEST_PMC_FILTERING                     0x08
    uint32_t pml                                                     : 1;
#define CPUID_FN8000000A_ECX_PML                                     0x10
    uint32_t enhanced_tlbi                                           : 1;
#define CPUID_FN8000000A_ECX_ENHANCED_TLBI                           0x20
    uint32_t x2avic_ext                                              : 1;
#define CPUID_FN8000000A_ECX_X2AVIC_EXT                              0x40
    uint32_t reserved_1                                              : 25;
  };

  uint32_t Flags;
} cpuid_fn8000000a_ecx;

typedef union {
  struct {
    uint32_t np                                                      : 1;
#define CPUID_FN8000000A_EDX_NP                                      0x01
    uint32_t lbr_virt                                                : 1;
#define CPUID_FN8000000A_EDX_LBR_VIRT                                0x02
    uint32_t svml                                                    : 1;
#define CPUID_FN8000000A_EDX_SVML                                    0x04
    uint32_t nrips                                                   : 1;
#define CPUID_FN8000000A_EDX_NRIPS                                   0x08
    uint32_t tsc_rate_msr                                            : 1;
#define CPUID_FN8000000A_EDX_TSC_RATE_MSR                            0x10
    uint32_t vmcb_clean                                              : 1;
#define CPUID_FN8000000A_EDX_VMCB_CLEAN                              0x20
    uint32_t flush_by_asid                                           : 1;
#define CPUID_FN8000000A_EDX_FLUSH_BY_ASID                           0x40
    uint32_t decode_assists                                          : 1;
#define CPUID_FN8000000A_EDX_DECODE_ASSISTS                          0x80
    uint32_t pmc_virt                                                : 1;
#define CPUID_FN8000000A_EDX_PMC_VIRT                                0x100
    uint32_t reserved_1                                              : 1;
    uint32_t pause_filter                                            : 1;
#define CPUID_FN8000000A_EDX_PAUSE_FILTER                            0x400
    uint32_t reserved_2                                              : 1;
    uint32_t pause_filter_threshold                                  : 1;
#define CPUID_FN8000000A_EDX_PAUSE_FILTER_THRESHOLD                  0x1000
    uint32_t avic                                                    : 1;
#define CPUID_FN8000000A_EDX_AVIC                                    0x2000
    uint32_t reserved_3                                              : 1;
    uint32_t vmsav_evirt                                             : 1;
#define CPUID_FN8000000A_EDX_VMSAV_EVIRT                             0x8000
    uint32_t vgif                                                    : 1;
#define CPUID_FN8000000A_EDX_VGIF                                    0x10000
    uint32_t gmet                                                    : 1;
#define CPUID_FN8000000A_EDX_GMET                                    0x20000
    uint32_t x2avic                                                  : 1;
#define CPUID_FN8000000A_EDX_X2AVIC                                  0x40000
    uint32_t sss_check                                               : 1;
#define CPUID_FN8000000A_EDX_SSS_CHECK                               0x80000
    uint32_t spec_ctrl                                               : 1;
#define CPUID_FN8000000A_EDX_SPEC_CTRL                               0x100000
    uint32_t rogpt                                                   : 1;
#define CPUID_FN8000000A_EDX_ROGPT                                   0x200000
    uint32_t reserved_4                                              : 1;
    uint32_t host_mce_override                                       : 1;
#define CPUID_FN8000000A_EDX_HOST_MCE_OVERRIDE                       0x800000
    uint32_t tlbi_ctl                                                : 1;
#define CPUID_FN8000000A_EDX_TLBI_CTL                                0x1000000
    uint32_t vnmi                                                    : 1;
#define CPUID_FN8000000A_EDX_VNMI                                    0x2000000
    uint32_t ibs_virt                                                : 1;
#define CPUID_FN8000000A_EDX_IBS_VIRT                                0x4000000
    uint32_t ext_lvt_avic_access_chg                                 : 1;
#define CPUID_FN8000000A_EDX_EXT_LVT_AVIC_ACCESS_CHG                 0x8000000
    uint32_t nested_virt_vmcb_addr_chk                               : 1;
#define CPUID_FN8000000A_EDX_NESTED_VIRT_VMCB_ADDR_CHK               0x10000000
    uint32_t bus_lock_threshold                                      : 1;
#define CPUID_FN8000000A_EDX_BUS_LOCK_THRESHOLD                      0x20000000
    uint32_t idle_hlt_intercept                                      : 1;
#define CPUID_FN8000000A_EDX_IDLE_HLT_INTERCEPT                      0x40000000
    uint32_t reserved_5                                              : 1;
  };

  uint32_t Flags;
} cpuid_fn8000000a_edx;

#define CPUID_FN8000000B_80000018                                    0x8000000B
#define CPUID_FN80000019                                             0x80000019
typedef union {
  struct {
    uint32_t l1i_tlb1g_size                                          : 12;
#define CPUID_FN80000019_EAX_L1I_TLB1G_SIZE                          0xFFF
    uint32_t l1i_tlb1g_assoc                                         : 4;
#define CPUID_FN80000019_EAX_L1I_TLB1G_ASSOC                         0xF000
    uint32_t l1d_tlb1g_size                                          : 12;
#define CPUID_FN80000019_EAX_L1D_TLB1G_SIZE                          0xFFF0000
    uint32_t l1d_tlb1g_assoc                                         : 4;
#define CPUID_FN80000019_EAX_L1D_TLB1G_ASSOC                         0xF0000000
  };

  uint32_t Flags;
} cpuid_fn80000019_eax;

typedef union {
  struct {
    uint32_t l2i_tlb1g_size                                          : 12;
#define CPUID_FN80000019_EBX_L2I_TLB1G_SIZE                          0xFFF
    uint32_t l2i_tlb1g_assoc                                         : 4;
#define CPUID_FN80000019_EBX_L2I_TLB1G_ASSOC                         0xF000
    uint32_t l2d_tlb1g_size                                          : 12;
#define CPUID_FN80000019_EBX_L2D_TLB1G_SIZE                          0xFFF0000
    uint32_t l2d_tlb1g_assoc                                         : 4;
#define CPUID_FN80000019_EBX_L2D_TLB1G_ASSOC                         0xF0000000
  };

  uint32_t Flags;
} cpuid_fn80000019_ebx;

#define CPUID_FN8000001A                                             0x8000001A
typedef union {
  struct {
    uint32_t fp128                                                   : 1;
#define CPUID_FN8000001A_EAX_FP128                                   0x01
    uint32_t movu                                                    : 1;
#define CPUID_FN8000001A_EAX_MOVU                                    0x02
    uint32_t fp256                                                   : 1;
#define CPUID_FN8000001A_EAX_FP256                                   0x04
    uint32_t fp512                                                   : 1;
#define CPUID_FN8000001A_EAX_FP512                                   0x08
    uint32_t reserved_1                                              : 28;
  };

  uint32_t Flags;
} cpuid_fn8000001a_eax;

#define CPUID_FN8000001B                                             0x8000001B
typedef union {
  struct {
    uint32_t ibsffv                                                  : 1;
#define CPUID_FN8000001B_EAX_IBSFFV                                  0x01
    uint32_t fetch_sam                                               : 1;
#define CPUID_FN8000001B_EAX_FETCH_SAM                               0x02
    uint32_t op_sam                                                  : 1;
#define CPUID_FN8000001B_EAX_OP_SAM                                  0x04
    uint32_t rd_wr_op_cnt                                            : 1;
#define CPUID_FN8000001B_EAX_RD_WR_OP_CNT                            0x08
    uint32_t op_cnt                                                  : 1;
#define CPUID_FN8000001B_EAX_OP_CNT                                  0x10
    uint32_t brn_trgt                                                : 1;
#define CPUID_FN8000001B_EAX_BRN_TRGT                                0x20
    uint32_t op_cnt_ext                                              : 1;
#define CPUID_FN8000001B_EAX_OP_CNT_EXT                              0x40
    uint32_t rip_invalid_chk                                         : 1;
#define CPUID_FN8000001B_EAX_RIP_INVALID_CHK                         0x80
    uint32_t op_brn_fuse                                             : 1;
#define CPUID_FN8000001B_EAX_OP_BRN_FUSE                             0x100
    uint32_t ibs_fetch_ctl_extd                                      : 1;
#define CPUID_FN8000001B_EAX_IBS_FETCH_CTL_EXTD                      0x200
    uint32_t reserved_1                                              : 1;
    uint32_t ibs_l3miss_filtering                                    : 1;
#define CPUID_FN8000001B_EAX_IBS_L3MISS_FILTERING                    0x800
    uint32_t ibs_load_latency_filtering                              : 1;
#define CPUID_FN8000001B_EAX_IBS_LOAD_LATENCY_FILTERING              0x1000
    uint32_t ibs_dis                                                 : 1;
#define CPUID_FN8000001B_EAX_IBS_DIS                                 0x2000
    uint32_t ibs_fetch_latency_filtering                             : 1;
#define CPUID_FN8000001B_EAX_IBS_FETCH_LATENCY_FILTERING             0x4000
    uint32_t ibs_addr_bit63filtering                                 : 1;
#define CPUID_FN8000001B_EAX_IBS_ADDR_BIT63FILTERING                 0x8000
    uint32_t ibs_strm_st_and_rmt_socket                              : 1;
#define CPUID_FN8000001B_EAX_IBS_STRM_ST_AND_RMT_SOCKET              0x10000
    uint32_t ibs_buffer_v1                                           : 1;
#define CPUID_FN8000001B_EAX_IBS_BUFFER_V1                           0x20000
    uint32_t ibs_mem_profiler_v1                                     : 1;
#define CPUID_FN8000001B_EAX_IBS_MEM_PROFILER_V1                     0x40000
    uint32_t ibs_updtd_dtlb_stats                                    : 1;
#define CPUID_FN8000001B_EAX_IBS_UPDTD_DTLB_STATS                    0x80000
    uint32_t reserved_2                                              : 12;
  };

  uint32_t Flags;
} cpuid_fn8000001b_eax;

#define CPUID_FN8000001C                                             0x8000001C
typedef union {
  struct {
    uint32_t lwp_avail                                               : 1;
#define CPUID_FN8000001C_EAX_LWP_AVAIL                               0x01
    uint32_t lwp_val                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_VAL                                 0x02
    uint32_t lwp_ire                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_IRE                                 0x04
    uint32_t lwp_bre                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_BRE                                 0x08
    uint32_t lwp_dme                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_DME                                 0x10
    uint32_t lwp_cnh                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_CNH                                 0x20
    uint32_t lwp_rnh                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_RNH                                 0x40
    uint32_t reserved_1                                              : 22;
    uint32_t lwp_cont                                                : 1;
#define CPUID_FN8000001C_EAX_LWP_CONT                                0x20000000
    uint32_t lwp_ptsc                                                : 1;
#define CPUID_FN8000001C_EAX_LWP_PTSC                                0x40000000
    uint32_t lwp_int                                                 : 1;
#define CPUID_FN8000001C_EAX_LWP_INT                                 0x80000000
  };

  uint32_t Flags;
} cpuid_fn8000001c_eax;

typedef union {
  struct {
    uint32_t lwp_cb_size                                             : 8;
#define CPUID_FN8000001C_EBX_LWP_CB_SIZE                             0xFF
    uint32_t lwp_event_size                                          : 8;
#define CPUID_FN8000001C_EBX_LWP_EVENT_SIZE                          0xFF00
    uint32_t lwp_max_events                                          : 8;
#define CPUID_FN8000001C_EBX_LWP_MAX_EVENTS                          0xFF0000
    uint32_t lwp_event_offset                                        : 8;
#define CPUID_FN8000001C_EBX_LWP_EVENT_OFFSET                        0xFF000000
  };

  uint32_t Flags;
} cpuid_fn8000001c_ebx;

typedef union {
  struct {
    uint32_t lwp_latency_max                                         : 5;
#define CPUID_FN8000001C_ECX_LWP_LATENCY_MAX                         0x1F
    uint32_t lwp_data_address                                        : 1;
#define CPUID_FN8000001C_ECX_LWP_DATA_ADDRESS                        0x20
    uint32_t lwp_latency_rnd                                         : 3;
#define CPUID_FN8000001C_ECX_LWP_LATENCY_RND                         0x1C0
    uint32_t lwp_version                                             : 7;
#define CPUID_FN8000001C_ECX_LWP_VERSION                             0xFE00
    uint32_t lwp_min_buffer_size                                     : 8;
#define CPUID_FN8000001C_ECX_LWP_MIN_BUFFER_SIZE                     0xFF0000
    uint32_t reserved_1                                              : 4;
    uint32_t lwp_branch_prediction                                   : 1;
#define CPUID_FN8000001C_ECX_LWP_BRANCH_PREDICTION                   0x10000000
    uint32_t lwp_ip_filtering                                        : 1;
#define CPUID_FN8000001C_ECX_LWP_IP_FILTERING                        0x20000000
    uint32_t lwp_cache_levels                                        : 1;
#define CPUID_FN8000001C_ECX_LWP_CACHE_LEVELS                        0x40000000
    uint32_t lwp_cache_latency                                       : 1;
#define CPUID_FN8000001C_ECX_LWP_CACHE_LATENCY                       0x80000000
  };

  uint32_t Flags;
} cpuid_fn8000001c_ecx;

typedef union {
  struct {
    uint32_t lwp_avail                                               : 1;
#define CPUID_FN8000001C_EDX_LWP_AVAIL                               0x01
    uint32_t lwp_val                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_VAL                                 0x02
    uint32_t lwp_ire                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_IRE                                 0x04
    uint32_t lwp_bre                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_BRE                                 0x08
    uint32_t lwp_dme                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_DME                                 0x10
    uint32_t lwp_cnh                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_CNH                                 0x20
    uint32_t lwp_rnh                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_RNH                                 0x40
    uint32_t reserved_1                                              : 22;
    uint32_t lwp_cont                                                : 1;
#define CPUID_FN8000001C_EDX_LWP_CONT                                0x20000000
    uint32_t lwp_ptsc                                                : 1;
#define CPUID_FN8000001C_EDX_LWP_PTSC                                0x40000000
    uint32_t lwp_int                                                 : 1;
#define CPUID_FN8000001C_EDX_LWP_INT                                 0x80000000
  };

  uint32_t Flags;
} cpuid_fn8000001c_edx;

#define CPUID_FN8000001D                                             0x8000001D
typedef union {
  struct {
    uint32_t cache_type                                              : 5;
#define CPUID_FN8000001D_XN_EAX_CACHE_TYPE                           0x1F
    uint32_t cache_level                                             : 3;
#define CPUID_FN8000001D_XN_EAX_CACHE_LEVEL                          0xE0
    uint32_t self_initialization                                     : 1;
#define CPUID_FN8000001D_XN_EAX_SELF_INITIALIZATION                  0x100
    uint32_t fully_associative                                       : 1;
#define CPUID_FN8000001D_XN_EAX_FULLY_ASSOCIATIVE                    0x200
    uint32_t reserved_1                                              : 4;
    uint32_t num_sharing_cache                                       : 12;
#define CPUID_FN8000001D_XN_EAX_NUM_SHARING_CACHE                    0x3FFC000
    uint32_t reserved_2                                              : 6;
  };

  uint32_t Flags;
} cpuid_fn8000001d_xn_eax;

typedef union {
  struct {
    uint32_t cache_line_size                                         : 12;
#define CPUID_FN8000001D_XN_EBX_CACHE_LINE_SIZE                      0xFFF
    uint32_t cache_phys_partitions                                   : 10;
#define CPUID_FN8000001D_XN_EBX_CACHE_PHYS_PARTITIONS                0x3FF000
    uint32_t cache_num_ways                                          : 10;
#define CPUID_FN8000001D_XN_EBX_CACHE_NUM_WAYS                       0xFFC00000
  };

  uint32_t Flags;
} cpuid_fn8000001d_xn_ebx;

typedef union {
  struct {
    uint32_t cache_num_sets                                          : 32;
#define CPUID_FN8000001D_XN_ECX_CACHE_NUM_SETS                       0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn8000001d_xn_ecx;

typedef union {
  struct {
    uint32_t wbinvd                                                  : 1;
#define CPUID_FN8000001D_XN_EDX_WBINVD                               0x01
    uint32_t cache_inclusive                                         : 1;
#define CPUID_FN8000001D_XN_EDX_CACHE_INCLUSIVE                      0x02
    uint32_t reserved_1                                              : 30;
  };

  uint32_t Flags;
} cpuid_fn8000001d_xn_edx;

#define CPUID_FN8000001E                                             0x8000001E
typedef union {
  struct {
    uint32_t extended_apic_id                                        : 32;
#define CPUID_FN8000001E_EAX_EXTENDED_APIC_ID                        0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn8000001e_eax;

typedef union {
  struct {
    uint32_t compute_unit_id                                         : 8;
#define CPUID_FN8000001E_EBX_COMPUTE_UNIT_ID                         0xFF
    uint32_t threads_per_compute_unit                                : 8;
#define CPUID_FN8000001E_EBX_THREADS_PER_COMPUTE_UNIT                0xFF00
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn8000001e_ebx;

typedef union {
  struct {
    uint32_t node_id                                                 : 8;
#define CPUID_FN8000001E_ECX_NODE_ID                                 0xFF
    uint32_t nodes_per_processor                                     : 3;
#define CPUID_FN8000001E_ECX_NODES_PER_PROCESSOR                     0x700
    uint32_t reserved_1                                              : 21;
  };

  uint32_t Flags;
} cpuid_fn8000001e_ecx;

#define CPUID_FN8000001F                                             0x8000001F
typedef union {
  struct {
    uint32_t sme                                                     : 1;
#define CPUID_FN8000001F_EAX_SME                                     0x01
    uint32_t sev                                                     : 1;
#define CPUID_FN8000001F_EAX_SEV                                     0x02
    uint32_t page_flush_msr                                          : 1;
#define CPUID_FN8000001F_EAX_PAGE_FLUSH_MSR                          0x04
    uint32_t sev_es                                                  : 1;
#define CPUID_FN8000001F_EAX_SEV_ES                                  0x08
    uint32_t sev_snp                                                 : 1;
#define CPUID_FN8000001F_EAX_SEV_SNP                                 0x10
    uint32_t vmpl                                                    : 1;
#define CPUID_FN8000001F_EAX_VMPL                                    0x20
    uint32_t rmpquery                                                : 1;
#define CPUID_FN8000001F_EAX_RMPQUERY                                0x40
    uint32_t vmpl_sss                                                : 1;
#define CPUID_FN8000001F_EAX_VMPL_SSS                                0x80
    uint32_t secure_tsc                                              : 1;
#define CPUID_FN8000001F_EAX_SECURE_TSC                              0x100
    uint32_t tsc_aux_virtualization                                  : 1;
#define CPUID_FN8000001F_EAX_TSC_AUX_VIRTUALIZATION                  0x200
    uint32_t hw_enf_cache_coh                                        : 1;
#define CPUID_FN8000001F_EAX_HW_ENF_CACHE_COH                        0x400
    uint32_t field_64bit_host                                        : 1;
#define CPUID_FN8000001F_EAX_FIELD_64BIT_HOST                        0x800
    uint32_t restricted_injection                                    : 1;
#define CPUID_FN8000001F_EAX_RESTRICTED_INJECTION                    0x1000
    uint32_t alternate_injection                                     : 1;
#define CPUID_FN8000001F_EAX_ALTERNATE_INJECTION                     0x2000
    uint32_t debug_virt                                              : 1;
#define CPUID_FN8000001F_EAX_DEBUG_VIRT                              0x4000
    uint32_t prevent_host_ibs                                        : 1;
#define CPUID_FN8000001F_EAX_PREVENT_HOST_IBS                        0x8000
    uint32_t vte                                                     : 1;
#define CPUID_FN8000001F_EAX_VTE                                     0x10000
    uint32_t vmgexit_parameter                                       : 1;
#define CPUID_FN8000001F_EAX_VMGEXIT_PARAMETER                       0x20000
    uint32_t virtual_tom_msr                                         : 1;
#define CPUID_FN8000001F_EAX_VIRTUAL_TOM_MSR                         0x40000
    uint32_t ibs_virt_guest_ctl                                      : 1;
#define CPUID_FN8000001F_EAX_IBS_VIRT_GUEST_CTL                      0x80000
    uint32_t pmc_virt_guest_ctl                                      : 1;
#define CPUID_FN8000001F_EAX_PMC_VIRT_GUEST_CTL                      0x100000
    uint32_t rmpread                                                 : 1;
#define CPUID_FN8000001F_EAX_RMPREAD                                 0x200000
    uint32_t guest_intercept_ctl                                     : 1;
#define CPUID_FN8000001F_EAX_GUEST_INTERCEPT_CTL                     0x400000
    uint32_t segmented_rmp                                           : 1;
#define CPUID_FN8000001F_EAX_SEGMENTED_RMP                           0x800000
    uint32_t vmsa_reg_prot                                           : 1;
#define CPUID_FN8000001F_EAX_VMSA_REG_PROT                           0x1000000
    uint32_t smt_protection                                          : 1;
#define CPUID_FN8000001F_EAX_SMT_PROTECTION                          0x2000000
    uint32_t secure_avic                                             : 1;
#define CPUID_FN8000001F_EAX_SECURE_AVIC                             0x4000000
    uint32_t allowed_sev_features                                    : 1;
#define CPUID_FN8000001F_EAX_ALLOWED_SEV_FEATURES                    0x8000000
    uint32_t svsm_comm_page_msr                                      : 1;
#define CPUID_FN8000001F_EAX_SVSM_COMM_PAGE_MSR                      0x10000000
    uint32_t nested_virt_snp_msr                                     : 1;
#define CPUID_FN8000001F_EAX_NESTED_VIRT_SNP_MSR                     0x20000000
    uint32_t hv_in_use_wr_allowed                                    : 1;
#define CPUID_FN8000001F_EAX_HV_IN_USE_WR_ALLOWED                    0x40000000
    uint32_t ibpb_on_entry                                           : 1;
#define CPUID_FN8000001F_EAX_IBPB_ON_ENTRY                           0x80000000
  };

  uint32_t Flags;
} cpuid_fn8000001f_eax;

typedef union {
  struct {
    uint32_t cbit_position                                           : 6;
#define CPUID_FN8000001F_EBX_CBIT_POSITION                           0x3F
    uint32_t phys_addr_reduction                                     : 6;
#define CPUID_FN8000001F_EBX_PHYS_ADDR_REDUCTION                     0xFC0
    uint32_t num_vmpl                                                : 4;
#define CPUID_FN8000001F_EBX_NUM_VMPL                                0xF000
    uint32_t reserved_1                                              : 15;
    uint32_t coherency_sfw_no                                        : 1;
#define CPUID_FN8000001F_EBX_COHERENCY_SFW_NO                        0x80000000
  };

  uint32_t Flags;
} cpuid_fn8000001f_ebx;

typedef union {
  struct {
    uint32_t num_encrypted_guests                                    : 32;
#define CPUID_FN8000001F_ECX_NUM_ENCRYPTED_GUESTS                    0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn8000001f_ecx;

typedef union {
  struct {
    uint32_t min_sev_no_es_asid                                      : 32;
#define CPUID_FN8000001F_EDX_MIN_SEV_NO_ES_ASID                      0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn8000001f_edx;

#define CPUID_FN80000020                                             0x80000020
typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t l3mbe                                                   : 1;
#define CPUID_FN80000020_X0_EBX_L3MBE                                0x02
    uint32_t l3smbe                                                  : 1;
#define CPUID_FN80000020_X0_EBX_L3SMBE                               0x04
    uint32_t bmec                                                    : 1;
#define CPUID_FN80000020_X0_EBX_BMEC                                 0x08
    uint32_t l3rr                                                    : 1;
#define CPUID_FN80000020_X0_EBX_L3RR                                 0x10
    uint32_t abmc                                                    : 1;
#define CPUID_FN80000020_X0_EBX_ABMC                                 0x20
    uint32_t sdciae                                                  : 1;
#define CPUID_FN80000020_X0_EBX_SDCIAE                               0x40
    uint32_t glbe                                                    : 1;
#define CPUID_FN80000020_X0_EBX_GLBE                                 0x80
    uint32_t glsbe                                                   : 1;
#define CPUID_FN80000020_X0_EBX_GLSBE                                0x100
    uint32_t plza                                                    : 1;
#define CPUID_FN80000020_X0_EBX_PLZA                                 0x200
    uint32_t reserved_2                                              : 22;
  };

  uint32_t Flags;
} cpuid_fn80000020_x0_ebx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
#define CPUID_FN80000020_X1_EAX_BW_LEN                               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x1_eax;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
#define CPUID_FN80000020_X1_EDX_COS_MAX                              0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x1_edx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
#define CPUID_FN80000020_X2_EAX_BW_LEN                               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x2_eax;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
#define CPUID_FN80000020_X2_EDX_COS_MAX                              0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x2_edx;

typedef union {
  struct {
    uint32_t evt_num                                                 : 8;
#define CPUID_FN80000020_X3_EBX_EVT_NUM                              0xFF
    uint32_t reserved_1                                              : 24;
  };

  uint32_t Flags;
} cpuid_fn80000020_x3_ebx;

typedef union {
  struct {
    uint32_t l3cache_lcl_bw_fill_mon                                 : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_LCL_BW_FILL_MON              0x01
    uint32_t l3cache_rmt_bw_fill_mon                                 : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_RMT_BW_FILL_MON              0x02
    uint32_t l3cache_lcl_bw_nt_wr_mon                                : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_LCL_BW_NT_WR_MON             0x04
    uint32_t l3cache_rmt_bw_nt_wr_mon                                : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_RMT_BW_NT_WR_MON             0x08
    uint32_t l3cache_lcl_slow_bw_f_ill_mon                           : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_LCL_SLOW_BW_F_ILL_MON        0x10
    uint32_t l3cache_rmt_slow_bw_f_ill_mon                           : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_RMT_SLOW_BW_F_ILL_MON        0x20
    uint32_t l3cache_vic_mon                                         : 1;
#define CPUID_FN80000020_X3_ECX_L3CACHE_VIC_MON                      0x40
    uint32_t reserved_1                                              : 25;
  };

  uint32_t Flags;
} cpuid_fn80000020_x3_ecx;

typedef union {
  struct {
    uint32_t counter_size                                            : 8;
#define CPUID_FN80000020_X5_EAX_COUNTER_SIZE                         0xFF
    uint32_t overflow_bit                                            : 1;
#define CPUID_FN80000020_X5_EAX_OVERFLOW_BIT                         0x100
    uint32_t reserved_1                                              : 23;
  };

  uint32_t Flags;
} cpuid_fn80000020_x5_eax;

typedef union {
  struct {
    uint32_t max_abmc                                                : 16;
#define CPUID_FN80000020_X5_EBX_MAX_ABMC                             0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000020_x5_ebx;

typedef union {
  struct {
    uint32_t select_cos                                              : 1;
#define CPUID_FN80000020_X5_ECX_SELECT_COS                           0x01
    uint32_t reserved_1                                              : 31;
  };

  uint32_t Flags;
} cpuid_fn80000020_x5_ecx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
#define CPUID_FN80000020_X7_EAX_BW_LEN                               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x7_eax;

typedef union {
  struct {
    uint32_t bw_mult                                                 : 16;
#define CPUID_FN80000020_X7_EBX_BW_MULT                              0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000020_x7_ebx;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
#define CPUID_FN80000020_X7_EDX_COS_MAX                              0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x7_edx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
#define CPUID_FN80000020_X8_EAX_BW_LEN                               0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x8_eax;

typedef union {
  struct {
    uint32_t bw_mult                                                 : 16;
#define CPUID_FN80000020_X8_EBX_BW_MULT                              0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000020_x8_ebx;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
#define CPUID_FN80000020_X8_EDX_COS_MAX                              0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000020_x8_edx;

#define CPUID_FN80000020_SUBLEAF_X0                                  0x00000000
#define CPUID_FN80000020_SUBLEAF_X1                                  0x00000001
#define CPUID_FN80000020_SUBLEAF_X2                                  0x00000002
#define CPUID_FN80000020_SUBLEAF_X3                                  0x00000003
#define CPUID_FN80000020_SUBLEAF_X5                                  0x00000005
#define CPUID_FN80000020_SUBLEAF_X7                                  0x00000007
#define CPUID_FN80000020_SUBLEAF_X8                                  0x00000008
#define CPUID_FN80000021                                             0x80000021
typedef union {
  struct {
    uint32_t no_nested_data_bp                                       : 1;
#define CPUID_FN80000021_EAX_NO_NESTED_DATA_BP                       0x01
    uint32_t fs_gs_base_write_not_serializing                        : 1;
#define CPUID_FN80000021_EAX_FS_GS_BASE_WRITE_NOT_SERIALIZING        0x02
    uint32_t l_fence_always_serializing                              : 1;
#define CPUID_FN80000021_EAX_L_FENCE_ALWAYS_SERIALIZING              0x04
    uint32_t smm_pg_cfg_lock                                         : 1;
#define CPUID_FN80000021_EAX_SMM_PG_CFG_LOCK                         0x08
    uint32_t reserved_1                                              : 1;
    uint32_t verw_clear                                              : 1;
#define CPUID_FN80000021_EAX_VERW_CLEAR                              0x20
    uint32_t null_select_clears_base                                 : 1;
#define CPUID_FN80000021_EAX_NULL_SELECT_CLEARS_BASE                 0x40
    uint32_t upper_address_ignore                                    : 1;
#define CPUID_FN80000021_EAX_UPPER_ADDRESS_IGNORE                    0x80
    uint32_t automatic_ibrs                                          : 1;
#define CPUID_FN80000021_EAX_AUTOMATIC_IBRS                          0x100
    uint32_t no_smm_ctl_msr                                          : 1;
#define CPUID_FN80000021_EAX_NO_SMM_CTL_MSR                          0x200
    uint32_t fast_short_rep_stosb                                    : 1;
#define CPUID_FN80000021_EAX_FAST_SHORT_REP_STOSB                    0x400
    uint32_t fast_short_repe_cmpsb                                   : 1;
#define CPUID_FN80000021_EAX_FAST_SHORT_REPE_CMPSB                   0x800
    uint32_t precise_retire_pmc2manual                               : 1;
#define CPUID_FN80000021_EAX_PRECISE_RETIRE_PMC2MANUAL               0x1000
    uint32_t prefetch_ctl_msr                                        : 1;
#define CPUID_FN80000021_EAX_PREFETCH_CTL_MSR                        0x2000
    uint32_t l2tlb_size_x32                                          : 1;
#define CPUID_FN80000021_EAX_L2TLB_SIZE_X32                          0x4000
    uint32_t amd_ermsb                                               : 1;
#define CPUID_FN80000021_EAX_AMD_ERMSB                               0x8000
    uint32_t opcode0f017reclaim                                      : 1;
#define CPUID_FN80000021_EAX_OPCODE0F017RECLAIM                      0x10000
    uint32_t cpuid_user_dis                                          : 1;
#define CPUID_FN80000021_EAX_CPUID_USER_DIS                          0x20000
    uint32_t epsf                                                    : 1;
#define CPUID_FN80000021_EAX_EPSF                                    0x40000
    uint32_t fast_rep_scasb                                          : 1;
#define CPUID_FN80000021_EAX_FAST_REP_SCASB                          0x80000
    uint32_t prefetchi                                               : 1;
#define CPUID_FN80000021_EAX_PREFETCHI                               0x100000
    uint32_t fp512_downgrade                                         : 1;
#define CPUID_FN80000021_EAX_FP512_DOWNGRADE                         0x200000
    uint32_t reserved_2                                              : 1;
    uint32_t avx512_bmm                                              : 1;
#define CPUID_FN80000021_EAX_AVX512_BMM                              0x800000
    uint32_t eraps                                                   : 1;
#define CPUID_FN80000021_EAX_ERAPS                                   0x1000000
    uint32_t reserved_3                                              : 2;
    uint32_t sbpb                                                    : 1;
#define CPUID_FN80000021_EAX_SBPB                                    0x8000000
    uint32_t ibpb_brtype                                             : 1;
#define CPUID_FN80000021_EAX_IBPB_BRTYPE                             0x10000000
    uint32_t srso_no                                                 : 1;
#define CPUID_FN80000021_EAX_SRSO_NO                                 0x20000000
    uint32_t srso_user_kernel_no                                     : 1;
#define CPUID_FN80000021_EAX_SRSO_USER_KERNEL_NO                     0x40000000
    uint32_t srso_msr_fix                                            : 1;
#define CPUID_FN80000021_EAX_SRSO_MSR_FIX                            0x80000000
  };

  uint32_t Flags;
} cpuid_fn80000021_eax;

typedef union {
  struct {
    uint32_t microcode_patch_size                                    : 16;
#define CPUID_FN80000021_EBX_MICROCODE_PATCH_SIZE                    0xFFFF
    uint32_t rap_size                                                : 8;
#define CPUID_FN80000021_EBX_RAP_SIZE                                0xFF0000
    uint32_t reserved_1                                              : 8;
  };

  uint32_t Flags;
} cpuid_fn80000021_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t tsa_sq_no                                               : 1;
#define CPUID_FN80000021_ECX_TSA_SQ_NO                               0x02
    uint32_t tsa_l1_no                                               : 1;
#define CPUID_FN80000021_ECX_TSA_L1_NO                               0x04
    uint32_t reserved_2                                              : 1;
    uint32_t asp_patch_auth                                          : 1;
#define CPUID_FN80000021_ECX_ASP_PATCH_AUTH                          0x10
    uint32_t sfs_patch_load                                          : 1;
#define CPUID_FN80000021_ECX_SFS_PATCH_LOAD                          0x20
    uint32_t reserved_3                                              : 2;
    uint32_t btb_ctx_isolation                                       : 1;
#define CPUID_FN80000021_ECX_BTB_CTX_ISOLATION                       0x100
    uint32_t reserved_4                                              : 1;
    uint32_t same_fp_width_reporting                                 : 1;
#define CPUID_FN80000021_ECX_SAME_FP_WIDTH_REPORTING                 0x400
    uint32_t reserved_5                                              : 21;
  };

  uint32_t Flags;
} cpuid_fn80000021_ecx;

#define CPUID_FN80000022                                             0x80000022
typedef union {
  struct {
    uint32_t perf_mon_v2                                             : 1;
#define CPUID_FN80000022_EAX_PERF_MON_V2                             0x01
    uint32_t lbr_stack                                               : 1;
#define CPUID_FN80000022_EAX_LBR_STACK                               0x02
    uint32_t lbr_and_pmc_freeze                                      : 1;
#define CPUID_FN80000022_EAX_LBR_AND_PMC_FREEZE                      0x04
    uint32_t reserved_1                                              : 29;
  };

  uint32_t Flags;
} cpuid_fn80000022_eax;

typedef union {
  struct {
    uint32_t num_perf_ctr_core                                       : 4;
#define CPUID_FN80000022_EBX_NUM_PERF_CTR_CORE                       0x0F
    uint32_t lbr_stack_size                                          : 6;
#define CPUID_FN80000022_EBX_LBR_STACK_SIZE                          0x3F0
    uint32_t num_perf_ctr_nb                                         : 6;
#define CPUID_FN80000022_EBX_NUM_PERF_CTR_NB                         0xFC00
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000022_ebx;

#define CPUID_FN80000023                                             0x80000023
typedef union {
  struct {
    uint32_t mem_hmk                                                 : 1;
#define CPUID_FN80000023_EAX_MEM_HMK                                 0x01
    uint32_t reserved_1                                              : 31;
  };

  uint32_t Flags;
} cpuid_fn80000023_eax;

typedef union {
  struct {
    uint32_t max_mem_hmk_encr_key_id                                 : 16;
#define CPUID_FN80000023_EBX_MAX_MEM_HMK_ENCR_KEY_ID                 0xFFFF
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000023_ebx;

#define CPUID_FN80000024                                             0x80000024
#define CPUID_FN80000025                                             0x80000025
typedef union {
  struct {
    uint32_t min_rmp_seg_size                                        : 6;
#define CPUID_FN80000025_EAX_MIN_RMP_SEG_SIZE                        0x3F
    uint32_t max_rmp_seg_size                                        : 6;
#define CPUID_FN80000025_EAX_MAX_RMP_SEG_SIZE                        0xFC0
    uint32_t reserved_1                                              : 20;
  };

  uint32_t Flags;
} cpuid_fn80000025_eax;

typedef union {
  struct {
    uint32_t num_cached_segments                                     : 10;
#define CPUID_FN80000025_EBX_NUM_CACHED_SEGMENTS                     0x3FF
    uint32_t num_seg_reduction                                       : 1;
#define CPUID_FN80000025_EBX_NUM_SEG_REDUCTION                       0x400
    uint32_t reserved_1                                              : 21;
  };

  uint32_t Flags;
} cpuid_fn80000025_ebx;

typedef union {
  struct {
    uint32_t rmp_opt                                                 : 1;
#define CPUID_FN80000025_EDX_RMP_OPT                                 0x01
    uint32_t enh_smt_protection                                      : 1;
#define CPUID_FN80000025_EDX_ENH_SMT_PROTECTION                      0x02
    uint32_t rmp_dirty                                               : 1;
#define CPUID_FN80000025_EDX_RMP_DIRTY                               0x04
    uint32_t reserved_1                                              : 29;
  };

  uint32_t Flags;
} cpuid_fn80000025_edx;

#define CPUID_FN80000026                                             0x80000026
typedef union {
  struct {
    uint32_t mask_width                                              : 5;
#define CPUID_FN80000026_XN_EAX_MASK_WIDTH                           0x1F
    uint32_t reserved_1                                              : 24;
    uint32_t efficiency_ranking_available                            : 1;
#define CPUID_FN80000026_XN_EAX_EFFICIENCY_RANKING_AVAILABLE         0x20000000
    uint32_t heterogeneous_cores                                     : 1;
#define CPUID_FN80000026_XN_EAX_HETEROGENEOUS_CORES                  0x40000000
    uint32_t asymmetric_topology                                     : 1;
#define CPUID_FN80000026_XN_EAX_ASYMMETRIC_TOPOLOGY                  0x80000000
  };

  uint32_t Flags;
} cpuid_fn80000026_xn_eax;

typedef union {
  struct {
    uint32_t num_log_proc                                            : 16;
#define CPUID_FN80000026_XN_EBX_NUM_LOG_PROC                         0xFFFF
    uint32_t pwr_efficiency_ranking                                  : 8;
#define CPUID_FN80000026_XN_EBX_PWR_EFFICIENCY_RANKING               0xFF0000
    uint32_t native_model_id                                         : 4;
#define CPUID_FN80000026_XN_EBX_NATIVE_MODEL_ID                      0xF000000
    uint32_t core_type                                               : 4;
#define CPUID_FN80000026_XN_EBX_CORE_TYPE                            0xF0000000
  };

  uint32_t Flags;
} cpuid_fn80000026_xn_ebx;

typedef union {
  struct {
    uint32_t input_ecx                                               : 8;
#define CPUID_FN80000026_XN_ECX_INPUT_ECX                            0xFF
    uint32_t level_type                                              : 8;
#define CPUID_FN80000026_XN_ECX_LEVEL_TYPE                           0xFF00
    uint32_t reserved_1                                              : 16;
  };

  uint32_t Flags;
} cpuid_fn80000026_xn_ecx;

typedef union {
  struct {
    uint32_t extended_apic_id                                        : 32;
#define CPUID_FN80000026_XN_EDX_EXTENDED_APIC_ID                     0xFFFFFFFF
  };

  uint32_t Flags;
} cpuid_fn80000026_xn_edx;

/**
 * @}
 */

/**
 * @defgroup msrs \
 *           Model-Specific Registers defined by the AMD64 Architecture Programmer's Manual Volume 2, Appendix A
 * @{
 */
#define MSR_TSC                                                      0x00000010
typedef union {
  struct {
    uint64_t tsc                                                     : 64;
#define MSR_TSC_TSC                                                  0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_tsc_register;

#define MSR_APIC_BASE                                                0x0000001B
typedef union {
  struct {
    uint64_t reserved_1                                              : 8;
    uint64_t bsc                                                     : 1;
#define MSR_APIC_BASE_BSC                                            0x100
    uint64_t reserved_2                                              : 1;
    uint64_t extd                                                    : 1;
#define MSR_APIC_BASE_EXTD                                           0x400
    uint64_t ae                                                      : 1;
#define MSR_APIC_BASE_AE                                             0x800
    uint64_t aba                                                     : 40;
#define MSR_APIC_BASE_ABA                                            0xFFFFFFFFFF000
    uint64_t reserved_3                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 8;
        uint32_t bsc                                                 : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t extd                                                : 1;
        uint32_t ae                                                  : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_apic_base_register;

#define MSR_SPEC_CTRL                                                0x00000048
typedef union {
  struct {
    uint64_t ibrs                                                    : 1;
#define MSR_SPEC_CTRL_IBRS                                           0x01
    uint64_t stibp                                                   : 1;
#define MSR_SPEC_CTRL_STIBP                                          0x02
    uint64_t ssbd                                                    : 1;
#define MSR_SPEC_CTRL_SSBD                                           0x04
    uint64_t reserved_1                                              : 4;
    uint64_t psfd                                                    : 1;
#define MSR_SPEC_CTRL_PSFD                                           0x80
    uint64_t reserved_2                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t ibrs                                                : 1;
        uint32_t stibp                                               : 1;
        uint32_t ssbd                                                : 1;
        uint32_t reserved_1                                          : 4;
        uint32_t psfd                                                : 1;
        uint32_t reserved_2                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_spec_ctrl_register;

#define MSR_PRED_CMD                                                 0x00000049
typedef union {
  struct {
    uint64_t ibpb                                                    : 1;
#define MSR_PRED_CMD_IBPB                                            0x01
    uint64_t reserved_1                                              : 6;
    uint64_t sbpb                                                    : 1;
#define MSR_PRED_CMD_SBPB                                            0x80
    uint64_t reserved_2                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t ibpb                                                : 1;
        uint32_t reserved_1                                          : 6;
        uint32_t sbpb                                                : 1;
        uint32_t reserved_2                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pred_cmd_register;

#define MSR_MPERF                                                    0x000000E7
typedef union {
  struct {
    uint64_t mperf                                                   : 64;
#define MSR_MPERF_MPERF                                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mperf_register;

#define MSR_APERF                                                    0x000000E8
typedef union {
  struct {
    uint64_t aperf                                                   : 64;
#define MSR_APERF_APERF                                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_aperf_register;

#define MSR_MTRRCAP                                                  0x000000FE
typedef union {
  struct {
    uint64_t vcnt                                                    : 8;
#define MSR_MTRRCAP_VCNT                                             0xFF
    uint64_t fix                                                     : 1;
#define MSR_MTRRCAP_FIX                                              0x100
    uint64_t reserved_1                                              : 1;
    uint64_t wc                                                      : 1;
#define MSR_MTRRCAP_WC                                               0x400
    uint64_t reserved_2                                              : 53;
  };

  struct {
    union {
      struct {
        uint32_t vcnt                                                : 8;
        uint32_t fix                                                 : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t wc                                                  : 1;
        uint32_t reserved_2                                          : 21;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrcap_register;

#define MSR_FLUSH_CMD                                                0x0000010B
typedef union {
  struct {
    uint64_t l1d_flush                                               : 1;
#define MSR_FLUSH_CMD_L1D_FLUSH                                      0x01
    uint64_t reserved_1                                              : 63;
  };

  struct {
    union {
      struct {
        uint32_t l1d_flush                                           : 1;
        uint32_t reserved_1                                          : 31;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_flush_cmd_register;

#define MSR_SYSENTER_CS                                              0x00000174
typedef union {
  struct {
    uint64_t cs                                                      : 16;
#define MSR_SYSENTER_CS_CS                                           0xFFFF
    uint64_t reserved_1                                              : 48;
  };

  struct {
    union {
      struct {
        uint32_t cs                                                  : 16;
        uint32_t reserved_1                                          : 16;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_sysenter_cs_register;

#define MSR_SYSENTER_ESP                                             0x00000175
typedef union {
  struct {
    uint64_t esp                                                     : 64;
#define MSR_SYSENTER_ESP_ESP                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_sysenter_esp_register;

#define MSR_SYSENTER_EIP                                             0x00000176
typedef union {
  struct {
    uint64_t eip                                                     : 64;
#define MSR_SYSENTER_EIP_EIP                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_sysenter_eip_register;

#define MSR_MCG_CAP                                                  0x00000179
typedef union {
  struct {
    uint64_t bank_cnt                                                : 8;
#define MSR_MCG_CAP_BANK_CNT                                         0xFF
    uint64_t ctlp                                                    : 1;
#define MSR_MCG_CAP_CTLP                                             0x100
    uint64_t reserved_1                                              : 55;
  };

  struct {
    union {
      struct {
        uint32_t bank_cnt                                            : 8;
        uint32_t ctlp                                                : 1;
        uint32_t reserved_1                                          : 23;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mcg_cap_register;

#define MSR_MCG_STATUS                                               0x0000017A
typedef union {
  struct {
    uint64_t ripv                                                    : 1;
#define MSR_MCG_STATUS_RIPV                                          0x01
    uint64_t eipv                                                    : 1;
#define MSR_MCG_STATUS_EIPV                                          0x02
    uint64_t mcip                                                    : 1;
#define MSR_MCG_STATUS_MCIP                                          0x04
    uint64_t reserved_1                                              : 61;
  };

  struct {
    union {
      struct {
        uint32_t ripv                                                : 1;
        uint32_t eipv                                                : 1;
        uint32_t mcip                                                : 1;
        uint32_t reserved_1                                          : 29;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mcg_status_register;

#define MSR_MCG_CTL                                                  0x0000017B
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MCG_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mcg_ctl_register;

#define MSR_FRED_RSP0                                                0x000001CC
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_RSP0_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_rsp0_register;

#define MSR_FRED_RSP1                                                0x000001CD
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_RSP1_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_rsp1_register;

#define MSR_FRED_RSP2                                                0x000001CE
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_RSP2_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_rsp2_register;

#define MSR_FRED_RSP3                                                0x000001CF
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_RSP3_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_rsp3_register;

#define MSR_FRED_STKLVLS                                             0x000001D0
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_STKLVLS_VALUE                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_stklvls_register;

#define MSR_FRED_SSP1                                                0x000001D1
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_SSP1_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_ssp1_register;

#define MSR_FRED_SSP2                                                0x000001D2
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_SSP2_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_ssp2_register;

#define MSR_FRED_SSP3                                                0x000001D3
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_SSP3_VALUE                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_ssp3_register;

#define MSR_FRED_CONFIG                                              0x000001D4
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FRED_CONFIG_VALUE                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fred_config_register;

#define MSR_DEBUGCTL                                                 0x000001D9
typedef union {
  struct {
    uint64_t lbr                                                     : 1;
#define MSR_DEBUGCTL_LBR                                             0x01
    uint64_t btf                                                     : 1;
#define MSR_DEBUGCTL_BTF                                             0x02
    uint64_t blckdb                                                  : 1;
#define MSR_DEBUGCTL_BLCKDB                                          0x04
    uint64_t reserved_1                                              : 8;
    uint64_t flbri                                                   : 1;
#define MSR_DEBUGCTL_FLBRI                                           0x800
    uint64_t fpmci                                                   : 1;
#define MSR_DEBUGCTL_FPMCI                                           0x1000
    uint64_t reserved_2                                              : 51;
  };

  struct {
    union {
      struct {
        uint32_t lbr                                                 : 1;
        uint32_t btf                                                 : 1;
        uint32_t blckdb                                              : 1;
        uint32_t reserved_1                                          : 8;
        uint32_t flbri                                               : 1;
        uint32_t fpmci                                               : 1;
        uint32_t reserved_2                                          : 19;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_debugctl_register;

#define MSR_LASTBRANCHFROMIP                                         0x000001DB
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_LASTBRANCHFROMIP_VALUE                                   0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastbranchfromip_register;

#define MSR_LASTBRANCHTOIP                                           0x000001DC
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_LASTBRANCHTOIP_VALUE                                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastbranchtoip_register;

#define MSR_LASTINTFROMIP                                            0x000001DD
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_LASTINTFROMIP_VALUE                                      0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastintfromip_register;

#define MSR_LASTINTTOIP                                              0x000001DE
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_LASTINTTOIP_VALUE                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastinttoip_register;

#define MSR_MTRRPHYSBASE0                                            0x00000200
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE0_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE0_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase0_register;

#define MSR_MTRRPHYSMASK0                                            0x00000201
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK0_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK0_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask0_register;

#define MSR_MTRRPHYSBASE1                                            0x00000202
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE1_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE1_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase1_register;

#define MSR_MTRRPHYSMASK1                                            0x00000203
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK1_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK1_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask1_register;

#define MSR_MTRRPHYSBASE2                                            0x00000204
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE2_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE2_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase2_register;

#define MSR_MTRRPHYSMASK2                                            0x00000205
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK2_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK2_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask2_register;

#define MSR_MTRRPHYSBASE3                                            0x00000206
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE3_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE3_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase3_register;

#define MSR_MTRRPHYSMASK3                                            0x00000207
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK3_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK3_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask3_register;

#define MSR_MTRRPHYSBASE4                                            0x00000208
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE4_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE4_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase4_register;

#define MSR_MTRRPHYSMASK4                                            0x00000209
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK4_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK4_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask4_register;

#define MSR_MTRRPHYSBASE5                                            0x0000020A
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE5_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE5_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase5_register;

#define MSR_MTRRPHYSMASK5                                            0x0000020B
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK5_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK5_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask5_register;

#define MSR_MTRRPHYSBASE6                                            0x0000020C
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE6_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE6_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase6_register;

#define MSR_MTRRPHYSMASK6                                            0x0000020D
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK6_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK6_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask6_register;

#define MSR_MTRRPHYSBASE7                                            0x0000020E
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRPHYSBASE7_TYPE                                       0xFF
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
#define MSR_MTRRPHYSBASE7_PHYS_BASE                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysbase7_register;

#define MSR_MTRRPHYSMASK7                                            0x0000020F
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_MTRRPHYSMASK7_V                                          0x800
    uint64_t phys_mask                                               : 40;
#define MSR_MTRRPHYSMASK7_PHYS_MASK                                  0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrphysmask7_register;

#define MSR_MTRRFIX64K_00000                                         0x00000250
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE0                                   0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE1                                   0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE2                                   0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE3                                   0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE4                                   0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE5                                   0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE6                                   0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX64K_00000_TYPE7                                   0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix64k_00000_register;

#define MSR_MTRRFIX16K_80000                                         0x00000258
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE0                                   0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE1                                   0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE2                                   0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE3                                   0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE4                                   0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE5                                   0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE6                                   0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX16K_80000_TYPE7                                   0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix16k_80000_register;

#define MSR_MTRRFIX16K_A0000                                         0x00000259
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE0                                   0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE1                                   0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE2                                   0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE3                                   0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE4                                   0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE5                                   0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE6                                   0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX16K_A0000_TYPE7                                   0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix16k_a0000_register;

#define MSR_MTRRFIX4K_C0000                                          0x00000268
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_C0000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_c0000_register;

#define MSR_MTRRFIX4K_C8000                                          0x00000269
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_C8000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_c8000_register;

#define MSR_MTRRFIX4K_D0000                                          0x0000026A
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_D0000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_d0000_register;

#define MSR_MTRRFIX4K_D8000                                          0x0000026B
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_D8000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_d8000_register;

#define MSR_MTRRFIX4K_E0000                                          0x0000026C
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_E0000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_e0000_register;

#define MSR_MTRRFIX4K_E8000                                          0x0000026D
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_E8000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_e8000_register;

#define MSR_MTRRFIX4K_F0000                                          0x0000026E
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_F0000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_f0000_register;

#define MSR_MTRRFIX4K_F8000                                          0x0000026F
typedef union {
  struct {
    uint64_t type0                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE0                                    0xFF
    uint64_t type1                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE1                                    0xFF00
    uint64_t type2                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE2                                    0xFF0000
    uint64_t type3                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE3                                    0xFF000000
    uint64_t type4                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE4                                    0xFF00000000
    uint64_t type5                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE5                                    0xFF0000000000
    uint64_t type6                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE6                                    0xFF000000000000
    uint64_t type7                                                   : 8;
#define MSR_MTRRFIX4K_F8000_TYPE7                                    0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrfix4k_f8000_register;

#define MSR_PAT                                                      0x00000277
typedef union {
  struct {
    uint64_t pa0                                                     : 8;
#define MSR_PAT_PA0                                                  0xFF
    uint64_t pa1                                                     : 8;
#define MSR_PAT_PA1                                                  0xFF00
    uint64_t pa2                                                     : 8;
#define MSR_PAT_PA2                                                  0xFF0000
    uint64_t pa3                                                     : 8;
#define MSR_PAT_PA3                                                  0xFF000000
    uint64_t pa4                                                     : 8;
#define MSR_PAT_PA4                                                  0xFF00000000
    uint64_t pa5                                                     : 8;
#define MSR_PAT_PA5                                                  0xFF0000000000
    uint64_t pa6                                                     : 8;
#define MSR_PAT_PA6                                                  0xFF000000000000
    uint64_t pa7                                                     : 8;
#define MSR_PAT_PA7                                                  0xFF00000000000000
  };

  struct {
    union {
      struct {
        uint32_t pa0                                                 : 8;
        uint32_t pa1                                                 : 8;
        uint32_t pa2                                                 : 8;
        uint32_t pa3                                                 : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t pa4                                                 : 8;
        uint32_t pa5                                                 : 8;
        uint32_t pa6                                                 : 8;
        uint32_t pa7                                                 : 8;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pat_register;

#define MSR_MTRRDEFTYPE                                              0x000002FF
typedef union {
  struct {
    uint64_t type                                                    : 8;
#define MSR_MTRRDEFTYPE_TYPE                                         0xFF
    uint64_t reserved_1                                              : 2;
    uint64_t fe                                                      : 1;
#define MSR_MTRRDEFTYPE_FE                                           0x400
    uint64_t e                                                       : 1;
#define MSR_MTRRDEFTYPE_E                                            0x800
    uint64_t reserved_2                                              : 52;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 2;
        uint32_t fe                                                  : 1;
        uint32_t e                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mtrrdeftype_register;

#define MSR_MC0_CTL                                                  0x00000400
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MC0_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc0_ctl_register;

#define MSR_MCI_CTL                                                  0x00000400
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MCI_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mci_ctl_register;

#define MSR_MC0_STATUS                                               0x00000401
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MC0_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MC0_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MC0_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MC0_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MC0_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MC0_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MC0_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MC0_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MC0_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MC0_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MC0_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MC0_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MC0_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MC0_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MC0_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MC0_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MC0_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc0_status_register;

#define MSR_MCI_STATUS                                               0x00000401
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MCI_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MCI_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MCI_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MCI_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MCI_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MCI_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MCI_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MCI_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MCI_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MCI_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MCI_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MCI_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MCI_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MCI_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MCI_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MCI_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MCI_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mci_status_register;

#define MSR_MC0_ADDR                                                 0x00000402
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MC0_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc0_addr_register;

#define MSR_MCI_ADDR                                                 0x00000402
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MCI_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mci_addr_register;

#define MSR_MC0_MISC                                                 0x00000403
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MC0_MISC_MISC                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc0_misc_register;

#define MSR_MCI_MISC                                                 0x00000403
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MCI_MISC_MISC                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mci_misc_register;

#define MSR_MC1_CTL                                                  0x00000404
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MC1_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc1_ctl_register;

#define MSR_MC1_STATUS                                               0x00000405
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MC1_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MC1_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MC1_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MC1_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MC1_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MC1_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MC1_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MC1_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MC1_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MC1_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MC1_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MC1_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MC1_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MC1_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MC1_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MC1_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MC1_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc1_status_register;

#define MSR_MC1_ADDR                                                 0x00000406
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MC1_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc1_addr_register;

#define MSR_MC1_MISC                                                 0x00000407
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MC1_MISC_MISC                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc1_misc_register;

#define MSR_MC2_CTL                                                  0x00000408
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MC2_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc2_ctl_register;

#define MSR_MC2_STATUS                                               0x00000409
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MC2_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MC2_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MC2_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MC2_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MC2_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MC2_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MC2_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MC2_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MC2_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MC2_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MC2_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MC2_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MC2_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MC2_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MC2_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MC2_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MC2_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc2_status_register;

#define MSR_MC2_ADDR                                                 0x0000040A
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MC2_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc2_addr_register;

#define MSR_MC2_MISC                                                 0x0000040B
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MC2_MISC_MISC                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc2_misc_register;

#define MSR_MC3_CTL                                                  0x0000040C
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MC3_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc3_ctl_register;

#define MSR_MC3_STATUS                                               0x0000040D
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MC3_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MC3_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MC3_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MC3_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MC3_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MC3_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MC3_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MC3_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MC3_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MC3_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MC3_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MC3_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MC3_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MC3_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MC3_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MC3_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MC3_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc3_status_register;

#define MSR_MC3_ADDR                                                 0x0000040E
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MC3_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc3_addr_register;

#define MSR_MC3_MISC                                                 0x0000040F
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MC3_MISC_MISC                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc3_misc_register;

#define MSR_MC4_CTL                                                  0x00000410
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MC4_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_ctl_register;

#define MSR_MC4_STATUS                                               0x00000411
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MC4_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MC4_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MC4_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MC4_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MC4_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MC4_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MC4_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MC4_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MC4_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MC4_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MC4_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MC4_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MC4_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MC4_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MC4_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MC4_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MC4_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_status_register;

#define MSR_MC4_ADDR                                                 0x00000412
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MC4_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_addr_register;

#define MSR_MC4_MISC                                                 0x00000413
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MSR_MC4_MISC_BLKP                                            0xFF000000
    uint64_t errct                                                   : 16;
#define MSR_MC4_MISC_ERRCT                                           0xFFFF00000000
    uint64_t of                                                      : 1;
#define MSR_MC4_MISC_OF                                              0x1000000000000
    uint64_t intt                                                    : 2;
#define MSR_MC4_MISC_INTT                                            0x6000000000000
    uint64_t cnte                                                    : 1;
#define MSR_MC4_MISC_CNTE                                            0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MSR_MC4_MISC_LVTOFF                                          0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
#define MSR_MC4_MISC_INT_P                                           0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MSR_MC4_MISC_LKD                                             0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MSR_MC4_MISC_CNTP                                            0x4000000000000000
    uint64_t val                                                     : 1;
#define MSR_MC4_MISC_VAL                                             0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t errct                                               : 16;
        uint32_t of                                                  : 1;
        uint32_t intt                                                : 2;
        uint32_t cnte                                                : 1;
        uint32_t lvtoff                                              : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t int_p                                               : 1;
        uint32_t lkd                                                 : 1;
        uint32_t cntp                                                : 1;
        uint32_t val                                                 : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_misc_register;

#define MSR_MC5_CTL                                                  0x00000414
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MC5_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc5_ctl_register;

#define MSR_MC5_STATUS                                               0x00000415
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MC5_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MC5_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MC5_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MC5_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MC5_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MC5_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MC5_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MC5_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MC5_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MC5_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MC5_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MC5_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MC5_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MC5_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MC5_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MC5_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MC5_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc5_status_register;

#define MSR_MC5_ADDR                                                 0x00000416
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MC5_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc5_addr_register;

#define MSR_MC5_MISC                                                 0x00000417
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MC5_MISC_MISC                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc5_misc_register;

#define MSR_U_CET                                                    0x000006A0
typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
#define MSR_U_CET_SH_STK_EN                                          0x01
    uint64_t wr_shstk_en                                             : 1;
#define MSR_U_CET_WR_SHSTK_EN                                        0x02
    uint64_t reserved_1                                              : 62;
  };

  struct {
    union {
      struct {
        uint32_t sh_stk_en                                           : 1;
        uint32_t wr_shstk_en                                         : 1;
        uint32_t reserved_1                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_u_cet_register;

#define MSR_S_CET                                                    0x000006A2
typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
#define MSR_S_CET_SH_STK_EN                                          0x01
    uint64_t wr_shstk_en                                             : 1;
#define MSR_S_CET_WR_SHSTK_EN                                        0x02
    uint64_t reserved_1                                              : 62;
  };

  struct {
    union {
      struct {
        uint32_t sh_stk_en                                           : 1;
        uint32_t wr_shstk_en                                         : 1;
        uint32_t reserved_1                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_s_cet_register;

#define MSR_PL0_SSP                                                  0x000006A4
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
#define MSR_PL0_SSP_SSP                                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pl0_ssp_register;

#define MSR_PL1_SSP                                                  0x000006A5
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
#define MSR_PL1_SSP_SSP                                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pl1_ssp_register;

#define MSR_PL2_SSP                                                  0x000006A6
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
#define MSR_PL2_SSP_SSP                                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pl2_ssp_register;

#define MSR_PL3_SSP                                                  0x000006A7
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
#define MSR_PL3_SSP_SSP                                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pl3_ssp_register;

#define MSR_ISST_ADDR                                                0x000006A8
typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MSR_ISST_ADDR_ADDRESS                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_isst_addr_register;

#define MSR_X2APIC_ID                                                0x00000802
typedef union {
  struct {
    uint64_t x2apic_id                                               : 32;
#define MSR_X2APIC_ID_X2APIC_ID                                      0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t x2apic_id                                           : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_id_register;

#define MSR_X2APIC_VERSION                                           0x00000803
typedef union {
  struct {
    uint64_t ver                                                     : 8;
#define MSR_X2APIC_VERSION_VER                                       0xFF
    uint64_t reserved_1                                              : 8;
    uint64_t mle                                                     : 8;
#define MSR_X2APIC_VERSION_MLE                                       0xFF0000
    uint64_t reserved_2                                              : 7;
    uint64_t eas                                                     : 1;
#define MSR_X2APIC_VERSION_EAS                                       0x80000000
    uint64_t reserved_3                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t ver                                                 : 8;
        uint32_t reserved_1                                          : 8;
        uint32_t mle                                                 : 8;
        uint32_t reserved_2                                          : 7;
        uint32_t eas                                                 : 1;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_version_register;

#define MSR_X2APIC_TPR                                               0x00000808
typedef union {
  struct {
    uint64_t tps                                                     : 4;
#define MSR_X2APIC_TPR_TPS                                           0x0F
    uint64_t tp                                                      : 4;
#define MSR_X2APIC_TPR_TP                                            0xF0
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t tps                                                 : 4;
        uint32_t tp                                                  : 4;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_tpr_register;

#define MSR_X2APIC_APR                                               0x00000809
typedef union {
  struct {
    uint64_t aps                                                     : 4;
#define MSR_X2APIC_APR_APS                                           0x0F
    uint64_t ap                                                      : 4;
#define MSR_X2APIC_APR_AP                                            0xF0
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t aps                                                 : 4;
        uint32_t ap                                                  : 4;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_apr_register;

#define MSR_X2APIC_PPR                                               0x0000080A
typedef union {
  struct {
    uint64_t pps                                                     : 4;
#define MSR_X2APIC_PPR_PPS                                           0x0F
    uint64_t pp                                                      : 4;
#define MSR_X2APIC_PPR_PP                                            0xF0
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t pps                                                 : 4;
        uint32_t pp                                                  : 4;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_ppr_register;

#define MSR_X2APIC_EOI                                               0x0000080B
typedef union {
  struct {
    uint64_t eoi                                                     : 32;
#define MSR_X2APIC_EOI_EOI                                           0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t eoi                                                 : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_eoi_register;

#define MSR_X2APIC_LDR                                               0x0000080D
typedef union {
  struct {
    uint64_t x2logical_id                                            : 32;
#define MSR_X2APIC_LDR_X2LOGICAL_ID                                  0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t x2logical_id                                        : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_ldr_register;

#define MSR_X2APIC_SVR                                               0x0000080F
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_SVR_VEC                                           0xFF
    uint64_t ase                                                     : 1;
#define MSR_X2APIC_SVR_ASE                                           0x100
    uint64_t fcc                                                     : 1;
#define MSR_X2APIC_SVR_FCC                                           0x200
    uint64_t reserved_1                                              : 54;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t ase                                                 : 1;
        uint32_t fcc                                                 : 1;
        uint32_t reserved_1                                          : 22;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_svr_register;

#define MSR_X2APIC_ISR                                               0x00000810
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_X2APIC_ISR_VALUE                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_isr_register;

#define MSR_X2APIC_TMR                                               0x00000818
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_X2APIC_TMR_VALUE                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_tmr_register;

#define MSR_X2APIC_IRR                                               0x00000820
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_X2APIC_IRR_VALUE                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_irr_register;

#define MSR_X2APIC_ESR                                               0x00000828
typedef union {
  struct {
    uint64_t reserved_1                                              : 2;
    uint64_t sae                                                     : 1;
#define MSR_X2APIC_ESR_SAE                                           0x04
    uint64_t rae                                                     : 1;
#define MSR_X2APIC_ESR_RAE                                           0x08
    uint64_t reserved_2                                              : 1;
    uint64_t siv                                                     : 1;
#define MSR_X2APIC_ESR_SIV                                           0x20
    uint64_t riv                                                     : 1;
#define MSR_X2APIC_ESR_RIV                                           0x40
    uint64_t ira                                                     : 1;
#define MSR_X2APIC_ESR_IRA                                           0x80
    uint64_t reserved_3                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 2;
        uint32_t sae                                                 : 1;
        uint32_t rae                                                 : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t siv                                                 : 1;
        uint32_t riv                                                 : 1;
        uint32_t ira                                                 : 1;
        uint32_t reserved_3                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_esr_register;

#define MSR_X2APIC_ICR                                               0x00000830
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_ICR_VEC                                           0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_ICR_MT                                            0x700
    uint64_t dm                                                      : 1;
#define MSR_X2APIC_ICR_DM                                            0x800
    uint64_t reserved_1                                              : 2;
    uint64_t l                                                       : 1;
#define MSR_X2APIC_ICR_L                                             0x4000
    uint64_t tmg                                                     : 1;
#define MSR_X2APIC_ICR_TMG                                           0x8000
    uint64_t reserved_2                                              : 2;
    uint64_t dsh                                                     : 2;
#define MSR_X2APIC_ICR_DSH                                           0xC0000
    uint64_t reserved_3                                              : 12;
    uint64_t dest                                                    : 32;
#define MSR_X2APIC_ICR_DEST                                          0xFFFFFFFF00000000
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t dm                                                  : 1;
        uint32_t reserved_1                                          : 2;
        uint32_t l                                                   : 1;
        uint32_t tmg                                                 : 1;
        uint32_t reserved_2                                          : 2;
        uint32_t dsh                                                 : 2;
        uint32_t reserved_3                                          : 12;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t dest                                                : 32;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_icr_register;

#define MSR_X2APIC_LVT_TIMER                                         0x00000832
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_LVT_TIMER_VEC                                     0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_LVT_TIMER_MT                                      0x700
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
#define MSR_X2APIC_LVT_TIMER_DS                                      0x1000
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
#define MSR_X2APIC_LVT_TIMER_RIR                                     0x4000
    uint64_t tgm                                                     : 1;
#define MSR_X2APIC_LVT_TIMER_TGM                                     0x8000
    uint64_t m                                                       : 1;
#define MSR_X2APIC_LVT_TIMER_M                                       0x10000
    uint64_t tmm                                                     : 1;
#define MSR_X2APIC_LVT_TIMER_TMM                                     0x20000
    uint64_t reserved_3                                              : 46;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t reserved_1                                          : 1;
        uint32_t ds                                                  : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t rir                                                 : 1;
        uint32_t tgm                                                 : 1;
        uint32_t m                                                   : 1;
        uint32_t tmm                                                 : 1;
        uint32_t reserved_3                                          : 14;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_lvt_timer_register;

#define MSR_X2APIC_LVT_THERMAL                                       0x00000833
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_LVT_THERMAL_VEC                                   0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_LVT_THERMAL_MT                                    0x700
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
#define MSR_X2APIC_LVT_THERMAL_DS                                    0x1000
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
#define MSR_X2APIC_LVT_THERMAL_RIR                                   0x4000
    uint64_t tgm                                                     : 1;
#define MSR_X2APIC_LVT_THERMAL_TGM                                   0x8000
    uint64_t m                                                       : 1;
#define MSR_X2APIC_LVT_THERMAL_M                                     0x10000
    uint64_t tmm                                                     : 1;
#define MSR_X2APIC_LVT_THERMAL_TMM                                   0x20000
    uint64_t reserved_3                                              : 46;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t reserved_1                                          : 1;
        uint32_t ds                                                  : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t rir                                                 : 1;
        uint32_t tgm                                                 : 1;
        uint32_t m                                                   : 1;
        uint32_t tmm                                                 : 1;
        uint32_t reserved_3                                          : 14;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_lvt_thermal_register;

#define MSR_X2APIC_LVT_PERF                                          0x00000834
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_LVT_PERF_VEC                                      0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_LVT_PERF_MT                                       0x700
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
#define MSR_X2APIC_LVT_PERF_DS                                       0x1000
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
#define MSR_X2APIC_LVT_PERF_RIR                                      0x4000
    uint64_t tgm                                                     : 1;
#define MSR_X2APIC_LVT_PERF_TGM                                      0x8000
    uint64_t m                                                       : 1;
#define MSR_X2APIC_LVT_PERF_M                                        0x10000
    uint64_t tmm                                                     : 1;
#define MSR_X2APIC_LVT_PERF_TMM                                      0x20000
    uint64_t reserved_3                                              : 46;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t reserved_1                                          : 1;
        uint32_t ds                                                  : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t rir                                                 : 1;
        uint32_t tgm                                                 : 1;
        uint32_t m                                                   : 1;
        uint32_t tmm                                                 : 1;
        uint32_t reserved_3                                          : 14;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_lvt_perf_register;

#define MSR_X2APIC_LVT_LINT0                                         0x00000835
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_LVT_LINT0_VEC                                     0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_LVT_LINT0_MT                                      0x700
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
#define MSR_X2APIC_LVT_LINT0_DS                                      0x1000
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
#define MSR_X2APIC_LVT_LINT0_RIR                                     0x4000
    uint64_t tgm                                                     : 1;
#define MSR_X2APIC_LVT_LINT0_TGM                                     0x8000
    uint64_t m                                                       : 1;
#define MSR_X2APIC_LVT_LINT0_M                                       0x10000
    uint64_t tmm                                                     : 1;
#define MSR_X2APIC_LVT_LINT0_TMM                                     0x20000
    uint64_t reserved_3                                              : 46;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t reserved_1                                          : 1;
        uint32_t ds                                                  : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t rir                                                 : 1;
        uint32_t tgm                                                 : 1;
        uint32_t m                                                   : 1;
        uint32_t tmm                                                 : 1;
        uint32_t reserved_3                                          : 14;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_lvt_lint0_register;

#define MSR_X2APIC_LVT_LINT1                                         0x00000836
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_LVT_LINT1_VEC                                     0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_LVT_LINT1_MT                                      0x700
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
#define MSR_X2APIC_LVT_LINT1_DS                                      0x1000
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
#define MSR_X2APIC_LVT_LINT1_RIR                                     0x4000
    uint64_t tgm                                                     : 1;
#define MSR_X2APIC_LVT_LINT1_TGM                                     0x8000
    uint64_t m                                                       : 1;
#define MSR_X2APIC_LVT_LINT1_M                                       0x10000
    uint64_t tmm                                                     : 1;
#define MSR_X2APIC_LVT_LINT1_TMM                                     0x20000
    uint64_t reserved_3                                              : 46;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t reserved_1                                          : 1;
        uint32_t ds                                                  : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t rir                                                 : 1;
        uint32_t tgm                                                 : 1;
        uint32_t m                                                   : 1;
        uint32_t tmm                                                 : 1;
        uint32_t reserved_3                                          : 14;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_lvt_lint1_register;

#define MSR_X2APIC_LVT_ERROR                                         0x00000837
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_LVT_ERROR_VEC                                     0xFF
    uint64_t mt                                                      : 3;
#define MSR_X2APIC_LVT_ERROR_MT                                      0x700
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
#define MSR_X2APIC_LVT_ERROR_DS                                      0x1000
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
#define MSR_X2APIC_LVT_ERROR_RIR                                     0x4000
    uint64_t tgm                                                     : 1;
#define MSR_X2APIC_LVT_ERROR_TGM                                     0x8000
    uint64_t m                                                       : 1;
#define MSR_X2APIC_LVT_ERROR_M                                       0x10000
    uint64_t tmm                                                     : 1;
#define MSR_X2APIC_LVT_ERROR_TMM                                     0x20000
    uint64_t reserved_3                                              : 46;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t mt                                                  : 3;
        uint32_t reserved_1                                          : 1;
        uint32_t ds                                                  : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t rir                                                 : 1;
        uint32_t tgm                                                 : 1;
        uint32_t m                                                   : 1;
        uint32_t tmm                                                 : 1;
        uint32_t reserved_3                                          : 14;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_lvt_error_register;

#define MSR_X2APIC_TIMER_ICR                                         0x00000838
typedef union {
  struct {
    uint64_t apictic                                                 : 32;
#define MSR_X2APIC_TIMER_ICR_APICTIC                                 0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t apictic                                             : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_timer_icr_register;

#define MSR_X2APIC_TIMER_CCR                                         0x00000839
typedef union {
  struct {
    uint64_t apictcc                                                 : 32;
#define MSR_X2APIC_TIMER_CCR_APICTCC                                 0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t apictcc                                             : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_timer_ccr_register;

#define MSR_X2APIC_TIMER_DCR                                         0x0000083E
typedef union {
  struct {
    uint64_t dv_1_0                                                  : 2;
#define MSR_X2APIC_TIMER_DCR_DV_1_0                                  0x03
    uint64_t reserved_1                                              : 1;
    uint64_t dv_2                                                    : 1;
#define MSR_X2APIC_TIMER_DCR_DV_2                                    0x08
    uint64_t reserved_2                                              : 60;
  };

  struct {
    union {
      struct {
        uint32_t dv_1_0                                              : 2;
        uint32_t reserved_1                                          : 1;
        uint32_t dv_2                                                : 1;
        uint32_t reserved_2                                          : 28;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_timer_dcr_register;

#define MSR_X2APIC_SELF_IPI                                          0x0000083F
typedef union {
  struct {
    uint64_t vec                                                     : 8;
#define MSR_X2APIC_SELF_IPI_VEC                                      0xFF
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_self_ipi_register;

#define MSR_X2APIC_EXT_FEAT                                          0x00000840
typedef union {
  struct {
    uint64_t inc                                                     : 1;
#define MSR_X2APIC_EXT_FEAT_INC                                      0x01
    uint64_t snic                                                    : 1;
#define MSR_X2APIC_EXT_FEAT_SNIC                                     0x02
    uint64_t xaidc                                                   : 1;
#define MSR_X2APIC_EXT_FEAT_XAIDC                                    0x04
    uint64_t reserved_1                                              : 13;
    uint64_t xlc                                                     : 8;
#define MSR_X2APIC_EXT_FEAT_XLC                                      0xFF0000
    uint64_t reserved_2                                              : 40;
  };

  struct {
    union {
      struct {
        uint32_t inc                                                 : 1;
        uint32_t snic                                                : 1;
        uint32_t xaidc                                               : 1;
        uint32_t reserved_1                                          : 13;
        uint32_t xlc                                                 : 8;
        uint32_t reserved_2                                          : 8;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_ext_feat_register;

#define MSR_X2APIC_EXT_CTRL                                          0x00000841
typedef union {
  struct {
    uint64_t iern                                                    : 1;
#define MSR_X2APIC_EXT_CTRL_IERN                                     0x01
    uint64_t sn                                                      : 1;
#define MSR_X2APIC_EXT_CTRL_SN                                       0x02
    uint64_t xaidn                                                   : 1;
#define MSR_X2APIC_EXT_CTRL_XAIDN                                    0x04
    uint64_t reserved_1                                              : 61;
  };

  struct {
    union {
      struct {
        uint32_t iern                                                : 1;
        uint32_t sn                                                  : 1;
        uint32_t xaidn                                               : 1;
        uint32_t reserved_1                                          : 29;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_ext_ctrl_register;

#define MSR_X2APIC_SEOI                                              0x00000842
typedef union {
  struct {
    uint64_t vector                                                  : 8;
#define MSR_X2APIC_SEOI_VECTOR                                       0xFF
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t vector                                              : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_seoi_register;

#define MSR_X2APIC_IER                                               0x00000848
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_X2APIC_IER_VALUE                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_ier_register;

#define MSR_X2APIC_EILVT                                             0x00000850
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_X2APIC_EILVT_VALUE                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_x2apic_eilvt_register;

#define MSR_L3_QOS_CFG1                                              0x00000C81
typedef union {
  struct {
    uint64_t cdp_en                                                  : 1;
#define MSR_L3_QOS_CFG1_CDP_EN                                       0x01
    uint64_t reserved_1                                              : 63;
  };

  struct {
    union {
      struct {
        uint32_t cdp_en                                              : 1;
        uint32_t reserved_1                                          : 31;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3_qos_cfg1_register;

#define MSR_QM_EVTSEL                                                0x00000C8D
typedef union {
  struct {
    uint64_t evt_id                                                  : 8;
#define MSR_QM_EVTSEL_EVT_ID                                         0xFF
    uint64_t reserved_1                                              : 23;
    uint64_t ext_evt_id                                              : 1;
#define MSR_QM_EVTSEL_EXT_EVT_ID                                     0x80000000
    uint64_t rmid                                                    : 12;
#define MSR_QM_EVTSEL_RMID                                           0xFFF00000000
    uint64_t reserved_2                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t evt_id                                              : 8;
        uint32_t reserved_1                                          : 23;
        uint32_t ext_evt_id                                          : 1;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t rmid                                                : 12;
        uint32_t reserved_1                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_qm_evtsel_register;

#define MSR_QM_CTR                                                   0x00000C8E
typedef union {
  struct {
    uint64_t cnt                                                     : 62;
#define MSR_QM_CTR_CNT                                               0x3FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_QM_CTR_U                                                 0x4000000000000000
    uint64_t e                                                       : 1;
#define MSR_QM_CTR_E                                                 0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 30;
        uint32_t u                                                   : 1;
        uint32_t e                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_qm_ctr_register;

#define MSR_PQR_ASSOC                                                0x00000C8F
typedef union {
  struct {
    uint64_t rmid                                                    : 12;
#define MSR_PQR_ASSOC_RMID                                           0xFFF
    uint64_t reserved_1                                              : 20;
    uint64_t cos                                                     : 4;
#define MSR_PQR_ASSOC_COS                                            0xF00000000
    uint64_t reserved_2                                              : 28;
  };

  struct {
    union {
      struct {
        uint32_t rmid                                                : 12;
        uint32_t reserved_1                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t cos                                                 : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pqr_assoc_register;

#define MSR_L3_MASK_0                                                0x00000C90
typedef union {
  struct {
    uint64_t mask                                                    : 32;
#define MSR_L3_MASK_0_MASK                                           0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t mask                                                : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3_mask_0_register;

#define MSR_L3_MASK_N                                                0x00000C90
typedef union {
  struct {
    uint64_t mask                                                    : 32;
#define MSR_L3_MASK_N_MASK                                           0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t mask                                                : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3_mask_n_register;

#define MSR_XSS                                                      0x00000DA0
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t cet_u                                                   : 1;
#define MSR_XSS_CET_U                                                0x800
    uint64_t cet_s                                                   : 1;
#define MSR_XSS_CET_S                                                0x1000
    uint64_t reserved_2                                              : 51;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t cet_u                                               : 1;
        uint32_t cet_s                                               : 1;
        uint32_t reserved_2                                          : 19;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_xss_register;

#define MSR_EFER                                                     0xC0000080
typedef union {
  struct {
    uint64_t sce                                                     : 1;
#define MSR_EFER_SCE                                                 0x01
    uint64_t reserved_1                                              : 7;
    uint64_t lme                                                     : 1;
#define MSR_EFER_LME                                                 0x100
    uint64_t reserved_2                                              : 1;
    uint64_t lma                                                     : 1;
#define MSR_EFER_LMA                                                 0x400
    uint64_t nxe                                                     : 1;
#define MSR_EFER_NXE                                                 0x800
    uint64_t svme                                                    : 1;
#define MSR_EFER_SVME                                                0x1000
    uint64_t lmsle                                                   : 1;
#define MSR_EFER_LMSLE                                               0x2000
    uint64_t ffxsr                                                   : 1;
#define MSR_EFER_FFXSR                                               0x4000
    uint64_t tce                                                     : 1;
#define MSR_EFER_TCE                                                 0x8000
    uint64_t reserved_3                                              : 1;
    uint64_t mcommit                                                 : 1;
#define MSR_EFER_MCOMMIT                                             0x20000
    uint64_t intwb                                                   : 1;
#define MSR_EFER_INTWB                                               0x40000
    uint64_t reserved_4                                              : 1;
    uint64_t uaie                                                    : 1;
#define MSR_EFER_UAIE                                                0x100000
    uint64_t aibrse                                                  : 1;
#define MSR_EFER_AIBRSE                                              0x200000
    uint64_t reserved_5                                              : 2;
    uint64_t enhanced_tlbi                                           : 1;
#define MSR_EFER_ENHANCED_TLBI                                       0x1000000
    uint64_t reserved_6                                              : 39;
  };

  struct {
    union {
      struct {
        uint32_t sce                                                 : 1;
        uint32_t reserved_1                                          : 7;
        uint32_t lme                                                 : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t lma                                                 : 1;
        uint32_t nxe                                                 : 1;
        uint32_t svme                                                : 1;
        uint32_t lmsle                                               : 1;
        uint32_t ffxsr                                               : 1;
        uint32_t tce                                                 : 1;
        uint32_t reserved_3                                          : 1;
        uint32_t mcommit                                             : 1;
        uint32_t intwb                                               : 1;
        uint32_t reserved_4                                          : 1;
        uint32_t uaie                                                : 1;
        uint32_t aibrse                                              : 1;
        uint32_t reserved_5                                          : 2;
        uint32_t enhanced_tlbi                                       : 1;
        uint32_t reserved_6                                          : 7;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_efer_register;

#define MSR_STAR                                                     0xC0000081
typedef union {
  struct {
    uint64_t sysret_cs                                               : 32;
#define MSR_STAR_SYSRET_CS                                           0xFFFFFFFF
    uint64_t syscall_cs                                              : 16;
#define MSR_STAR_SYSCALL_CS                                          0xFFFF00000000
    uint64_t reserved_1                                              : 16;
  };

  struct {
    union {
      struct {
        uint32_t sysret_cs                                           : 32;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t syscall_cs                                          : 16;
        uint32_t reserved_1                                          : 16;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_star_register;

#define MSR_LSTAR                                                    0xC0000082
typedef union {
  struct {
    uint64_t target                                                  : 64;
#define MSR_LSTAR_TARGET                                             0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lstar_register;

#define MSR_CSTAR                                                    0xC0000083
typedef union {
  struct {
    uint64_t target                                                  : 64;
#define MSR_CSTAR_TARGET                                             0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cstar_register;

#define MSR_SF_MASK                                                  0xC0000084
typedef union {
  struct {
    uint64_t fmask                                                   : 64;
#define MSR_SF_MASK_FMASK                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_sf_mask_register;

#define MSR_MPERFREADONLY                                            0xC00000E7
typedef union {
  struct {
    uint64_t mperf_rd_only                                           : 64;
#define MSR_MPERFREADONLY_MPERF_RD_ONLY                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mperfreadonly_register;

#define MSR_APERFREADONLY                                            0xC00000E8
typedef union {
  struct {
    uint64_t aperf_rd_only                                           : 64;
#define MSR_APERFREADONLY_APERF_RD_ONLY                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_aperfreadonly_register;

#define MSR_IRPERFCOUNT                                              0xC00000E9
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_IRPERFCOUNT_VALUE                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_irperfcount_register;

#define MSR_FS_BASE                                                  0xC0000100
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_FS_BASE_VALUE                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_fs_base_register;

#define MSR_GS_BASE                                                  0xC0000101
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_GS_BASE_VALUE                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_gs_base_register;

#define MSR_KERNELGSBASE                                             0xC0000102
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_KERNELGSBASE_VALUE                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_kernelgsbase_register;

#define MSR_TSC_AUX                                                  0xC0000103
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_TSC_AUX_VALUE                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_tsc_aux_register;

#define MSR_TSC_RATIO                                                0xC0000104
typedef union {
  struct {
    uint64_t frac                                                    : 32;
#define MSR_TSC_RATIO_FRAC                                           0xFFFFFFFF
    uint64_t int_                                                    : 8;
#define MSR_TSC_RATIO_INT                                            0xFF00000000
    uint64_t reserved_1                                              : 24;
  };

  struct {
    union {
      struct {
        uint32_t frac                                                : 32;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t int_                                                : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_tsc_ratio_register;

#define MSR_LWP_CFG                                                  0xC0000105
typedef union {
  struct {
    uint64_t en                                                      : 1;
#define MSR_LWP_CFG_EN                                               0x01
    uint64_t cont                                                    : 1;
#define MSR_LWP_CFG_CONT                                             0x02
    uint64_t reserved_1                                              : 6;
    uint64_t int_                                                    : 1;
#define MSR_LWP_CFG_INT                                              0x100
    uint64_t reserved_2                                              : 7;
    uint64_t coreid                                                  : 8;
#define MSR_LWP_CFG_COREID                                           0xFF0000
    uint64_t reserved_3                                              : 16;
    uint64_t vector                                                  : 8;
#define MSR_LWP_CFG_VECTOR                                           0xFF0000000000
    uint64_t reserved_4                                              : 16;
  };

  struct {
    union {
      struct {
        uint32_t en                                                  : 1;
        uint32_t cont                                                : 1;
        uint32_t reserved_1                                          : 6;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 7;
        uint32_t coreid                                              : 8;
        uint32_t reserved_3                                          : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 8;
        uint32_t vector                                              : 8;
        uint32_t reserved_2                                          : 16;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lwp_cfg_register;

#define MSR_LWP_CBADDR                                               0xC0000106
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_LWP_CBADDR_ADDR                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lwp_cbaddr_register;

#define MSR_PREFETCHCONTROL                                          0xC0000108
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PREFETCHCONTROL_VALUE                                    0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_prefetchcontrol_register;

#define MSR_LASTBRANCHSTACKSELECT                                    0xC000010E
typedef union {
  struct {
    uint64_t cpl_eq0                                                 : 1;
#define MSR_LASTBRANCHSTACKSELECT_CPL_EQ0                            0x01
    uint64_t cpl_gt0                                                 : 1;
#define MSR_LASTBRANCHSTACKSELECT_CPL_GT0                            0x02
    uint64_t jcc                                                     : 1;
#define MSR_LASTBRANCHSTACKSELECT_JCC                                0x04
    uint64_t call_near_rel                                           : 1;
#define MSR_LASTBRANCHSTACKSELECT_CALL_NEAR_REL                      0x08
    uint64_t call_near_ind                                           : 1;
#define MSR_LASTBRANCHSTACKSELECT_CALL_NEAR_IND                      0x10
    uint64_t ret_near                                                : 1;
#define MSR_LASTBRANCHSTACKSELECT_RET_NEAR                           0x20
    uint64_t jump_near_ind                                           : 1;
#define MSR_LASTBRANCHSTACKSELECT_JUMP_NEAR_IND                      0x40
    uint64_t jmp_near_rel                                            : 1;
#define MSR_LASTBRANCHSTACKSELECT_JMP_NEAR_REL                       0x80
    uint64_t far_branch                                              : 1;
#define MSR_LASTBRANCHSTACKSELECT_FAR_BRANCH                         0x100
    uint64_t reserved_1                                              : 55;
  };

  struct {
    union {
      struct {
        uint32_t cpl_eq0                                             : 1;
        uint32_t cpl_gt0                                             : 1;
        uint32_t jcc                                                 : 1;
        uint32_t call_near_rel                                       : 1;
        uint32_t call_near_ind                                       : 1;
        uint32_t ret_near                                            : 1;
        uint32_t jump_near_ind                                       : 1;
        uint32_t jmp_near_rel                                        : 1;
        uint32_t far_branch                                          : 1;
        uint32_t reserved_1                                          : 23;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastbranchstackselect_register;

#define MSR_DEBUGEXTNCTL                                             0xC000010F
typedef union {
  struct {
    uint64_t reserved_1                                              : 6;
    uint64_t lbrse                                                   : 1;
#define MSR_DEBUGEXTNCTL_LBRSE                                       0x40
    uint64_t reserved_2                                              : 57;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 6;
        uint32_t lbrse                                               : 1;
        uint32_t reserved_2                                          : 25;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_debugextnctl_register;

#define MSR_L3QOS_BW_CONTROL_0                                       0xC0000200
typedef union {
  struct {
    uint64_t bw                                                      : 63;
#define MSR_L3QOS_BW_CONTROL_0_BW                                    0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_BW_CONTROL_0_U                                     0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_bw_control_0_register;

#define MSR_L3QOS_BW_CONTROL_N                                       0xC0000200
typedef union {
  struct {
    uint64_t bw                                                      : 63;
#define MSR_L3QOS_BW_CONTROL_N_BW                                    0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_BW_CONTROL_N_U                                     0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_bw_control_n_register;

#define MSR_L3QOS_SMBW_CONTROL_0                                     0xC0000280
typedef union {
  struct {
    uint64_t smbw                                                    : 63;
#define MSR_L3QOS_SMBW_CONTROL_0_SMBW                                0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_SMBW_CONTROL_0_U                                   0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_smbw_control_0_register;

#define MSR_L3QOS_SMBW_CONTROL_N                                     0xC0000280
typedef union {
  struct {
    uint64_t smbw                                                    : 63;
#define MSR_L3QOS_SMBW_CONTROL_N_SMBW                                0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_SMBW_CONTROL_N_U                                   0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_smbw_control_n_register;

#define MSR_PERFCNTRGLOBALSTATUS                                     0xC0000300
typedef union {
  struct {
    uint64_t cnt_of                                                  : 6;
#define MSR_PERFCNTRGLOBALSTATUS_CNT_OF                              0x3F
    uint64_t reserved_1                                              : 52;
    uint64_t lbrsf                                                   : 1;
#define MSR_PERFCNTRGLOBALSTATUS_LBRSF                               0x400000000000000
    uint64_t pmcf                                                    : 1;
#define MSR_PERFCNTRGLOBALSTATUS_PMCF                                0x800000000000000
    uint64_t reserved_2                                              : 4;
  };

  struct {
    union {
      struct {
        uint32_t cnt_of                                              : 6;
        uint32_t reserved_1                                          : 26;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 26;
        uint32_t lbrsf                                               : 1;
        uint32_t pmcf                                                : 1;
        uint32_t reserved_2                                          : 4;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfcntrglobalstatus_register;

#define MSR_PERFCNTRGLOBALCTL                                        0xC0000301
typedef union {
  struct {
    uint64_t en                                                      : 6;
#define MSR_PERFCNTRGLOBALCTL_EN                                     0x3F
    uint64_t reserved_1                                              : 58;
  };

  struct {
    union {
      struct {
        uint32_t en                                                  : 6;
        uint32_t reserved_1                                          : 26;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfcntrglobalctl_register;

#define MSR_PERFCNTRGLOBALSTATUSCLR                                  0xC0000302
typedef union {
  struct {
    uint64_t c_cnt_of                                                : 6;
#define MSR_PERFCNTRGLOBALSTATUSCLR_C_CNT_OF                         0x3F
    uint64_t reserved_1                                              : 52;
    uint64_t c_lbrsf                                                 : 1;
#define MSR_PERFCNTRGLOBALSTATUSCLR_C_LBRSF                          0x400000000000000
    uint64_t c_pmcf                                                  : 1;
#define MSR_PERFCNTRGLOBALSTATUSCLR_C_PMCF                           0x800000000000000
    uint64_t reserved_2                                              : 4;
  };

  struct {
    union {
      struct {
        uint32_t c_cnt_of                                            : 6;
        uint32_t reserved_1                                          : 26;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 26;
        uint32_t c_lbrsf                                             : 1;
        uint32_t c_pmcf                                              : 1;
        uint32_t reserved_2                                          : 4;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfcntrglobalstatusclr_register;

#define MSR_PERFCNTRGLOBALSTATUSSET                                  0xC0000303
typedef union {
  struct {
    uint64_t s_cnt_of                                                : 6;
#define MSR_PERFCNTRGLOBALSTATUSSET_S_CNT_OF                         0x3F
    uint64_t reserved_1                                              : 52;
    uint64_t s_lbrsf                                                 : 1;
#define MSR_PERFCNTRGLOBALSTATUSSET_S_LBRSF                          0x400000000000000
    uint64_t s_pmcf                                                  : 1;
#define MSR_PERFCNTRGLOBALSTATUSSET_S_PMCF                           0x800000000000000
    uint64_t reserved_2                                              : 4;
  };

  struct {
    union {
      struct {
        uint32_t s_cnt_of                                            : 6;
        uint32_t reserved_1                                          : 26;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 26;
        uint32_t s_lbrsf                                             : 1;
        uint32_t s_pmcf                                              : 1;
        uint32_t reserved_2                                          : 4;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfcntrglobalstatusset_register;

#define MSR_PQR_PLZA_ASSOC                                           0xC00003FC
typedef union {
  struct {
    uint64_t rmid                                                    : 12;
#define MSR_PQR_PLZA_ASSOC_RMID                                      0xFFF
    uint64_t reserved_1                                              : 19;
    uint64_t rmid_en                                                 : 1;
#define MSR_PQR_PLZA_ASSOC_RMID_EN                                   0x80000000
    uint64_t cos                                                     : 4;
#define MSR_PQR_PLZA_ASSOC_COS                                       0xF00000000
    uint64_t reserved_2                                              : 11;
    uint64_t cos_en                                                  : 1;
#define MSR_PQR_PLZA_ASSOC_COS_EN                                    0x800000000000
    uint64_t reserved_3                                              : 15;
    uint64_t plza_en                                                 : 1;
#define MSR_PQR_PLZA_ASSOC_PLZA_EN                                   0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t rmid                                                : 12;
        uint32_t reserved_1                                          : 19;
        uint32_t rmid_en                                             : 1;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t cos                                                 : 4;
        uint32_t reserved_1                                          : 11;
        uint32_t cos_en                                              : 1;
        uint32_t reserved_2                                          : 15;
        uint32_t plza_en                                             : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_pqr_plza_assoc_register;

#define MSR_L3_QOS_ABMC_CFG                                          0xC00003FD
typedef union {
  struct {
    uint64_t bw_type                                                 : 32;
#define MSR_L3_QOS_ABMC_CFG_BW_TYPE                                  0xFFFFFFFF
    uint64_t bw_src                                                  : 15;
#define MSR_L3_QOS_ABMC_CFG_BW_SRC                                   0x7FFF00000000
    uint64_t is_cos                                                  : 1;
#define MSR_L3_QOS_ABMC_CFG_IS_COS                                   0x800000000000
    uint64_t ctr_id                                                  : 12;
#define MSR_L3_QOS_ABMC_CFG_CTR_ID                                   0xFFF000000000000
    uint64_t reserved_1                                              : 2;
    uint64_t ctr_en                                                  : 1;
#define MSR_L3_QOS_ABMC_CFG_CTR_EN                                   0x4000000000000000
    uint64_t cfg_en                                                  : 1;
#define MSR_L3_QOS_ABMC_CFG_CFG_EN                                   0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t bw_type                                             : 32;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t bw_src                                              : 15;
        uint32_t is_cos                                              : 1;
        uint32_t ctr_id                                              : 12;
        uint32_t reserved_1                                          : 2;
        uint32_t ctr_en                                              : 1;
        uint32_t cfg_en                                              : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3_qos_abmc_cfg_register;

#define MSR_L3_QOS_ABMC_DSC                                          0xC00003FE
typedef union {
  struct {
    uint64_t bw_type                                                 : 32;
#define MSR_L3_QOS_ABMC_DSC_BW_TYPE                                  0xFFFFFFFF
    uint64_t bw_src                                                  : 15;
#define MSR_L3_QOS_ABMC_DSC_BW_SRC                                   0x7FFF00000000
    uint64_t is_cos                                                  : 1;
#define MSR_L3_QOS_ABMC_DSC_IS_COS                                   0x800000000000
    uint64_t ctr_id                                                  : 12;
#define MSR_L3_QOS_ABMC_DSC_CTR_ID                                   0xFFF000000000000
    uint64_t reserved_1                                              : 2;
    uint64_t ctr_en                                                  : 1;
#define MSR_L3_QOS_ABMC_DSC_CTR_EN                                   0x4000000000000000
    uint64_t cfg_err                                                 : 1;
#define MSR_L3_QOS_ABMC_DSC_CFG_ERR                                  0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t bw_type                                             : 32;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t bw_src                                              : 15;
        uint32_t is_cos                                              : 1;
        uint32_t ctr_id                                              : 12;
        uint32_t reserved_1                                          : 2;
        uint32_t ctr_en                                              : 1;
        uint32_t cfg_err                                             : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3_qos_abmc_dsc_register;

#define MSR_L3_QOS_EXT_CFG                                           0xC00003FF
typedef union {
  struct {
    uint64_t abmc_en                                                 : 1;
#define MSR_L3_QOS_EXT_CFG_ABMC_EN                                   0x01
    uint64_t sdciae_en                                               : 1;
#define MSR_L3_QOS_EXT_CFG_SDCIAE_EN                                 0x02
    uint64_t reserved_1                                              : 62;
  };

  struct {
    union {
      struct {
        uint32_t abmc_en                                             : 1;
        uint32_t sdciae_en                                           : 1;
        uint32_t reserved_1                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3_qos_ext_cfg_register;

#define MSR_QOS_EVT_CFG_0                                            0xC0000400
typedef union {
  struct {
    uint64_t lclfill                                                 : 1;
#define MSR_QOS_EVT_CFG_0_LCLFILL                                    0x01
    uint64_t rmtfill                                                 : 1;
#define MSR_QOS_EVT_CFG_0_RMTFILL                                    0x02
    uint64_t lclntwr                                                 : 1;
#define MSR_QOS_EVT_CFG_0_LCLNTWR                                    0x04
    uint64_t rmtntwr                                                 : 1;
#define MSR_QOS_EVT_CFG_0_RMTNTWR                                    0x08
    uint64_t lclslowfill                                             : 1;
#define MSR_QOS_EVT_CFG_0_LCLSLOWFILL                                0x10
    uint64_t rmtslowfill                                             : 1;
#define MSR_QOS_EVT_CFG_0_RMTSLOWFILL                                0x20
    uint64_t victimbw                                                : 1;
#define MSR_QOS_EVT_CFG_0_VICTIMBW                                   0x40
    uint64_t reserved_1                                              : 57;
  };

  struct {
    union {
      struct {
        uint32_t lclfill                                             : 1;
        uint32_t rmtfill                                             : 1;
        uint32_t lclntwr                                             : 1;
        uint32_t rmtntwr                                             : 1;
        uint32_t lclslowfill                                         : 1;
        uint32_t rmtslowfill                                         : 1;
        uint32_t victimbw                                            : 1;
        uint32_t reserved_1                                          : 25;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_qos_evt_cfg_0_register;

#define MSR_QOS_EVT_CFG_1                                            0xC0000401
typedef union {
  struct {
    uint64_t lclfill                                                 : 1;
#define MSR_QOS_EVT_CFG_1_LCLFILL                                    0x01
    uint64_t rmtfill                                                 : 1;
#define MSR_QOS_EVT_CFG_1_RMTFILL                                    0x02
    uint64_t lclntwr                                                 : 1;
#define MSR_QOS_EVT_CFG_1_LCLNTWR                                    0x04
    uint64_t rmtntwr                                                 : 1;
#define MSR_QOS_EVT_CFG_1_RMTNTWR                                    0x08
    uint64_t lclslowfill                                             : 1;
#define MSR_QOS_EVT_CFG_1_LCLSLOWFILL                                0x10
    uint64_t rmtslowfill                                             : 1;
#define MSR_QOS_EVT_CFG_1_RMTSLOWFILL                                0x20
    uint64_t victimbw                                                : 1;
#define MSR_QOS_EVT_CFG_1_VICTIMBW                                   0x40
    uint64_t reserved_1                                              : 57;
  };

  struct {
    union {
      struct {
        uint32_t lclfill                                             : 1;
        uint32_t rmtfill                                             : 1;
        uint32_t lclntwr                                             : 1;
        uint32_t rmtntwr                                             : 1;
        uint32_t lclslowfill                                         : 1;
        uint32_t rmtslowfill                                         : 1;
        uint32_t victimbw                                            : 1;
        uint32_t reserved_1                                          : 25;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_qos_evt_cfg_1_register;

#define MSR_MC4_MISC1                                                0xC0000408
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MSR_MC4_MISC1_BLKP                                           0xFF000000
    uint64_t errct                                                   : 16;
#define MSR_MC4_MISC1_ERRCT                                          0xFFFF00000000
    uint64_t of                                                      : 1;
#define MSR_MC4_MISC1_OF                                             0x1000000000000
    uint64_t intt                                                    : 2;
#define MSR_MC4_MISC1_INTT                                           0x6000000000000
    uint64_t cnte                                                    : 1;
#define MSR_MC4_MISC1_CNTE                                           0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MSR_MC4_MISC1_LVTOFF                                         0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
#define MSR_MC4_MISC1_INT_P                                          0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MSR_MC4_MISC1_LKD                                            0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MSR_MC4_MISC1_CNTP                                           0x4000000000000000
    uint64_t val                                                     : 1;
#define MSR_MC4_MISC1_VAL                                            0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t errct                                               : 16;
        uint32_t of                                                  : 1;
        uint32_t intt                                                : 2;
        uint32_t cnte                                                : 1;
        uint32_t lvtoff                                              : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t int_p                                               : 1;
        uint32_t lkd                                                 : 1;
        uint32_t cntp                                                : 1;
        uint32_t val                                                 : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_misc1_register;

#define MSR_MC4_MISC2                                                0xC0000409
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MSR_MC4_MISC2_BLKP                                           0xFF000000
    uint64_t errct                                                   : 16;
#define MSR_MC4_MISC2_ERRCT                                          0xFFFF00000000
    uint64_t of                                                      : 1;
#define MSR_MC4_MISC2_OF                                             0x1000000000000
    uint64_t intt                                                    : 2;
#define MSR_MC4_MISC2_INTT                                           0x6000000000000
    uint64_t cnte                                                    : 1;
#define MSR_MC4_MISC2_CNTE                                           0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MSR_MC4_MISC2_LVTOFF                                         0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
#define MSR_MC4_MISC2_INT_P                                          0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MSR_MC4_MISC2_LKD                                            0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MSR_MC4_MISC2_CNTP                                           0x4000000000000000
    uint64_t val                                                     : 1;
#define MSR_MC4_MISC2_VAL                                            0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t errct                                               : 16;
        uint32_t of                                                  : 1;
        uint32_t intt                                                : 2;
        uint32_t cnte                                                : 1;
        uint32_t lvtoff                                              : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t int_p                                               : 1;
        uint32_t lkd                                                 : 1;
        uint32_t cntp                                                : 1;
        uint32_t val                                                 : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_misc2_register;

#define MSR_MC4_MISC3                                                0xC000040A
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
#define MSR_MC4_MISC3_BLKP                                           0xFF000000
    uint64_t errct                                                   : 16;
#define MSR_MC4_MISC3_ERRCT                                          0xFFFF00000000
    uint64_t of                                                      : 1;
#define MSR_MC4_MISC3_OF                                             0x1000000000000
    uint64_t intt                                                    : 2;
#define MSR_MC4_MISC3_INTT                                           0x6000000000000
    uint64_t cnte                                                    : 1;
#define MSR_MC4_MISC3_CNTE                                           0x8000000000000
    uint64_t lvtoff                                                  : 4;
#define MSR_MC4_MISC3_LVTOFF                                         0xF0000000000000
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
#define MSR_MC4_MISC3_INT_P                                          0x1000000000000000
    uint64_t lkd                                                     : 1;
#define MSR_MC4_MISC3_LKD                                            0x2000000000000000
    uint64_t cntp                                                    : 1;
#define MSR_MC4_MISC3_CNTP                                           0x4000000000000000
    uint64_t val                                                     : 1;
#define MSR_MC4_MISC3_VAL                                            0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t errct                                               : 16;
        uint32_t of                                                  : 1;
        uint32_t intt                                                : 2;
        uint32_t cnte                                                : 1;
        uint32_t lvtoff                                              : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t int_p                                               : 1;
        uint32_t lkd                                                 : 1;
        uint32_t cntp                                                : 1;
        uint32_t val                                                 : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mc4_misc3_register;

#define MSR_MCA_INTR_CFG                                             0xC0000410
typedef union {
  struct {
    uint64_t reserved_1                                              : 4;
    uint64_t deferred_lvt_offset                                     : 4;
#define MSR_MCA_INTR_CFG_DEFERRED_LVT_OFFSET                         0xF0
    uint64_t reserved_2                                              : 4;
    uint64_t threshold_lvt_offset                                    : 4;
#define MSR_MCA_INTR_CFG_THRESHOLD_LVT_OFFSET                        0xF000
    uint64_t reserved_3                                              : 48;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 4;
        uint32_t deferred_lvt_offset                                 : 4;
        uint32_t reserved_2                                          : 4;
        uint32_t threshold_lvt_offset                                : 4;
        uint32_t reserved_3                                          : 16;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_intr_cfg_register;

#define MSR_MCA_QUERY0                                               0xC0000420
typedef union {
  struct {
    uint64_t query                                                   : 64;
#define MSR_MCA_QUERY0_QUERY                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_query0_register;

#define MSR_MCA_QUERY1                                               0xC0000421
typedef union {
  struct {
    uint64_t query                                                   : 64;
#define MSR_MCA_QUERY1_QUERY                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_query1_register;

#define MSR_MCA_QUERY2                                               0xC0000422
typedef union {
  struct {
    uint64_t query                                                   : 64;
#define MSR_MCA_QUERY2_QUERY                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_query2_register;

#define MSR_MCA_QUERY3                                               0xC0000423
typedef union {
  struct {
    uint64_t query                                                   : 64;
#define MSR_MCA_QUERY3_QUERY                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_query3_register;

#define MSR_L3QOS_GL_BW_CONTROL_0                                    0xC0000600
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
#define MSR_L3QOS_GL_BW_CONTROL_0_CEILING                            0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_GL_BW_CONTROL_0_U                                  0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_gl_bw_control_0_register;

#define MSR_L3QOS_GL_BW_CONTROL_N                                    0xC0000600
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
#define MSR_L3QOS_GL_BW_CONTROL_N_CEILING                            0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_GL_BW_CONTROL_N_U                                  0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_gl_bw_control_n_register;

#define MSR_L3QOS_GL_SLOWBW_CONTROL_0                                0xC0000680
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
#define MSR_L3QOS_GL_SLOWBW_CONTROL_0_CEILING                        0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_GL_SLOWBW_CONTROL_0_U                              0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_gl_slowbw_control_0_register;

#define MSR_L3QOS_GL_SLOWBW_CONTROL_N                                0xC0000680
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
#define MSR_L3QOS_GL_SLOWBW_CONTROL_N_CEILING                        0x7FFFFFFFFFFFFFFF
    uint64_t u                                                       : 1;
#define MSR_L3QOS_GL_SLOWBW_CONTROL_N_U                              0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3qos_gl_slowbw_control_n_register;

#define MSR_MCA_CTL                                                  0xC0002000
typedef union {
  struct {
    uint64_t enable                                                  : 64;
#define MSR_MCA_CTL_ENABLE                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_ctl_register;

#define MSR_MCA_STATUS                                               0xC0002001
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MCA_STATUS_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MCA_STATUS_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t implementation_specific3                                : 11;
#define MSR_MCA_STATUS_IMPLEMENTATION_SPECIFIC3                      0x7FF00000000
    uint64_t poison                                                  : 1;
#define MSR_MCA_STATUS_POISON                                        0x80000000000
    uint64_t deferred                                                : 1;
#define MSR_MCA_STATUS_DEFERRED                                      0x100000000000
    uint64_t implementation_specific2                                : 8;
#define MSR_MCA_STATUS_IMPLEMENTATION_SPECIFIC2                      0x1FE00000000000
    uint64_t syndv                                                   : 1;
#define MSR_MCA_STATUS_SYNDV                                         0x20000000000000
    uint64_t physaddrv                                               : 1;
#define MSR_MCA_STATUS_PHYSADDRV                                     0x40000000000000
    uint64_t tcc                                                     : 1;
#define MSR_MCA_STATUS_TCC                                           0x80000000000000
    uint64_t implementation_specific                                 : 1;
#define MSR_MCA_STATUS_IMPLEMENTATION_SPECIFIC                       0x100000000000000
    uint64_t pcc                                                     : 1;
#define MSR_MCA_STATUS_PCC                                           0x200000000000000
    uint64_t addrv                                                   : 1;
#define MSR_MCA_STATUS_ADDRV                                         0x400000000000000
    uint64_t miscv                                                   : 1;
#define MSR_MCA_STATUS_MISCV                                         0x800000000000000
    uint64_t en                                                      : 1;
#define MSR_MCA_STATUS_EN                                            0x1000000000000000
    uint64_t uc                                                      : 1;
#define MSR_MCA_STATUS_UC                                            0x2000000000000000
    uint64_t overflow                                                : 1;
#define MSR_MCA_STATUS_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MCA_STATUS_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t implementation_specific3                            : 11;
        uint32_t poison                                              : 1;
        uint32_t deferred                                            : 1;
        uint32_t implementation_specific2                            : 8;
        uint32_t syndv                                               : 1;
        uint32_t physaddrv                                           : 1;
        uint32_t tcc                                                 : 1;
        uint32_t implementation_specific                             : 1;
        uint32_t pcc                                                 : 1;
        uint32_t addrv                                               : 1;
        uint32_t miscv                                               : 1;
        uint32_t en                                                  : 1;
        uint32_t uc                                                  : 1;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_status_register;

#define MSR_MCA_ADDR                                                 0xC0002002
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MCA_ADDR_ADDR                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_addr_register;

#define MSR_MCA_MISC0                                                0xC0002003
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MCA_MISC0_MISC                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_misc0_register;

#define MSR_MCA_CONFIG                                               0xC0002004
typedef union {
  struct {
    uint64_t mcax                                                    : 1;
#define MSR_MCA_CONFIG_MCAX                                          0x01
    uint64_t reserved_1                                              : 1;
    uint64_t deferred_logging_supported                              : 1;
#define MSR_MCA_CONFIG_DEFERRED_LOGGING_SUPPORTED                    0x04
    uint64_t reserved_2                                              : 2;
    uint64_t deferred_int_type_supported                             : 1;
#define MSR_MCA_CONFIG_DEFERRED_INT_TYPE_SUPPORTED                   0x20
    uint64_t fatal_mask_supported                                    : 1;
#define MSR_MCA_CONFIG_FATAL_MASK_SUPPORTED                          0x40
    uint64_t de_stat_err_code_supported                              : 1;
#define MSR_MCA_CONFIG_DE_STAT_ERR_CODE_SUPPORTED                    0x80
    uint64_t lsb_in_stat_supported                                   : 1;
#define MSR_MCA_CONFIG_LSB_IN_STAT_SUPPORTED                         0x100
    uint64_t fru_text_in_mca                                         : 1;
#define MSR_MCA_CONFIG_FRU_TEXT_IN_MCA                               0x200
    uint64_t reserved_3                                              : 1;
    uint64_t phys_addr_v_supported                                   : 1;
#define MSR_MCA_CONFIG_PHYS_ADDR_V_SUPPORTED                         0x800
    uint64_t reserved_4                                              : 20;
    uint64_t mcax_en                                                 : 1;
#define MSR_MCA_CONFIG_MCAX_EN                                       0x100000000
    uint64_t reserved_5                                              : 1;
    uint64_t log_deferred_en                                         : 1;
#define MSR_MCA_CONFIG_LOG_DEFERRED_EN                               0x400000000
    uint64_t reserved_6                                              : 2;
    uint64_t deferred_int_type                                       : 2;
#define MSR_MCA_CONFIG_DEFERRED_INT_TYPE                             0x6000000000
    uint64_t reserved_7                                              : 1;
    uint64_t int_en                                                  : 1;
#define MSR_MCA_CONFIG_INT_EN                                        0x10000000000
    uint64_t reserved_8                                              : 23;
  };

  struct {
    union {
      struct {
        uint32_t mcax                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t deferred_logging_supported                          : 1;
        uint32_t reserved_2                                          : 2;
        uint32_t deferred_int_type_supported                         : 1;
        uint32_t fatal_mask_supported                                : 1;
        uint32_t de_stat_err_code_supported                          : 1;
        uint32_t lsb_in_stat_supported                               : 1;
        uint32_t fru_text_in_mca                                     : 1;
        uint32_t reserved_3                                          : 1;
        uint32_t phys_addr_v_supported                               : 1;
        uint32_t reserved_4                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t mcax_en                                             : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t log_deferred_en                                     : 1;
        uint32_t reserved_2                                          : 2;
        uint32_t deferred_int_type                                   : 2;
        uint32_t reserved_3                                          : 1;
        uint32_t int_en                                              : 1;
        uint32_t reserved_4                                          : 23;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_config_register;

#define MSR_MCA_IPID                                                 0xC0002005
typedef union {
  struct {
    uint64_t instance_id                                             : 32;
#define MSR_MCA_IPID_INSTANCE_ID                                     0xFFFFFFFF
    uint64_t hwid                                                    : 12;
#define MSR_MCA_IPID_HWID                                            0xFFF00000000
    uint64_t instance_id_hi                                          : 4;
#define MSR_MCA_IPID_INSTANCE_ID_HI                                  0xF00000000000
    uint64_t mca_type                                                : 16;
#define MSR_MCA_IPID_MCA_TYPE                                        0xFFFF000000000000
  };

  struct {
    union {
      struct {
        uint32_t instance_id                                         : 32;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t hwid                                                : 12;
        uint32_t instance_id_hi                                      : 4;
        uint32_t mca_type                                            : 16;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_ipid_register;

#define MSR_MCA_SYND                                                 0xC0002006
typedef union {
  struct {
    uint64_t syndrome                                                : 64;
#define MSR_MCA_SYND_SYNDROME                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_synd_register;

#define MSR_MCA_DESTAT                                               0xC0002008
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
#define MSR_MCA_DESTAT_MCA_ERROR_CODE                                0xFFFF
    uint64_t extended_error_code                                     : 16;
#define MSR_MCA_DESTAT_EXTENDED_ERROR_CODE                           0xFFFF0000
    uint64_t model_dependent_lo                                      : 12;
#define MSR_MCA_DESTAT_MODEL_DEPENDENT_LO                            0xFFF00000000
    uint64_t deferred                                                : 1;
#define MSR_MCA_DESTAT_DEFERRED                                      0x100000000000
    uint64_t model_dependent_mid                                     : 8;
#define MSR_MCA_DESTAT_MODEL_DEPENDENT_MID                           0x1FE00000000000
    uint64_t synd_v                                                  : 1;
#define MSR_MCA_DESTAT_SYND_V                                        0x20000000000000
    uint64_t phys_addr_v                                             : 1;
#define MSR_MCA_DESTAT_PHYS_ADDR_V                                   0x40000000000000
    uint64_t reserved_1                                              : 1;
    uint64_t model_dependent_hi                                      : 2;
#define MSR_MCA_DESTAT_MODEL_DEPENDENT_HI                            0x300000000000000
    uint64_t addr_v                                                  : 1;
#define MSR_MCA_DESTAT_ADDR_V                                        0x400000000000000
    uint64_t model_dependent                                         : 3;
#define MSR_MCA_DESTAT_MODEL_DEPENDENT                               0x3800000000000000
    uint64_t overflow                                                : 1;
#define MSR_MCA_DESTAT_OVERFLOW                                      0x4000000000000000
    uint64_t valid                                                   : 1;
#define MSR_MCA_DESTAT_VALID                                         0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t model_dependent_lo                                  : 12;
        uint32_t deferred                                            : 1;
        uint32_t model_dependent_mid                                 : 8;
        uint32_t synd_v                                              : 1;
        uint32_t phys_addr_v                                         : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t model_dependent_hi                                  : 2;
        uint32_t addr_v                                              : 1;
        uint32_t model_dependent                                     : 3;
        uint32_t overflow                                            : 1;
        uint32_t valid                                               : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_destat_register;

#define MSR_MCA_DEADDR                                               0xC0002009
typedef union {
  struct {
    uint64_t addr                                                    : 64;
#define MSR_MCA_DEADDR_ADDR                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_deaddr_register;

#define MSR_MCA_MISC1                                                0xC000200A
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MCA_MISC1_MISC                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_misc1_register;

#define MSR_MCA_MISC2                                                0xC000200B
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MCA_MISC2_MISC                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_misc2_register;

#define MSR_MCA_MISC3                                                0xC000200C
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MCA_MISC3_MISC                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_misc3_register;

#define MSR_MCA_MISC4                                                0xC000200D
typedef union {
  struct {
    uint64_t misc                                                    : 64;
#define MSR_MCA_MISC4_MISC                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_misc4_register;

#define MSR_MCA_SYND1                                                0xC000200E
typedef union {
  struct {
    uint64_t syndrome                                                : 64;
#define MSR_MCA_SYND1_SYNDROME                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_synd1_register;

#define MSR_MCA_SYND2                                                0xC000200F
typedef union {
  struct {
    uint64_t syndrome                                                : 64;
#define MSR_MCA_SYND2_SYNDROME                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_mca_synd2_register;

#define MSR_PERFEVTSEL0                                              0xC0010000
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL0_EVENT_SELECT_7_0                             0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL0_UNIT_MASK                                    0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL0_USR                                          0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL0_OS                                           0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL0_EDGE                                         0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL0_INT                                          0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL0_EN                                           0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL0_INV                                          0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL0_CNT_MASK                                     0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL0_EVENT_SELECT_11_8                            0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL0_HG_ONLY                                      0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL0_PREC_RET                                     0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel0_register;

#define MSR_PERFEVTSEL1                                              0xC0010001
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL1_EVENT_SELECT_7_0                             0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL1_UNIT_MASK                                    0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL1_USR                                          0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL1_OS                                           0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL1_EDGE                                         0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL1_INT                                          0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL1_EN                                           0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL1_INV                                          0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL1_CNT_MASK                                     0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL1_EVENT_SELECT_11_8                            0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL1_HG_ONLY                                      0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL1_PREC_RET                                     0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel1_register;

#define MSR_PERFEVTSEL2                                              0xC0010002
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL2_EVENT_SELECT_7_0                             0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL2_UNIT_MASK                                    0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL2_USR                                          0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL2_OS                                           0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL2_EDGE                                         0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL2_INT                                          0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL2_EN                                           0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL2_INV                                          0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL2_CNT_MASK                                     0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL2_EVENT_SELECT_11_8                            0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL2_HG_ONLY                                      0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL2_PREC_RET                                     0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel2_register;

#define MSR_PERFEVTSEL3                                              0xC0010003
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL3_EVENT_SELECT_7_0                             0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL3_UNIT_MASK                                    0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL3_USR                                          0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL3_OS                                           0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL3_EDGE                                         0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL3_INT                                          0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL3_EN                                           0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL3_INV                                          0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL3_CNT_MASK                                     0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL3_EVENT_SELECT_11_8                            0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL3_HG_ONLY                                      0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL3_PREC_RET                                     0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel3_register;

#define MSR_PERFCTR0                                                 0xC0010004
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR0_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr0_register;

#define MSR_PERFCTR1                                                 0xC0010005
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR1_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr1_register;

#define MSR_PERFCTR2                                                 0xC0010006
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR2_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr2_register;

#define MSR_PERFCTR3                                                 0xC0010007
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR3_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr3_register;

#define MSR_SYSCFG                                                   0xC0010010
typedef union {
  struct {
    uint64_t reserved_1                                              : 18;
    uint64_t mfde                                                    : 1;
#define MSR_SYSCFG_MFDE                                              0x40000
    uint64_t mfdm                                                    : 1;
#define MSR_SYSCFG_MFDM                                              0x80000
    uint64_t mvdm                                                    : 1;
#define MSR_SYSCFG_MVDM                                              0x100000
    uint64_t tom2                                                    : 1;
#define MSR_SYSCFG_TOM2                                              0x200000
    uint64_t fwb                                                     : 1;
#define MSR_SYSCFG_FWB                                               0x400000
    uint64_t meme                                                    : 1;
#define MSR_SYSCFG_MEME                                              0x800000
    uint64_t snpe                                                    : 1;
#define MSR_SYSCFG_SNPE                                              0x1000000
    uint64_t vmple                                                   : 1;
#define MSR_SYSCFG_VMPLE                                             0x2000000
    uint64_t hmke                                                    : 1;
#define MSR_SYSCFG_HMKE                                              0x4000000
    uint64_t reserved_2                                              : 37;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 18;
        uint32_t mfde                                                : 1;
        uint32_t mfdm                                                : 1;
        uint32_t mvdm                                                : 1;
        uint32_t tom2                                                : 1;
        uint32_t fwb                                                 : 1;
        uint32_t meme                                                : 1;
        uint32_t snpe                                                : 1;
        uint32_t vmple                                               : 1;
        uint32_t hmke                                                : 1;
        uint32_t reserved_2                                          : 5;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_syscfg_register;

#define MSR_HWCR                                                     0xC0010015
typedef union {
  struct {
    uint64_t smm_lock                                                : 1;
#define MSR_HWCR_SMM_LOCK                                            0x01
    uint64_t reserved_1                                              : 24;
    uint64_t cpb_dis                                                 : 1;
#define MSR_HWCR_CPB_DIS                                             0x2000000
    uint64_t reserved_2                                              : 4;
    uint64_t ir_perf_en                                              : 1;
#define MSR_HWCR_IR_PERF_EN                                          0x40000000
    uint64_t reserved_3                                              : 2;
    uint64_t smm_pg_cfg_lock                                         : 1;
#define MSR_HWCR_SMM_PG_CFG_LOCK                                     0x200000000
    uint64_t downgrade_fp512to_fp256                                 : 1;
#define MSR_HWCR_DOWNGRADE_FP512TO_FP256                             0x400000000
    uint64_t cpuid_user_dis                                          : 1;
#define MSR_HWCR_CPUID_USER_DIS                                      0x800000000
    uint64_t reserved_4                                              : 4;
    uint64_t report_same_fp_width                                    : 1;
#define MSR_HWCR_REPORT_SAME_FP_WIDTH                                0x10000000000
    uint64_t reserved_5                                              : 23;
  };

  struct {
    union {
      struct {
        uint32_t smm_lock                                            : 1;
        uint32_t reserved_1                                          : 24;
        uint32_t cpb_dis                                             : 1;
        uint32_t reserved_2                                          : 4;
        uint32_t ir_perf_en                                          : 1;
        uint32_t reserved_3                                          : 1;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 1;
        uint32_t smm_pg_cfg_lock                                     : 1;
        uint32_t downgrade_fp512to_fp256                             : 1;
        uint32_t cpuid_user_dis                                      : 1;
        uint32_t reserved_2                                          : 4;
        uint32_t report_same_fp_width                                : 1;
        uint32_t reserved_3                                          : 23;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_hwcr_register;

#define MSR_IORRBASE0                                                0xC0010016
typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t wr                                                      : 1;
#define MSR_IORRBASE0_WR                                             0x08
    uint64_t rd                                                      : 1;
#define MSR_IORRBASE0_RD                                             0x10
    uint64_t reserved_2                                              : 7;
    uint64_t phys_base                                               : 40;
#define MSR_IORRBASE0_PHYS_BASE                                      0xFFFFFFFFFF000
    uint64_t reserved_3                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 3;
        uint32_t wr                                                  : 1;
        uint32_t rd                                                  : 1;
        uint32_t reserved_2                                          : 27;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_iorrbase0_register;

#define MSR_IORRMASK0                                                0xC0010017
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_IORRMASK0_V                                              0x800
    uint64_t phys_mask                                               : 40;
#define MSR_IORRMASK0_PHYS_MASK                                      0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_iorrmask0_register;

#define MSR_IORRBASE1                                                0xC0010018
typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t wr                                                      : 1;
#define MSR_IORRBASE1_WR                                             0x08
    uint64_t rd                                                      : 1;
#define MSR_IORRBASE1_RD                                             0x10
    uint64_t reserved_2                                              : 7;
    uint64_t phys_base                                               : 40;
#define MSR_IORRBASE1_PHYS_BASE                                      0xFFFFFFFFFF000
    uint64_t reserved_3                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 3;
        uint32_t wr                                                  : 1;
        uint32_t rd                                                  : 1;
        uint32_t reserved_2                                          : 27;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_iorrbase1_register;

#define MSR_IORRMASK1                                                0xC0010019
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
#define MSR_IORRMASK1_V                                              0x800
    uint64_t phys_mask                                               : 40;
#define MSR_IORRMASK1_PHYS_MASK                                      0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
        uint32_t reserved_2                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_iorrmask1_register;

#define MSR_TOP_MEM                                                  0xC001001A
typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t tom                                                     : 29;
#define MSR_TOP_MEM_TOM                                              0xFFFFFFF800000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_top_mem_register;

#define MSR_TOP_MEM2                                                 0xC001001D
typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t tom                                                     : 29;
#define MSR_TOP_MEM2_TOM                                             0xFFFFFFF800000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_top_mem2_register;

#define MSR_PROCESSOR_NAME_STRING                                    0xC0010030
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PROCESSOR_NAME_STRING_VALUE                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_processor_name_string_register;

#define MSR_PROCESSOR_NAME_STRING_C0010031                           0xC0010031
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PROCESSOR_NAME_STRING_C0010031_VALUE                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_processor_name_string_c0010031_register;

#define MSR_PROCESSOR_NAME_STRING_C0010032                           0xC0010032
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PROCESSOR_NAME_STRING_C0010032_VALUE                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_processor_name_string_c0010032_register;

#define MSR_PROCESSOR_NAME_STRING_C0010033                           0xC0010033
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PROCESSOR_NAME_STRING_C0010033_VALUE                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_processor_name_string_c0010033_register;

#define MSR_PROCESSOR_NAME_STRING_C0010034                           0xC0010034
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PROCESSOR_NAME_STRING_C0010034_VALUE                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_processor_name_string_c0010034_register;

#define MSR_PROCESSOR_NAME_STRING_C0010035                           0xC0010035
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PROCESSOR_NAME_STRING_C0010035_VALUE                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_processor_name_string_c0010035_register;

#define MSR_SMI_TRIGGER_IO_CYCLE                                     0xC0010056
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_SMI_TRIGGER_IO_CYCLE_VALUE                               0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_smi_trigger_io_cycle_register;

#define MSR_P_STATE_CURRENT_LIMIT                                    0xC0010061
typedef union {
  struct {
    uint64_t cur_pstate_limit                                        : 4;
#define MSR_P_STATE_CURRENT_LIMIT_CUR_PSTATE_LIMIT                   0x0F
    uint64_t pstate_max_val                                          : 4;
#define MSR_P_STATE_CURRENT_LIMIT_PSTATE_MAX_VAL                     0xF0
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t cur_pstate_limit                                    : 4;
        uint32_t pstate_max_val                                      : 4;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_p_state_current_limit_register;

#define MSR_P_STATE_CONTROL                                          0xC0010062
typedef union {
  struct {
    uint64_t pstate_cmd                                              : 4;
#define MSR_P_STATE_CONTROL_PSTATE_CMD                               0x0F
    uint64_t reserved_1                                              : 60;
  };

  struct {
    union {
      struct {
        uint32_t pstate_cmd                                          : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_p_state_control_register;

#define MSR_P_STATE_STATUS                                           0xC0010063
typedef union {
  struct {
    uint64_t cur_pstate                                              : 4;
#define MSR_P_STATE_STATUS_CUR_PSTATE                                0x0F
    uint64_t reserved_1                                              : 60;
  };

  struct {
    union {
      struct {
        uint32_t cur_pstate                                          : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_p_state_status_register;

#define MSR_CPU_WATCHDOG_TIMER                                       0xC0010074
typedef union {
  struct {
    uint64_t en                                                      : 1;
#define MSR_CPU_WATCHDOG_TIMER_EN                                    0x01
    uint64_t tb                                                      : 2;
#define MSR_CPU_WATCHDOG_TIMER_TB                                    0x06
    uint64_t cs                                                      : 4;
#define MSR_CPU_WATCHDOG_TIMER_CS                                    0x78
    uint64_t reserved_1                                              : 57;
  };

  struct {
    union {
      struct {
        uint32_t en                                                  : 1;
        uint32_t tb                                                  : 2;
        uint32_t cs                                                  : 4;
        uint32_t reserved_1                                          : 25;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cpu_watchdog_timer_register;

#define MSR_SMBASE                                                   0xC0010111
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_SMBASE_VALUE                                             0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_smbase_register;

#define MSR_SMM_ADDR                                                 0xC0010112
typedef union {
  struct {
    uint64_t reserved_1                                              : 17;
    uint64_t base                                                    : 35;
#define MSR_SMM_ADDR_BASE                                            0xFFFFFFFFE0000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_smm_addr_register;

#define MSR_SMM_MASK                                                 0xC0010113
typedef union {
  struct {
    uint64_t ae                                                      : 1;
#define MSR_SMM_MASK_AE                                              0x01
    uint64_t te                                                      : 1;
#define MSR_SMM_MASK_TE                                              0x02
    uint64_t reserved_1                                              : 15;
    uint64_t mask                                                    : 35;
#define MSR_SMM_MASK_MASK                                            0xFFFFFFFFE0000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t ae                                                  : 1;
        uint32_t te                                                  : 1;
        uint32_t reserved_1                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_smm_mask_register;

#define MSR_VM_CR                                                    0xC0010114
typedef union {
  struct {
    uint64_t dpd                                                     : 1;
#define MSR_VM_CR_DPD                                                0x01
    uint64_t r_init                                                  : 1;
#define MSR_VM_CR_R_INIT                                             0x02
    uint64_t dis_a20m                                                : 1;
#define MSR_VM_CR_DIS_A20M                                           0x04
    uint64_t lock                                                    : 1;
#define MSR_VM_CR_LOCK                                               0x08
    uint64_t svmdis                                                  : 1;
#define MSR_VM_CR_SVMDIS                                             0x10
    uint64_t reserved_1                                              : 59;
  };

  struct {
    union {
      struct {
        uint32_t dpd                                                 : 1;
        uint32_t r_init                                              : 1;
        uint32_t dis_a20m                                            : 1;
        uint32_t lock                                                : 1;
        uint32_t svmdis                                              : 1;
        uint32_t reserved_1                                          : 27;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_vm_cr_register;

#define MSR_IGNNE                                                    0xC0010115
typedef union {
  struct {
    uint64_t ignne                                                   : 1;
#define MSR_IGNNE_IGNNE                                              0x01
    uint64_t reserved_1                                              : 63;
  };

  struct {
    union {
      struct {
        uint32_t ignne                                               : 1;
        uint32_t reserved_1                                          : 31;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ignne_register;

#define MSR_SMM_CTL                                                  0xC0010116
typedef union {
  struct {
    uint64_t dismiss                                                 : 1;
#define MSR_SMM_CTL_DISMISS                                          0x01
    uint64_t enter                                                   : 1;
#define MSR_SMM_CTL_ENTER                                            0x02
    uint64_t smi_cycle                                               : 1;
#define MSR_SMM_CTL_SMI_CYCLE                                        0x04
    uint64_t exit                                                    : 1;
#define MSR_SMM_CTL_EXIT                                             0x08
    uint64_t rsm_cycle                                               : 1;
#define MSR_SMM_CTL_RSM_CYCLE                                        0x10
    uint64_t reserved_1                                              : 59;
  };

  struct {
    union {
      struct {
        uint32_t dismiss                                             : 1;
        uint32_t enter                                               : 1;
        uint32_t smi_cycle                                           : 1;
        uint32_t exit                                                : 1;
        uint32_t rsm_cycle                                           : 1;
        uint32_t reserved_1                                          : 27;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_smm_ctl_register;

#define MSR_VM_HSAVE_PA                                              0xC0010117
typedef union {
  struct {
    uint64_t reserved_1                                              : 12;
    uint64_t hsave_pa                                                : 40;
#define MSR_VM_HSAVE_PA_HSAVE_PA                                     0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_vm_hsave_pa_register;

#define MSR_SVM_KEY                                                  0xC0010118
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_SVM_KEY_VALUE                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_svm_key_register;

#define MSR_SMM_KEY                                                  0xC0010119
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_SMM_KEY_VALUE                                            0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_smm_key_register;

#define MSR_LOCAL_SMI_STATUS                                         0xC001011A
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_LOCAL_SMI_STATUS_VALUE                                   0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_local_smi_status_register;

#define MSR_DOORBELL_REGISTER                                        0xC001011B
typedef union {
  struct {
    uint64_t physical_apicid                                         : 32;
#define MSR_DOORBELL_REGISTER_PHYSICAL_APICID                        0xFFFFFFFF
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t physical_apicid                                     : 32;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_doorbell_register_register;

#define MSR_VMPAGE_FLUSH                                             0xC001011E
typedef union {
  struct {
    uint64_t asid                                                    : 12;
#define MSR_VMPAGE_FLUSH_ASID                                        0xFFF
    uint64_t virtual_address                                         : 52;
#define MSR_VMPAGE_FLUSH_VIRTUAL_ADDRESS                             0xFFFFFFFFFFFFF000
  };

  struct {
    union {
      struct {
        uint32_t asid                                                : 12;
        uint32_t reserved_1                                          : 20;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_vmpage_flush_register;

#define MSR_VIRT_SPEC_CTRL                                           0xC001011F
typedef union {
  struct {
    uint64_t reserved_1                                              : 2;
    uint64_t ssbd                                                    : 1;
#define MSR_VIRT_SPEC_CTRL_SSBD                                      0x04
    uint64_t reserved_2                                              : 61;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 2;
        uint32_t ssbd                                                : 1;
        uint32_t reserved_2                                          : 29;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_virt_spec_ctrl_register;

#define MSR_GHCB                                                     0xC0010130
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_GHCB_VALUE                                               0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ghcb_register;

#define MSR_SEV_STATUS                                               0xC0010131
typedef union {
  struct {
    uint64_t sev_enabled                                             : 1;
#define MSR_SEV_STATUS_SEV_ENABLED                                   0x01
    uint64_t sev_es_enabled                                          : 1;
#define MSR_SEV_STATUS_SEV_ES_ENABLED                                0x02
    uint64_t snp_active                                              : 1;
#define MSR_SEV_STATUS_SNP_ACTIVE                                    0x04
    uint64_t v_tom_active                                            : 1;
#define MSR_SEV_STATUS_V_TOM_ACTIVE                                  0x08
    uint64_t reflect_vc_active                                       : 1;
#define MSR_SEV_STATUS_REFLECT_VC_ACTIVE                             0x10
    uint64_t restricted_injection_active                             : 1;
#define MSR_SEV_STATUS_RESTRICTED_INJECTION_ACTIVE                   0x20
    uint64_t alternate_injection_active                              : 1;
#define MSR_SEV_STATUS_ALTERNATE_INJECTION_ACTIVE                    0x40
    uint64_t debug_virtualization_active                             : 1;
#define MSR_SEV_STATUS_DEBUG_VIRTUALIZATION_ACTIVE                   0x80
    uint64_t prevent_host_ibs_active                                 : 1;
#define MSR_SEV_STATUS_PREVENT_HOST_IBS_ACTIVE                       0x100
    uint64_t snpbtb_isolation_active                                 : 1;
#define MSR_SEV_STATUS_SNPBTB_ISOLATION_ACTIVE                       0x200
    uint64_t vmpl_sss_active                                         : 1;
#define MSR_SEV_STATUS_VMPL_SSS_ACTIVE                               0x400
    uint64_t secure_tsc_active                                       : 1;
#define MSR_SEV_STATUS_SECURE_TSC_ACTIVE                             0x800
    uint64_t vmgexit_parameter_active                                : 1;
#define MSR_SEV_STATUS_VMGEXIT_PARAMETER_ACTIVE                      0x1000
    uint64_t pmc_virtualization_active                               : 1;
#define MSR_SEV_STATUS_PMC_VIRTUALIZATION_ACTIVE                     0x2000
    uint64_t ibs_virtualization_active                               : 1;
#define MSR_SEV_STATUS_IBS_VIRTUALIZATION_ACTIVE                     0x4000
    uint64_t guest_intercept_ctl_active                              : 1;
#define MSR_SEV_STATUS_GUEST_INTERCEPT_CTL_ACTIVE                    0x8000
    uint64_t vmsa_reg_prot_active                                    : 1;
#define MSR_SEV_STATUS_VMSA_REG_PROT_ACTIVE                          0x10000
    uint64_t smt_protection_active                                   : 1;
#define MSR_SEV_STATUS_SMT_PROTECTION_ACTIVE                         0x20000
    uint64_t secure_avic_active                                      : 1;
#define MSR_SEV_STATUS_SECURE_AVIC_ACTIVE                            0x40000
    uint64_t enh_smt_protection_active                               : 1;
#define MSR_SEV_STATUS_ENH_SMT_PROTECTION_ACTIVE                     0x80000
    uint64_t reserved_1                                              : 3;
    uint64_t ibpb_on_entry_active                                    : 1;
#define MSR_SEV_STATUS_IBPB_ON_ENTRY_ACTIVE                          0x800000
    uint64_t reserved_2                                              : 40;
  };

  struct {
    union {
      struct {
        uint32_t sev_enabled                                         : 1;
        uint32_t sev_es_enabled                                      : 1;
        uint32_t snp_active                                          : 1;
        uint32_t v_tom_active                                        : 1;
        uint32_t reflect_vc_active                                   : 1;
        uint32_t restricted_injection_active                         : 1;
        uint32_t alternate_injection_active                          : 1;
        uint32_t debug_virtualization_active                         : 1;
        uint32_t prevent_host_ibs_active                             : 1;
        uint32_t snpbtb_isolation_active                             : 1;
        uint32_t vmpl_sss_active                                     : 1;
        uint32_t secure_tsc_active                                   : 1;
        uint32_t vmgexit_parameter_active                            : 1;
        uint32_t pmc_virtualization_active                           : 1;
        uint32_t ibs_virtualization_active                           : 1;
        uint32_t guest_intercept_ctl_active                          : 1;
        uint32_t vmsa_reg_prot_active                                : 1;
        uint32_t smt_protection_active                               : 1;
        uint32_t secure_avic_active                                  : 1;
        uint32_t enh_smt_protection_active                           : 1;
        uint32_t reserved_1                                          : 3;
        uint32_t ibpb_on_entry_active                                : 1;
        uint32_t reserved_2                                          : 8;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_sev_status_register;

#define MSR_RMP_BASE                                                 0xC0010132
typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MSR_RMP_BASE_ADDRESS                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_rmp_base_register;

#define MSR_RMP_END                                                  0xC0010133
typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MSR_RMP_END_ADDRESS                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_rmp_end_register;

#define MSR_GUEST_TSC_FREQ                                           0xC0010134
typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MSR_GUEST_TSC_FREQ_ADDRESS                                   0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_guest_tsc_freq_register;

#define MSR_VIRTUAL_TOM                                              0xC0010135
typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MSR_VIRTUAL_TOM_ADDRESS                                      0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_virtual_tom_register;

#define MSR_SEGMENTED_RMP_CFG                                        0xC0010136
typedef union {
  struct {
    uint64_t seg_rmp_en                                              : 1;
#define MSR_SEGMENTED_RMP_CFG_SEG_RMP_EN                             0x01
    uint64_t reserved_1                                              : 7;
    uint64_t rmp_seg_size                                            : 6;
#define MSR_SEGMENTED_RMP_CFG_RMP_SEG_SIZE                           0x3F00
    uint64_t reserved_2                                              : 50;
  };

  struct {
    union {
      struct {
        uint32_t seg_rmp_en                                          : 1;
        uint32_t reserved_1                                          : 7;
        uint32_t rmp_seg_size                                        : 6;
        uint32_t reserved_2                                          : 18;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_segmented_rmp_cfg_register;

#define MSR_IDLE_WAKEUP_ICR                                          0xC0010137
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_IDLE_WAKEUP_ICR_VALUE                                    0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_idle_wakeup_icr_register;

#define MSR_SECURE_AVIC_CTRL                                         0xC0010138
typedef union {
  struct {
    uint64_t secure_avic_en                                          : 1;
#define MSR_SECURE_AVIC_CTRL_SECURE_AVIC_EN                          0x01
    uint64_t allowed_nmi                                             : 1;
#define MSR_SECURE_AVIC_CTRL_ALLOWED_NMI                             0x02
    uint64_t reserved_1                                              : 10;
    uint64_t guest_apic_backing_page_ptr                             : 40;
#define MSR_SECURE_AVIC_CTRL_GUEST_APIC_BACKING_PAGE_PTR             0xFFFFFFFFFF000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t secure_avic_en                                      : 1;
        uint32_t allowed_nmi                                         : 1;
        uint32_t reserved_1                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_secure_avic_ctrl_register;

#define MSR_RMPOPT_BASE                                              0xC0010139
typedef union {
  struct {
    uint64_t rmpopt_en                                               : 1;
#define MSR_RMPOPT_BASE_RMPOPT_EN                                    0x01
    uint64_t rmpopt_table_size                                       : 22;
#define MSR_RMPOPT_BASE_RMPOPT_TABLE_SIZE                            0x7FFFFE
    uint64_t reserved_1                                              : 7;
    uint64_t rmpopt_base_addr                                        : 22;
#define MSR_RMPOPT_BASE_RMPOPT_BASE_ADDR                             0xFFFFFC0000000
    uint64_t reserved_2                                              : 12;
  };

  struct {
    union {
      struct {
        uint32_t rmpopt_en                                           : 1;
        uint32_t rmpopt_table_size                                   : 22;
        uint32_t reserved_1                                          : 9;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_rmpopt_base_register;

#define MSR_VCPU_ID                                                  0xC001013A
typedef union {
  struct {
    uint64_t address                                                 : 64;
#define MSR_VCPU_ID_ADDRESS                                          0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_vcpu_id_register;

#define MSR_OSVW_ID_LENGTH                                           0xC0010140
typedef union {
  struct {
    uint64_t osvw_id_length                                          : 16;
#define MSR_OSVW_ID_LENGTH_OSVW_ID_LENGTH                            0xFFFF
    uint64_t reserved_1                                              : 48;
  };

  struct {
    union {
      struct {
        uint32_t osvw_id_length                                      : 16;
        uint32_t reserved_1                                          : 16;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_osvw_id_length_register;

#define MSR_OSVW_STATUS                                              0xC0010141
typedef union {
  struct {
    uint64_t osvw_e                                                  : 64;
#define MSR_OSVW_STATUS_OSVW_E                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_osvw_status_register;

#define MSR_PERFEVTSEL0_C0010200                                     0xC0010200
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL0_C0010200_EVENT_SELECT_7_0                    0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL0_C0010200_UNIT_MASK                           0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL0_C0010200_USR                                 0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL0_C0010200_OS                                  0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL0_C0010200_EDGE                                0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL0_C0010200_INT                                 0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL0_C0010200_EN                                  0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL0_C0010200_INV                                 0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL0_C0010200_CNT_MASK                            0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL0_C0010200_EVENT_SELECT_11_8                   0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL0_C0010200_HG_ONLY                             0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL0_C0010200_PREC_RET                            0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel0_c0010200_register;

#define MSR_PERFCTR0_C0010201                                        0xC0010201
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR0_C0010201_COUNT                                  0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr0_c0010201_register;

#define MSR_PERFEVTSEL1_C0010202                                     0xC0010202
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL1_C0010202_EVENT_SELECT_7_0                    0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL1_C0010202_UNIT_MASK                           0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL1_C0010202_USR                                 0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL1_C0010202_OS                                  0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL1_C0010202_EDGE                                0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL1_C0010202_INT                                 0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL1_C0010202_EN                                  0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL1_C0010202_INV                                 0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL1_C0010202_CNT_MASK                            0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL1_C0010202_EVENT_SELECT_11_8                   0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL1_C0010202_HG_ONLY                             0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL1_C0010202_PREC_RET                            0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel1_c0010202_register;

#define MSR_PERFCTR1_C0010203                                        0xC0010203
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR1_C0010203_COUNT                                  0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr1_c0010203_register;

#define MSR_PERFEVTSEL2_C0010204                                     0xC0010204
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL2_C0010204_EVENT_SELECT_7_0                    0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL2_C0010204_UNIT_MASK                           0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL2_C0010204_USR                                 0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL2_C0010204_OS                                  0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL2_C0010204_EDGE                                0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL2_C0010204_INT                                 0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL2_C0010204_EN                                  0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL2_C0010204_INV                                 0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL2_C0010204_CNT_MASK                            0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL2_C0010204_EVENT_SELECT_11_8                   0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL2_C0010204_HG_ONLY                             0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL2_C0010204_PREC_RET                            0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel2_c0010204_register;

#define MSR_PERFCTR2_C0010205                                        0xC0010205
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR2_C0010205_COUNT                                  0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr2_c0010205_register;

#define MSR_PERFEVTSEL3_C0010206                                     0xC0010206
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL3_C0010206_EVENT_SELECT_7_0                    0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL3_C0010206_UNIT_MASK                           0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL3_C0010206_USR                                 0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL3_C0010206_OS                                  0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL3_C0010206_EDGE                                0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL3_C0010206_INT                                 0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL3_C0010206_EN                                  0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL3_C0010206_INV                                 0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL3_C0010206_CNT_MASK                            0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL3_C0010206_EVENT_SELECT_11_8                   0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL3_C0010206_HG_ONLY                             0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL3_C0010206_PREC_RET                            0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel3_c0010206_register;

#define MSR_PERFCTR3_C0010207                                        0xC0010207
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR3_C0010207_COUNT                                  0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr3_c0010207_register;

#define MSR_PERFEVTSEL4                                              0xC0010208
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL4_EVENT_SELECT_7_0                             0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL4_UNIT_MASK                                    0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL4_USR                                          0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL4_OS                                           0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL4_EDGE                                         0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL4_INT                                          0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL4_EN                                           0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL4_INV                                          0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL4_CNT_MASK                                     0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL4_EVENT_SELECT_11_8                            0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL4_HG_ONLY                                      0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL4_PREC_RET                                     0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel4_register;

#define MSR_PERFCTR4                                                 0xC0010209
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR4_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr4_register;

#define MSR_PERFEVTSEL5                                              0xC001020A
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_PERFEVTSEL5_EVENT_SELECT_7_0                             0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_PERFEVTSEL5_UNIT_MASK                                    0xFF00
    uint64_t usr                                                     : 1;
#define MSR_PERFEVTSEL5_USR                                          0x10000
    uint64_t os                                                      : 1;
#define MSR_PERFEVTSEL5_OS                                           0x20000
    uint64_t edge                                                    : 1;
#define MSR_PERFEVTSEL5_EDGE                                         0x40000
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
#define MSR_PERFEVTSEL5_INT                                          0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_PERFEVTSEL5_EN                                           0x400000
    uint64_t inv                                                     : 1;
#define MSR_PERFEVTSEL5_INV                                          0x800000
    uint64_t cnt_mask                                                : 8;
#define MSR_PERFEVTSEL5_CNT_MASK                                     0xFF000000
    uint64_t event_select_11_8                                       : 4;
#define MSR_PERFEVTSEL5_EVENT_SELECT_11_8                            0xF00000000
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
#define MSR_PERFEVTSEL5_HG_ONLY                                      0x30000000000
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
#define MSR_PERFEVTSEL5_PREC_RET                                     0x80000000000
    uint64_t reserved_5                                              : 20;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t usr                                                 : 1;
        uint32_t os                                                  : 1;
        uint32_t edge                                                : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t inv                                                 : 1;
        uint32_t cnt_mask                                            : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
        uint32_t reserved_3                                          : 20;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfevtsel5_register;

#define MSR_PERFCTR5                                                 0xC001020B
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_PERFCTR5_COUNT                                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_perfctr5_register;

#define MSR_L2I_PERFEVTSEL0                                          0xC0010230
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_L2I_PERFEVTSEL0_EVENT_SELECT_7_0                         0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_L2I_PERFEVTSEL0_UNIT_MASK                                0xFF00
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
#define MSR_L2I_PERFEVTSEL0_INT                                      0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_L2I_PERFEVTSEL0_EN                                       0x400000
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
#define MSR_L2I_PERFEVTSEL0_EVENT_SELECT_11_8                        0xF00000000
    uint64_t reserved_4                                              : 28;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t reserved_1                                          : 4;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t reserved_3                                          : 9;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfevtsel0_register;

#define MSR_L2I_PERFCTR0                                             0xC0010231
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_L2I_PERFCTR0_COUNT                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfctr0_register;

#define MSR_L2I_PERFEVTSEL1                                          0xC0010232
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_L2I_PERFEVTSEL1_EVENT_SELECT_7_0                         0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_L2I_PERFEVTSEL1_UNIT_MASK                                0xFF00
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
#define MSR_L2I_PERFEVTSEL1_INT                                      0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_L2I_PERFEVTSEL1_EN                                       0x400000
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
#define MSR_L2I_PERFEVTSEL1_EVENT_SELECT_11_8                        0xF00000000
    uint64_t reserved_4                                              : 28;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t reserved_1                                          : 4;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t reserved_3                                          : 9;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfevtsel1_register;

#define MSR_L2I_PERFCTR1                                             0xC0010233
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_L2I_PERFCTR1_COUNT                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfctr1_register;

#define MSR_L2I_PERFEVTSEL2                                          0xC0010234
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_L2I_PERFEVTSEL2_EVENT_SELECT_7_0                         0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_L2I_PERFEVTSEL2_UNIT_MASK                                0xFF00
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
#define MSR_L2I_PERFEVTSEL2_INT                                      0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_L2I_PERFEVTSEL2_EN                                       0x400000
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
#define MSR_L2I_PERFEVTSEL2_EVENT_SELECT_11_8                        0xF00000000
    uint64_t reserved_4                                              : 28;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t reserved_1                                          : 4;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t reserved_3                                          : 9;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfevtsel2_register;

#define MSR_L2I_PERFCTR2                                             0xC0010235
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_L2I_PERFCTR2_COUNT                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfctr2_register;

#define MSR_L2I_PERFEVTSEL3                                          0xC0010236
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_L2I_PERFEVTSEL3_EVENT_SELECT_7_0                         0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_L2I_PERFEVTSEL3_UNIT_MASK                                0xFF00
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
#define MSR_L2I_PERFEVTSEL3_INT                                      0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_L2I_PERFEVTSEL3_EN                                       0x400000
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
#define MSR_L2I_PERFEVTSEL3_EVENT_SELECT_11_8                        0xF00000000
    uint64_t reserved_4                                              : 28;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t reserved_1                                          : 4;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t reserved_3                                          : 9;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfevtsel3_register;

#define MSR_L2I_PERFCTR3                                             0xC0010237
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_L2I_PERFCTR3_COUNT                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l2i_perfctr3_register;

#define MSR_NB_PERFEVTSELI_I_0_15                                    0xC0010240
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
#define MSR_NB_PERFEVTSELI_I_0_15_EVENT_SELECT_7_0                   0xFF
    uint64_t unit_mask                                               : 8;
#define MSR_NB_PERFEVTSELI_I_0_15_UNIT_MASK                          0xFF00
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
#define MSR_NB_PERFEVTSELI_I_0_15_INT                                0x100000
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
#define MSR_NB_PERFEVTSELI_I_0_15_EN                                 0x400000
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
#define MSR_NB_PERFEVTSELI_I_0_15_EVENT_SELECT_11_8                  0xF00000000
    uint64_t reserved_4                                              : 28;
  };

  struct {
    union {
      struct {
        uint32_t event_select_7_0                                    : 8;
        uint32_t unit_mask                                           : 8;
        uint32_t reserved_1                                          : 4;
        uint32_t int_                                                : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t en                                                  : 1;
        uint32_t reserved_3                                          : 9;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_nb_perfevtseli_i_0_15_register;

#define MSR_NB_PERFCTRI_I_0_15                                       0xC0010241
typedef union {
  struct {
    uint64_t count                                                   : 64;
#define MSR_NB_PERFCTRI_I_0_15_COUNT                                 0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_nb_perfctri_i_0_15_register;

#define MSR_CPPC_CAPABILITY_1                                        0xC00102B0
typedef union {
  struct {
    uint64_t lowest_perf                                             : 8;
#define MSR_CPPC_CAPABILITY_1_LOWEST_PERF                            0xFF
    uint64_t low_non_lin_perf                                        : 8;
#define MSR_CPPC_CAPABILITY_1_LOW_NON_LIN_PERF                       0xFF00
    uint64_t nominal_perf                                            : 8;
#define MSR_CPPC_CAPABILITY_1_NOMINAL_PERF                           0xFF0000
    uint64_t highest_perf                                            : 8;
#define MSR_CPPC_CAPABILITY_1_HIGHEST_PERF                           0xFF000000
    uint64_t floor_perf_cnt                                          : 8;
#define MSR_CPPC_CAPABILITY_1_FLOOR_PERF_CNT                         0xFF00000000
    uint64_t reserved_1                                              : 24;
  };

  struct {
    union {
      struct {
        uint32_t lowest_perf                                         : 8;
        uint32_t low_non_lin_perf                                    : 8;
        uint32_t nominal_perf                                        : 8;
        uint32_t highest_perf                                        : 8;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t floor_perf_cnt                                      : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cppc_capability_1_register;

#define MSR_CPPC_ENABLE                                              0xC00102B1
typedef union {
  struct {
    uint64_t cppc_en                                                 : 1;
#define MSR_CPPC_ENABLE_CPPC_EN                                      0x01
    uint64_t reserved_1                                              : 63;
  };

  struct {
    union {
      struct {
        uint32_t cppc_en                                             : 1;
        uint32_t reserved_1                                          : 31;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cppc_enable_register;

#define MSR_CPPC_CAPABILITY_2                                        0xC00102B2
typedef union {
  struct {
    uint64_t max_perf                                                : 8;
#define MSR_CPPC_CAPABILITY_2_MAX_PERF                               0xFF
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t max_perf                                            : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cppc_capability_2_register;

#define MSR_CPPC_REQUEST                                             0xC00102B3
typedef union {
  struct {
    uint64_t max_perf                                                : 8;
#define MSR_CPPC_REQUEST_MAX_PERF                                    0xFF
    uint64_t min_perf                                                : 8;
#define MSR_CPPC_REQUEST_MIN_PERF                                    0xFF00
    uint64_t des_perf                                                : 8;
#define MSR_CPPC_REQUEST_DES_PERF                                    0xFF0000
    uint64_t energy_perf_pref                                        : 8;
#define MSR_CPPC_REQUEST_ENERGY_PERF_PREF                            0xFF000000
    uint64_t reserved_1                                              : 32;
  };

  struct {
    union {
      struct {
        uint32_t max_perf                                            : 8;
        uint32_t min_perf                                            : 8;
        uint32_t des_perf                                            : 8;
        uint32_t energy_perf_pref                                    : 8;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cppc_request_register;

#define MSR_CPPC_STATUS                                              0xC00102B4
typedef union {
  struct {
    uint64_t reserved_1                                              : 1;
    uint64_t min_ex                                                  : 1;
#define MSR_CPPC_STATUS_MIN_EX                                       0x02
    uint64_t reserved_2                                              : 62;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 1;
        uint32_t min_ex                                              : 1;
        uint32_t reserved_2                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cppc_status_register;

#define MSR_CPPC_REQUEST_2                                           0xC00102B5
typedef union {
  struct {
    uint64_t floor_perf                                              : 8;
#define MSR_CPPC_REQUEST_2_FLOOR_PERF                                0xFF
    uint64_t reserved_1                                              : 56;
  };

  struct {
    union {
      struct {
        uint32_t floor_perf                                          : 8;
        uint32_t reserved_1                                          : 24;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_cppc_request_2_register;

#define MSR_LASTBRANCHSTACKFROMIP                                    0xC0010300
typedef union {
  struct {
    uint64_t branch_from_ip                                          : 57;
#define MSR_LASTBRANCHSTACKFROMIP_BRANCH_FROM_IP                     0x1FFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 6;
    uint64_t m                                                       : 1;
#define MSR_LASTBRANCHSTACKFROMIP_M                                  0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t m                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastbranchstackfromip_register;

#define MSR_LASTBRANCHSTACKTOIP                                      0xC0010301
typedef union {
  struct {
    uint64_t branch_to_ip                                            : 57;
#define MSR_LASTBRANCHSTACKTOIP_BRANCH_TO_IP                         0x1FFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 5;
    uint64_t spec                                                    : 1;
#define MSR_LASTBRANCHSTACKTOIP_SPEC                                 0x4000000000000000
    uint64_t v                                                       : 1;
#define MSR_LASTBRANCHSTACKTOIP_V                                    0x8000000000000000
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 30;
        uint32_t spec                                                : 1;
        uint32_t v                                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_lastbranchstacktoip_register;

#define MSR_IBSMEMCTL                                                0xC0010380
typedef union {
  struct {
    uint64_t ibs_mem_max_cnt_19_4                                    : 16;
#define MSR_IBSMEMCTL_IBS_MEM_MAX_CNT_19_4                           0xFFFF
    uint64_t ibs_mem_l3miss_only                                     : 1;
#define MSR_IBSMEMCTL_IBS_MEM_L3MISS_ONLY                            0x10000
    uint64_t ibs_mem_en                                              : 1;
#define MSR_IBSMEMCTL_IBS_MEM_EN                                     0x20000
    uint64_t ibs_mem_val                                             : 1;
#define MSR_IBSMEMCTL_IBS_MEM_VAL                                    0x40000
    uint64_t ibs_mem_cnt_ctl                                         : 1;
#define MSR_IBSMEMCTL_IBS_MEM_CNT_CTL                                0x80000
    uint64_t ibs_mem_max_cnt_26_20                                   : 7;
#define MSR_IBSMEMCTL_IBS_MEM_MAX_CNT_26_20                          0x7F00000
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_cur_cnt_26_0                                    : 27;
#define MSR_IBSMEMCTL_IBS_MEM_CUR_CNT_26_0                           0x7FFFFFF00000000
    uint64_t ibs_mem_lat_thrsh                                       : 4;
#define MSR_IBSMEMCTL_IBS_MEM_LAT_THRSH                              0x7800000000000000
    uint64_t ibs_mem_lat_flt_en                                      : 1;
#define MSR_IBSMEMCTL_IBS_MEM_LAT_FLT_EN                             0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t ibs_mem_max_cnt_19_4                                : 16;
        uint32_t ibs_mem_l3miss_only                                 : 1;
        uint32_t ibs_mem_en                                          : 1;
        uint32_t ibs_mem_val                                         : 1;
        uint32_t ibs_mem_cnt_ctl                                     : 1;
        uint32_t ibs_mem_max_cnt_26_20                               : 7;
        uint32_t reserved_1                                          : 5;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t ibs_mem_cur_cnt_26_0                                : 27;
        uint32_t ibs_mem_lat_thrsh                                   : 4;
        uint32_t ibs_mem_lat_flt_en                                  : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemctl_register;

#define MSR_IBSMEMCTL2                                               0xC0010381
typedef union {
  struct {
    uint64_t ibs_mem_dis                                             : 1;
#define MSR_IBSMEMCTL2_IBS_MEM_DIS                                   0x01
    uint64_t ibs_mem_excl_rip63eq0                                   : 1;
#define MSR_IBSMEMCTL2_IBS_MEM_EXCL_RIP63EQ0                         0x02
    uint64_t ibs_mem_excl_rip63eq1                                   : 1;
#define MSR_IBSMEMCTL2_IBS_MEM_EXCL_RIP63EQ1                         0x04
    uint64_t ibs_mem_strm_st_filter                                  : 1;
#define MSR_IBSMEMCTL2_IBS_MEM_STRM_ST_FILTER                        0x08
    uint64_t reserved_1                                              : 60;
  };

  struct {
    union {
      struct {
        uint32_t ibs_mem_dis                                         : 1;
        uint32_t ibs_mem_excl_rip63eq0                               : 1;
        uint32_t ibs_mem_excl_rip63eq1                               : 1;
        uint32_t ibs_mem_strm_st_filter                              : 1;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemctl2_register;

#define MSR_IBSMEMDATA2                                              0xC0010382
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_IBSMEMDATA2_VALUE                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemdata2_register;

#define MSR_IBSMEMDATA3                                              0xC0010383
typedef union {
  struct {
    uint64_t ibs_mem_ld_op                                           : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_LD_OP                                0x01
    uint64_t ibs_mem_st_op                                           : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_ST_OP                                0x02
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_dc_miss                                         : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_DC_MISS                              0x80
    uint64_t ibs_mem_mis_acc                                         : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_MIS_ACC                              0x100
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_mem_wc_mem_acc                                      : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_WC_MEM_ACC                           0x2000
    uint64_t ibs_mem_uc_mem_acc                                      : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_UC_MEM_ACC                           0x4000
    uint64_t ibs_mem_locked_op                                       : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_LOCKED_OP                            0x8000
    uint64_t ibs_mem_miss_no_mab_alloc                               : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_MISS_NO_MAB_ALLOC                    0x10000
    uint64_t ibs_mem_dc_lin_addr_valid                               : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_DC_LIN_ADDR_VALID                    0x20000
    uint64_t ibs_mem_dc_phy_addr_valid                               : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_DC_PHY_ADDR_VALID                    0x40000
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_mem_l2miss                                          : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_L2MISS                               0x100000
    uint64_t ibs_mem_sw_pf                                           : 1;
#define MSR_IBSMEMDATA3_IBS_MEM_SW_PF                                0x200000
    uint64_t ibs_mem_width                                           : 4;
#define MSR_IBSMEMDATA3_IBS_MEM_WIDTH                                0x3C00000
    uint64_t ibs_mem_dc_miss_open_reqs_5_0                           : 6;
#define MSR_IBSMEMDATA3_IBS_MEM_DC_MISS_OPEN_REQS_5_0                0xFC000000
    uint64_t ibs_mem_dc_miss_lat_15_0                                : 16;
#define MSR_IBSMEMDATA3_IBS_MEM_DC_MISS_LAT_15_0                     0xFFFF00000000
    uint64_t reserved_4                                              : 16;
  };

  struct {
    union {
      struct {
        uint32_t ibs_mem_ld_op                                       : 1;
        uint32_t ibs_mem_st_op                                       : 1;
        uint32_t reserved_1                                          : 5;
        uint32_t ibs_mem_dc_miss                                     : 1;
        uint32_t ibs_mem_mis_acc                                     : 1;
        uint32_t reserved_2                                          : 4;
        uint32_t ibs_mem_wc_mem_acc                                  : 1;
        uint32_t ibs_mem_uc_mem_acc                                  : 1;
        uint32_t ibs_mem_locked_op                                   : 1;
        uint32_t ibs_mem_miss_no_mab_alloc                           : 1;
        uint32_t ibs_mem_dc_lin_addr_valid                           : 1;
        uint32_t ibs_mem_dc_phy_addr_valid                           : 1;
        uint32_t reserved_3                                          : 1;
        uint32_t ibs_mem_l2miss                                      : 1;
        uint32_t ibs_mem_sw_pf                                       : 1;
        uint32_t ibs_mem_width                                       : 4;
        uint32_t ibs_mem_dc_miss_open_reqs_5_0                       : 6;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t ibs_mem_dc_miss_lat_15_0                            : 16;
        uint32_t reserved_1                                          : 16;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemdata3_register;

#define MSR_IBSMEMLINAD                                              0xC0010384
typedef union {
  struct {
    uint64_t ibs_mem_lin_ad                                          : 64;
#define MSR_IBSMEMLINAD_IBS_MEM_LIN_AD                               0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemlinad_register;

#define MSR_IBSMEMPHYSAD                                             0xC0010385
typedef union {
  struct {
    uint64_t ibs_mem_phys_ad                                         : 64;
#define MSR_IBSMEMPHYSAD_IBS_MEM_PHYS_AD                             0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemphysad_register;

#define MSR_IBSMEMRIP                                                0xC0010386
typedef union {
  struct {
    uint64_t ibs_mem_rip                                             : 64;
#define MSR_IBSMEMRIP_IBS_MEM_RIP                                    0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsmemrip_register;

#define MSR_IBSBUFFERBASE                                            0xC0010390
typedef union {
  struct {
    uint64_t ibs_buffer_en                                           : 1;
#define MSR_IBSBUFFERBASE_IBS_BUFFER_EN                              0x01
    uint64_t tsc_record_en                                           : 1;
#define MSR_IBSBUFFERBASE_TSC_RECORD_EN                              0x02
    uint64_t reserved_1                                              : 10;
    uint64_t ibs_buffer_lin_addr                                     : 52;
#define MSR_IBSBUFFERBASE_IBS_BUFFER_LIN_ADDR                        0xFFFFFFFFFFFFF000
  };

  struct {
    union {
      struct {
        uint32_t ibs_buffer_en                                       : 1;
        uint32_t tsc_record_en                                       : 1;
        uint32_t reserved_1                                          : 30;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsbufferbase_register;

#define MSR_IBSBUFFERSIZE                                            0xC0010391
typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t ibs_buffer_size                                         : 17;
#define MSR_IBSBUFFERSIZE_IBS_BUFFER_SIZE                            0xFFFF8
    uint64_t reserved_2                                              : 44;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 3;
        uint32_t ibs_buffer_size                                     : 17;
        uint32_t reserved_2                                          : 12;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsbuffersize_register;

#define MSR_IBSBUFFERTAIL                                            0xC0010392
typedef union {
  struct {
    uint64_t ibs_buffer_full                                         : 1;
#define MSR_IBSBUFFERTAIL_IBS_BUFFER_FULL                            0x01
    uint64_t ibs_buffer_fail                                         : 1;
#define MSR_IBSBUFFERTAIL_IBS_BUFFER_FAIL                            0x02
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_buffer_tail                                         : 17;
#define MSR_IBSBUFFERTAIL_IBS_BUFFER_TAIL                            0xFFFF8
    uint64_t reserved_2                                              : 44;
  };

  struct {
    union {
      struct {
        uint32_t ibs_buffer_full                                     : 1;
        uint32_t ibs_buffer_fail                                     : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t ibs_buffer_tail                                     : 17;
        uint32_t reserved_2                                          : 12;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsbuffertail_register;

#define MSR_DR1_ADDR_MASK                                            0xC0011019
typedef union {
  struct {
    uint64_t mask                                                    : 64;
#define MSR_DR1_ADDR_MASK_MASK                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_dr1_addr_mask_register;

#define MSR_DR2_ADDR_MASK                                            0xC001101A
typedef union {
  struct {
    uint64_t mask                                                    : 64;
#define MSR_DR2_ADDR_MASK_MASK                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_dr2_addr_mask_register;

#define MSR_DR3_ADDR_MASK                                            0xC001101B
typedef union {
  struct {
    uint64_t mask                                                    : 64;
#define MSR_DR3_ADDR_MASK_MASK                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_dr3_addr_mask_register;

#define MSR_DR0_ADDR_MASK                                            0xC0011027
typedef union {
  struct {
    uint64_t mask                                                    : 64;
#define MSR_DR0_ADDR_MASK_MASK                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_dr0_addr_mask_register;

#define MSR_IBSFETCHCTL                                              0xC0011030
typedef union {
  struct {
    uint64_t ibs_fetch_max_cnt                                       : 16;
#define MSR_IBSFETCHCTL_IBS_FETCH_MAX_CNT                            0xFFFF
    uint64_t ibs_fetch_cnt                                           : 16;
#define MSR_IBSFETCHCTL_IBS_FETCH_CNT                                0xFFFF0000
    uint64_t ibs_fetch_lat                                           : 16;
#define MSR_IBSFETCHCTL_IBS_FETCH_LAT                                0xFFFF00000000
    uint64_t ibs_fetch_en                                            : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_EN                                 0x1000000000000
    uint64_t ibs_fetch_val                                           : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_VAL                                0x2000000000000
    uint64_t ibs_fetch_comp                                          : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_COMP                               0x4000000000000
    uint64_t ibs_ic_miss                                             : 1;
#define MSR_IBSFETCHCTL_IBS_IC_MISS                                  0x8000000000000
    uint64_t ibs_phy_addr_valid                                      : 1;
#define MSR_IBSFETCHCTL_IBS_PHY_ADDR_VALID                           0x10000000000000
    uint64_t ibs_l1tlb_pg_sz                                         : 2;
#define MSR_IBSFETCHCTL_IBS_L1TLB_PG_SZ                              0x60000000000000
    uint64_t ibs_l1tlb_miss                                          : 1;
#define MSR_IBSFETCHCTL_IBS_L1TLB_MISS                               0x80000000000000
    uint64_t ibs_fetch_l2tlb_miss                                    : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_L2TLB_MISS                         0x100000000000000
    uint64_t ibs_rand_en                                             : 1;
#define MSR_IBSFETCHCTL_IBS_RAND_EN                                  0x200000000000000
    uint64_t ibs_fetch_l2miss                                        : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_L2MISS                             0x400000000000000
    uint64_t ibs_l3miss_only                                         : 1;
#define MSR_IBSFETCHCTL_IBS_L3MISS_ONLY                              0x800000000000000
    uint64_t ibs_fetch_oc_miss                                       : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_OC_MISS                            0x1000000000000000
    uint64_t ibs_fetch_l3miss                                        : 1;
#define MSR_IBSFETCHCTL_IBS_FETCH_L3MISS                             0x2000000000000000
    uint64_t reserved_1                                              : 2;
  };

  struct {
    union {
      struct {
        uint32_t ibs_fetch_max_cnt                                   : 16;
        uint32_t ibs_fetch_cnt                                       : 16;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t ibs_fetch_lat                                       : 16;
        uint32_t ibs_fetch_en                                        : 1;
        uint32_t ibs_fetch_val                                       : 1;
        uint32_t ibs_fetch_comp                                      : 1;
        uint32_t ibs_ic_miss                                         : 1;
        uint32_t ibs_phy_addr_valid                                  : 1;
        uint32_t ibs_l1tlb_pg_sz                                     : 2;
        uint32_t ibs_l1tlb_miss                                      : 1;
        uint32_t ibs_fetch_l2tlb_miss                                : 1;
        uint32_t ibs_rand_en                                         : 1;
        uint32_t ibs_fetch_l2miss                                    : 1;
        uint32_t ibs_l3miss_only                                     : 1;
        uint32_t ibs_fetch_oc_miss                                   : 1;
        uint32_t ibs_fetch_l3miss                                    : 1;
        uint32_t reserved_1                                          : 2;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsfetchctl_register;

#define MSR_IBSFETCHLINAD                                            0xC0011031
typedef union {
  struct {
    uint64_t ibs_fetch_lin_ad                                        : 64;
#define MSR_IBSFETCHLINAD_IBS_FETCH_LIN_AD                           0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsfetchlinad_register;

#define MSR_IBSFETCHPHYSAD                                           0xC0011032
typedef union {
  struct {
    uint64_t ibs_fetch_phys_ad                                       : 52;
#define MSR_IBSFETCHPHYSAD_IBS_FETCH_PHYS_AD                         0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsfetchphysad_register;

#define MSR_IBSOPCTL                                                 0xC0011033
typedef union {
  struct {
    uint64_t ibs_op_max_cnt_19_4                                     : 16;
#define MSR_IBSOPCTL_IBS_OP_MAX_CNT_19_4                             0xFFFF
    uint64_t ibs_op_l3miss_only                                      : 1;
#define MSR_IBSOPCTL_IBS_OP_L3MISS_ONLY                              0x10000
    uint64_t ibs_op_en                                               : 1;
#define MSR_IBSOPCTL_IBS_OP_EN                                       0x20000
    uint64_t ibs_op_val                                              : 1;
#define MSR_IBSOPCTL_IBS_OP_VAL                                      0x40000
    uint64_t ibs_op_cnt_ctl                                          : 1;
#define MSR_IBSOPCTL_IBS_OP_CNT_CTL                                  0x80000
    uint64_t ibs_op_max_cnt_26_20                                    : 7;
#define MSR_IBSOPCTL_IBS_OP_MAX_CNT_26_20                            0x7F00000
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_op_cur_cnt_26_0                                     : 27;
#define MSR_IBSOPCTL_IBS_OP_CUR_CNT_26_0                             0x7FFFFFF00000000
    uint64_t ibs_op_lat_thrsh_3_0                                    : 4;
#define MSR_IBSOPCTL_IBS_OP_LAT_THRSH_3_0                            0x7800000000000000
    uint64_t ibs_op_lat_flt_en                                       : 1;
#define MSR_IBSOPCTL_IBS_OP_LAT_FLT_EN                               0x8000000000000000
  };

  struct {
    union {
      struct {
        uint32_t ibs_op_max_cnt_19_4                                 : 16;
        uint32_t ibs_op_l3miss_only                                  : 1;
        uint32_t ibs_op_en                                           : 1;
        uint32_t ibs_op_val                                          : 1;
        uint32_t ibs_op_cnt_ctl                                      : 1;
        uint32_t ibs_op_max_cnt_26_20                                : 7;
        uint32_t reserved_1                                          : 5;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t ibs_op_cur_cnt_26_0                                 : 27;
        uint32_t ibs_op_lat_thrsh_3_0                                : 4;
        uint32_t ibs_op_lat_flt_en                                   : 1;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsopctl_register;

#define MSR_IBSOPRIP                                                 0xC0011034
typedef union {
  struct {
    uint64_t ibs_op_rip                                              : 64;
#define MSR_IBSOPRIP_IBS_OP_RIP                                      0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsoprip_register;

#define MSR_IBSOPDATA1                                               0xC0011035
typedef union {
  struct {
    uint64_t reserved_1                                              : 34;
    uint64_t ibs_op_return                                           : 1;
#define MSR_IBSOPDATA1_IBS_OP_RETURN                                 0x400000000
    uint64_t ibs_op_brn_taken                                        : 1;
#define MSR_IBSOPDATA1_IBS_OP_BRN_TAKEN                              0x800000000
    uint64_t ibs_op_brn_misp                                         : 1;
#define MSR_IBSOPDATA1_IBS_OP_BRN_MISP                               0x1000000000
    uint64_t ibs_op_brn_ret                                          : 1;
#define MSR_IBSOPDATA1_IBS_OP_BRN_RET                                0x2000000000
    uint64_t ibs_rip_invalid                                         : 1;
#define MSR_IBSOPDATA1_IBS_RIP_INVALID                               0x4000000000
    uint64_t reserved_2                                              : 25;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 2;
        uint32_t ibs_op_return                                       : 1;
        uint32_t ibs_op_brn_taken                                    : 1;
        uint32_t ibs_op_brn_misp                                     : 1;
        uint32_t ibs_op_brn_ret                                      : 1;
        uint32_t ibs_rip_invalid                                     : 1;
        uint32_t reserved_2                                          : 25;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsopdata1_register;

#define MSR_IBSOPDATA2                                               0xC0011036
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_IBSOPDATA2_VALUE                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsopdata2_register;

#define MSR_IBSOPDATA3                                               0xC0011037
typedef union {
  struct {
    uint64_t ibs_ld_op                                               : 1;
#define MSR_IBSOPDATA3_IBS_LD_OP                                     0x01
    uint64_t ibs_st_op                                               : 1;
#define MSR_IBSOPDATA3_IBS_ST_OP                                     0x02
    uint64_t ibs_dc_l1tlb_miss                                       : 1;
#define MSR_IBSOPDATA3_IBS_DC_L1TLB_MISS                             0x04
    uint64_t ibs_dc_l2tlb_miss                                       : 1;
#define MSR_IBSOPDATA3_IBS_DC_L2TLB_MISS                             0x08
    uint64_t ibs_dc_page_size_1_0                                    : 2;
#define MSR_IBSOPDATA3_IBS_DC_PAGE_SIZE_1_0                          0x30
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_dc_miss                                             : 1;
#define MSR_IBSOPDATA3_IBS_DC_MISS                                   0x80
    uint64_t ibs_dc_mis_acc                                          : 1;
#define MSR_IBSOPDATA3_IBS_DC_MIS_ACC                                0x100
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_dc_wc_mem_acc                                       : 1;
#define MSR_IBSOPDATA3_IBS_DC_WC_MEM_ACC                             0x2000
    uint64_t ibs_dc_uc_mem_acc                                       : 1;
#define MSR_IBSOPDATA3_IBS_DC_UC_MEM_ACC                             0x4000
    uint64_t ibs_dc_locked_op                                        : 1;
#define MSR_IBSOPDATA3_IBS_DC_LOCKED_OP                              0x8000
    uint64_t ibs_dc_miss_no_mab_alloc                                : 1;
#define MSR_IBSOPDATA3_IBS_DC_MISS_NO_MAB_ALLOC                      0x10000
    uint64_t ibs_dc_lin_addr_valid                                   : 1;
#define MSR_IBSOPDATA3_IBS_DC_LIN_ADDR_VALID                         0x20000
    uint64_t ibs_dc_phy_addr_valid                                   : 1;
#define MSR_IBSOPDATA3_IBS_DC_PHY_ADDR_VALID                         0x40000
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_dc_l2miss                                           : 1;
#define MSR_IBSOPDATA3_IBS_DC_L2MISS                                 0x100000
    uint64_t ibs_dc_sw_pf                                            : 1;
#define MSR_IBSOPDATA3_IBS_DC_SW_PF                                  0x200000
    uint64_t ibs_dc_mem_width_3_0                                    : 4;
#define MSR_IBSOPDATA3_IBS_DC_MEM_WIDTH_3_0                          0x3C00000
    uint64_t ibs_dc_miss_open_mem_reqs_5_0                           : 6;
#define MSR_IBSOPDATA3_IBS_DC_MISS_OPEN_MEM_REQS_5_0                 0xFC000000
    uint64_t ibs_dc_miss_lat_15_0                                    : 16;
#define MSR_IBSOPDATA3_IBS_DC_MISS_LAT_15_0                          0xFFFF00000000
    uint64_t ibs_dc_tlb_refill_lat_15_0                              : 16;
#define MSR_IBSOPDATA3_IBS_DC_TLB_REFILL_LAT_15_0                    0xFFFF000000000000
  };

  struct {
    union {
      struct {
        uint32_t ibs_ld_op                                           : 1;
        uint32_t ibs_st_op                                           : 1;
        uint32_t ibs_dc_l1tlb_miss                                   : 1;
        uint32_t ibs_dc_l2tlb_miss                                   : 1;
        uint32_t ibs_dc_page_size_1_0                                : 2;
        uint32_t reserved_1                                          : 1;
        uint32_t ibs_dc_miss                                         : 1;
        uint32_t ibs_dc_mis_acc                                      : 1;
        uint32_t reserved_2                                          : 4;
        uint32_t ibs_dc_wc_mem_acc                                   : 1;
        uint32_t ibs_dc_uc_mem_acc                                   : 1;
        uint32_t ibs_dc_locked_op                                    : 1;
        uint32_t ibs_dc_miss_no_mab_alloc                            : 1;
        uint32_t ibs_dc_lin_addr_valid                               : 1;
        uint32_t ibs_dc_phy_addr_valid                               : 1;
        uint32_t reserved_3                                          : 1;
        uint32_t ibs_dc_l2miss                                       : 1;
        uint32_t ibs_dc_sw_pf                                        : 1;
        uint32_t ibs_dc_mem_width_3_0                                : 4;
        uint32_t ibs_dc_miss_open_mem_reqs_5_0                       : 6;
      };
      uint32_t Flags;
    } low;
    union {
      struct {
        uint32_t ibs_dc_miss_lat_15_0                                : 16;
        uint32_t ibs_dc_tlb_refill_lat_15_0                          : 16;
      };
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsopdata3_register;

#define MSR_IBSDCLINAD                                               0xC0011038
typedef union {
  struct {
    uint64_t ibs_dc_lin_ad                                           : 64;
#define MSR_IBSDCLINAD_IBS_DC_LIN_AD                                 0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsdclinad_register;

#define MSR_IBSDCPHYSAD                                              0xC0011039
typedef union {
  struct {
    uint64_t ibs_dc_phys_ad                                          : 52;
#define MSR_IBSDCPHYSAD_IBS_DC_PHYS_AD                               0xFFFFFFFFFFFFF
    uint64_t reserved_1                                              : 12;
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsdcphysad_register;

#define MSR_IBSCTL                                                   0xC001103A
typedef union {
  struct {
    uint64_t ibs_ext_lvt_offset                                      : 4;
#define MSR_IBSCTL_IBS_EXT_LVT_OFFSET                                0x0F
    uint64_t reserved_1                                              : 4;
    uint64_t ibs_ext_lvt_offset_val                                  : 1;
#define MSR_IBSCTL_IBS_EXT_LVT_OFFSET_VAL                            0x100
    uint64_t reserved_2                                              : 7;
    uint64_t ibs_mem_ext_lvt_offset                                  : 4;
#define MSR_IBSCTL_IBS_MEM_EXT_LVT_OFFSET                            0xF0000
    uint64_t reserved_3                                              : 4;
    uint64_t ibs_mem_ext_lvt_offset_val                              : 1;
#define MSR_IBSCTL_IBS_MEM_EXT_LVT_OFFSET_VAL                        0x1000000
    uint64_t reserved_4                                              : 39;
  };

  struct {
    union {
      struct {
        uint32_t ibs_ext_lvt_offset                                  : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t ibs_ext_lvt_offset_val                              : 1;
        uint32_t reserved_2                                          : 7;
        uint32_t ibs_mem_ext_lvt_offset                              : 4;
        uint32_t reserved_3                                          : 4;
        uint32_t ibs_mem_ext_lvt_offset_val                          : 1;
        uint32_t reserved_4                                          : 7;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsctl_register;

#define MSR_IBSBRTARGET                                              0xC001103B
typedef union {
  struct {
    uint64_t ibs_br_target                                           : 64;
#define MSR_IBSBRTARGET_IBS_BR_TARGET                                0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsbrtarget_register;

#define MSR_IBSFETCHEXTDCTL                                          0xC001103C
typedef union {
  struct {
    uint64_t ibs_fetch_itlb_refill_lat                               : 16;
#define MSR_IBSFETCHEXTDCTL_IBS_FETCH_ITLB_REFILL_LAT                0xFFFF
    uint64_t reserved_1                                              : 48;
  };

  struct {
    union {
      struct {
        uint32_t ibs_fetch_itlb_refill_lat                           : 16;
        uint32_t reserved_1                                          : 16;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsfetchextdctl_register;

#define MSR_IBSOPCTL2                                                0xC001103E
typedef union {
  struct {
    uint64_t ibs_op_dis                                              : 1;
#define MSR_IBSOPCTL2_IBS_OP_DIS                                     0x01
    uint64_t ibs_op_excl_rip63eq0                                    : 1;
#define MSR_IBSOPCTL2_IBS_OP_EXCL_RIP63EQ0                           0x02
    uint64_t ibs_op_excl_rip63eq1                                    : 1;
#define MSR_IBSOPCTL2_IBS_OP_EXCL_RIP63EQ1                           0x04
    uint64_t ibs_op_strm_st_filter                                   : 1;
#define MSR_IBSOPCTL2_IBS_OP_STRM_ST_FILTER                          0x08
    uint64_t reserved_1                                              : 60;
  };

  struct {
    union {
      struct {
        uint32_t ibs_op_dis                                          : 1;
        uint32_t ibs_op_excl_rip63eq0                                : 1;
        uint32_t ibs_op_excl_rip63eq1                                : 1;
        uint32_t ibs_op_strm_st_filter                               : 1;
        uint32_t reserved_1                                          : 28;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsopctl2_register;

#define MSR_IBSFETCHCTL2                                             0xC001103F
typedef union {
  struct {
    uint64_t ibs_fetch_dis                                           : 1;
#define MSR_IBSFETCHCTL2_IBS_FETCH_DIS                               0x01
    uint64_t ibs_fetch_lat_filter                                    : 4;
#define MSR_IBSFETCHCTL2_IBS_FETCH_LAT_FILTER                        0x1E
    uint64_t ibs_fetch_excl_addr63eq1                                : 1;
#define MSR_IBSFETCHCTL2_IBS_FETCH_EXCL_ADDR63EQ1                    0x20
    uint64_t ibs_fetch_excl_addr63eq0                                : 1;
#define MSR_IBSFETCHCTL2_IBS_FETCH_EXCL_ADDR63EQ0                    0x40
    uint64_t reserved_1                                              : 57;
  };

  struct {
    union {
      struct {
        uint32_t ibs_fetch_dis                                       : 1;
        uint32_t ibs_fetch_lat_filter                                : 4;
        uint32_t ibs_fetch_excl_addr63eq1                            : 1;
        uint32_t ibs_fetch_excl_addr63eq0                            : 1;
        uint32_t reserved_1                                          : 25;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ibsfetchctl2_register;

#define MSR_L3RANGERESERVEBASEADDR                                   0xC0011095
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_L3RANGERESERVEBASEADDR_VALUE                             0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3rangereservebaseaddr_register;

#define MSR_L3RANGERESERVEMAXADDR                                    0xC0011096
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_L3RANGERESERVEMAXADDR_VALUE                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3rangereservemaxaddr_register;

#define MSR_L3RANGERESERVEWAYMASK                                    0xC001109A
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_L3RANGERESERVEWAYMASK_VALUE                              0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_l3rangereservewaymask_register;

#define MSR_TSC_ADJUST                                               0x0000003B
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_TSC_ADJUST_VALUE                                         0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_tsc_adjust_register;

#define MSR_BP_CFG                                                   0xC001102E
typedef union {
  struct {
    uint64_t reserved_1                                              : 4;
    uint64_t bp_spec_reduce                                          : 1;
#define MSR_BP_CFG_BP_SPEC_REDUCE                                    0x10
    uint64_t reserved_2                                              : 59;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 4;
        uint32_t bp_spec_reduce                                      : 1;
        uint32_t reserved_2                                          : 27;
      };
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_bp_cfg_register;

#define MSR_PTSC                                                     0xC0010280
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_PTSC_VALUE                                               0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_ptsc_register;

#define MSR_SVSM_COMM_PAGE                                           0xC001F000
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_SVSM_COMM_PAGE_VALUE                                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_svsm_comm_page_register;

#define MSR_VIRT_RMPUPDATE                                           0xC001F001
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_VIRT_RMPUPDATE_VALUE                                     0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_virt_rmpupdate_register;

#define MSR_VIRT_PSMASH                                              0xC001F002
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_VIRT_PSMASH_VALUE                                        0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_virt_psmash_register;

#define MSR_VIRT_RMPREAD                                             0xC001F003
typedef union {
  struct {
    uint64_t value                                                   : 64;
#define MSR_VIRT_RMPREAD_VALUE                                       0xFFFFFFFFFFFFFFFF
  };

  struct {
    union {
      uint32_t Flags;
    } low;
    union {
      uint32_t Flags;
    } high;
  };

  uint64_t Flags;
} msr_virt_rmpread_register;

/**
 * @}
 */

/**
 * @}
 */

#if defined(_MSC_EXTENSIONS)
#pragma warning(pop)
#endif

