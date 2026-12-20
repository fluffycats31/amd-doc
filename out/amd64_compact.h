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
typedef enum {
  arch_real                                                    = 0x00000000,
  arch_virtual_8086                                            = 0x00000001,
  arch_protected                                               = 0x00000002,
  arch_compatibility                                           = 0x00000003,
  arch_long_64                                                 = 0x00000004,
} arch_operating_mode;

typedef enum {
  arch_fundamental_data_type_bit                               = 0x00000001,
  arch_fundamental_data_type_nibble                            = 0x00000004,
  arch_fundamental_data_type_byte                              = 0x00000008,
  arch_fundamental_data_type_word                              = 0x00000010,
  arch_fundamental_data_type_doubleword                        = 0x00000020,
  arch_fundamental_data_type_quadword                          = 0x00000040,
  arch_fundamental_data_type_double_quadword                   = 0x00000080,
  arch_fundamental_data_type_double_octword                    = 0x00000100,
  arch_fundamental_data_type_quad_octword                      = 0x00000200,
} arch_fundamental_data_type;

typedef enum {
  arch_untyped                                                 = 0x00000000,
  arch_unsigned_integer                                        = 0x00000001,
  arch_signed_integer                                          = 0x00000002,
  arch_bcd                                                     = 0x00000003,
  arch_floating_point                                          = 0x00000004,
  arch_vector                                                  = 0x00000005,
  arch_string                                                  = 0x00000006,
} arch_data_type_class;

typedef enum {
  arch_floating_point_type_half                                = 0x00000010,
  arch_floating_point_type_bfloat16                            = 0x00000010,
  arch_floating_point_type_single                              = 0x00000020,
  arch_floating_point_type_double                              = 0x00000040,
  arch_floating_point_type_extended                            = 0x00000050,
} arch_floating_point_type;

typedef enum {
  arch_vector_type_mmx                                         = 0x00000040,
  arch_vector_type_xmm                                         = 0x00000080,
  arch_vector_type_ymm                                         = 0x00000100,
  arch_vector_type_zmm                                         = 0x00000200,
} arch_vector_type;

typedef enum {
  arch_legacy_prefix_lock                                      = 0xF0,
  arch_legacy_prefix_repne                                     = 0xF2,
  arch_legacy_prefix_rep                                       = 0xF3,
  arch_legacy_prefix_cs                                        = 0x2E,
  arch_legacy_prefix_ss                                        = 0x36,
  arch_legacy_prefix_ds                                        = 0x3E,
  arch_legacy_prefix_es                                        = 0x26,
  arch_legacy_prefix_fs                                        = 0x64,
  arch_legacy_prefix_gs                                        = 0x65,
  arch_legacy_prefix_operand_size                              = 0x66,
  arch_legacy_prefix_address_size                              = 0x67,
} arch_legacy_prefix;

typedef enum {
  arch_prefix_group_lock_repeat                                = 0x00000001,
  arch_prefix_group_segment_override                           = 0x00000002,
  arch_prefix_group_operand_size                               = 0x00000003,
  arch_prefix_group_address_size                               = 0x00000004,
} arch_prefix_group;

typedef enum {
  arch_primary                                                 = 0x00000000,
  arch_secondary                                               = 0x00000001,
  arch_field_0f_38                                             = 0x00000002,
  arch_field_0f_3a                                             = 0x00000003,
  arch_xop_map8                                                = 0x00000008,
  arch_xop_map9                                                = 0x00000009,
  arch_xop_map10                                               = 0x0000000A,
} arch_opcode_map;

typedef enum {
  arch_none                                                    = 0x00000000,
  arch_prefix_66                                               = 0x00000001,
  arch_prefix_f3                                               = 0x00000002,
  arch_prefix_f2                                               = 0x00000003,
} arch_vex_pp;

typedef enum {
  arch_indirect                                                = 0x00000000,
  arch_indirect_disp8                                          = 0x00000001,
  arch_indirect_disp32                                         = 0x00000002,
  arch_register                                                = 0x00000003,
} arch_modrm_mod;

typedef enum {
  arch_scale_1                                                 = 0x00000000,
  arch_scale_2                                                 = 0x00000001,
  arch_scale_4                                                 = 0x00000002,
  arch_scale_8                                                 = 0x00000003,
} arch_sib_scale;

typedef enum {
  arch_evex_length_bits_128                                    = 0x00000000,
  arch_evex_length_bits_256                                    = 0x00000001,
  arch_evex_length_bits_512                                    = 0x00000002,
  arch_evex_length_reserved                                    = 0x00000003,
} arch_evex_length;

typedef union {
  struct {
    uint8_t rm                                                      : 3;
    uint8_t reg                                                     : 3;
    uint8_t mod                                                     : 2;
  };

  uint8_t flags;
} arch_modrm;

typedef union {
  struct {
    uint8_t base                                                    : 3;
    uint8_t index                                                   : 3;
    uint8_t scale                                                   : 2;
  };

  uint8_t flags;
} arch_sib;

typedef union {
  struct {
    uint8_t b                                                       : 1;
    uint8_t x                                                       : 1;
    uint8_t r                                                       : 1;
    uint8_t w                                                       : 1;
    uint8_t fixed_0100                                              : 4;
  };

  uint8_t flags;
} arch_rex;

typedef union {
  struct {
    uint8_t pp                                                      : 2;
    uint8_t l                                                       : 1;
    uint8_t vvvv                                                    : 4;
    uint8_t r                                                       : 1;
  };

  uint8_t flags;
} arch_vex2_byte1;

typedef union {
  struct {
    uint8_t map_select                                              : 5;
    uint8_t b                                                       : 1;
    uint8_t x                                                       : 1;
    uint8_t r                                                       : 1;
  };

  uint8_t flags;
} arch_vex3_byte1;

typedef union {
  struct {
    uint8_t pp                                                      : 2;
    uint8_t l                                                       : 1;
    uint8_t vvvv                                                    : 4;
    uint8_t w                                                       : 1;
  };

  uint8_t flags;
} arch_vex3_byte2;

typedef union {
  struct {
    uint8_t map                                                     : 3;
    uint8_t reserved_1                                              : 1;
    uint8_t r_prime                                                 : 1;
    uint8_t b                                                       : 1;
    uint8_t x                                                       : 1;
    uint8_t r                                                       : 1;
  };

  uint8_t flags;
} arch_evex_byte1;

typedef union {
  struct {
    uint8_t pp                                                      : 2;
    uint8_t reserved_1                                              : 1;
    uint8_t vvvv                                                    : 4;
    uint8_t w                                                       : 1;
  };

  uint8_t flags;
} arch_evex_byte2;

typedef union {
  struct {
    uint8_t aaa                                                     : 3;
    uint8_t v_prime                                                 : 1;
    uint8_t b                                                       : 1;
    uint8_t ll                                                      : 2;
    uint8_t z                                                       : 1;
  };

  uint8_t flags;
} arch_evex_byte3;

typedef union {
  struct {
    uint64_t address                                                 : 48;
    uint64_t sign_extension                                          : 16;
  };

  uint64_t flags;
} arch_canonical_address_48;

typedef union {
  struct {
    uint64_t address                                                 : 57;
    uint64_t sign_extension                                          : 7;
  };

  uint64_t flags;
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
    uint64_t mp                                                      : 1;
    uint64_t em                                                      : 1;
    uint64_t ts                                                      : 1;
    uint64_t et                                                      : 1;
    uint64_t ne                                                      : 1;
    uint64_t reserved_15_6                                           : 10;
    uint64_t wp                                                      : 1;
    uint64_t reserved_17                                             : 1;
    uint64_t am                                                      : 1;
    uint64_t reserved_28_19                                          : 10;
    uint64_t nw                                                      : 1;
    uint64_t cd                                                      : 1;
    uint64_t pg                                                      : 1;
    uint64_t reserved_63_32                                          : 32;
  };

  uint64_t flags;
} cr0;

typedef union {
  struct {
    uint64_t reserved_0_63                                           : 64;
  };

  uint64_t flags;
} cr1;

typedef union {
  struct {
    uint64_t page_fault_linear_address                               : 64;
  };

  uint64_t flags;
} cr2;

typedef union {
  struct {
    uint32_t reserved_1                                              : 3;
    uint32_t pwt                                                     : 1;
    uint32_t pcd                                                     : 1;
    uint32_t reserved_2                                              : 7;
    uint32_t pd_base                                                 : 20;
  };

  uint32_t flags;
} cr3_legacy;

typedef union {
  struct {
    uint64_t pcid                                                    : 12;
    uint64_t pml4_base                                               : 40;
    uint64_t reserved_63_52                                          : 12;
  };

  uint64_t flags;
} cr3;

typedef union {
  struct {
    uint64_t vme                                                     : 1;
    uint64_t pvi                                                     : 1;
    uint64_t tsd                                                     : 1;
    uint64_t de                                                      : 1;
    uint64_t pse                                                     : 1;
    uint64_t pae                                                     : 1;
    uint64_t mce                                                     : 1;
    uint64_t pge                                                     : 1;
    uint64_t pce                                                     : 1;
    uint64_t osfxsr                                                  : 1;
    uint64_t osxmmexcpt                                              : 1;
    uint64_t umip                                                    : 1;
    uint64_t la57                                                    : 1;
    uint64_t reserved_15_13                                          : 3;
    uint64_t fsgsbase                                                : 1;
    uint64_t pcide                                                   : 1;
    uint64_t osxsave                                                 : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t smep                                                    : 1;
    uint64_t smap                                                    : 1;
    uint64_t pke                                                     : 1;
    uint64_t cet                                                     : 1;
    uint64_t reserved_63_24                                          : 40;
  };

  uint64_t flags;
} cr4;

typedef union {
  struct {
    uint64_t tpr                                                     : 4;
    uint64_t reserved_63_4                                           : 60;
  };

  uint64_t flags;
} cr8;

typedef union {
  struct {
    uint64_t cf                                                      : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t pf                                                      : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t af                                                      : 1;
    uint64_t reserved_5                                              : 1;
    uint64_t zf                                                      : 1;
    uint64_t sf                                                      : 1;
    uint64_t tf                                                      : 1;
    uint64_t if_                                                     : 1;
    uint64_t df                                                      : 1;
    uint64_t of                                                      : 1;
    uint64_t iopl                                                    : 2;
    uint64_t nt                                                      : 1;
    uint64_t reserved_15                                             : 1;
    uint64_t rf                                                      : 1;
    uint64_t vm                                                      : 1;
    uint64_t ac                                                      : 1;
    uint64_t vif                                                     : 1;
    uint64_t vip                                                     : 1;
    uint64_t id                                                      : 1;
    uint64_t reserved_63_22                                          : 42;
  };

  uint64_t flags;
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
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pml5e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pml4e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t ps                                                      : 1;
    uint64_t g                                                       : 1;
    uint64_t sw                                                      : 3;
    uint64_t pat                                                     : 1;
    uint64_t reserved_1                                              : 17;
    uint64_t physical_address                                        : 22;
    uint64_t available                                               : 7;
    uint64_t protection_key                                          : 4;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pdpe_1g;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pdpe_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pdpe;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t ps                                                      : 1;
    uint64_t g                                                       : 1;
    uint64_t sw                                                      : 3;
    uint64_t pat                                                     : 1;
    uint64_t reserved_1                                              : 8;
    uint64_t physical_address                                        : 31;
    uint64_t available                                               : 7;
    uint64_t protection_key                                          : 4;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pde_2m;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pde_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pde;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t pat                                                     : 1;
    uint64_t g                                                       : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 7;
    uint64_t protection_key                                          : 4;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} pte;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pml5e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pml4e;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t ps                                                      : 1;
    uint64_t g                                                       : 1;
    uint64_t sw                                                      : 3;
    uint64_t pat                                                     : 1;
    uint64_t reserved_1                                              : 17;
    uint64_t physical_address                                        : 22;
    uint64_t available                                               : 5;
    uint64_t vpw                                                     : 1;
    uint64_t pw                                                      : 1;
    uint64_t protection_key                                          : 4;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pdpe_1g;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pdpe_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t ps                                                      : 1;
    uint64_t g                                                       : 1;
    uint64_t sw                                                      : 3;
    uint64_t pat                                                     : 1;
    uint64_t reserved_1                                              : 8;
    uint64_t physical_address                                        : 31;
    uint64_t available                                               : 5;
    uint64_t vpw                                                     : 1;
    uint64_t pw                                                      : 1;
    uint64_t protection_key                                          : 4;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pde_2m;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ps                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 11;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pde_table;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t a                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t pat                                                     : 1;
    uint64_t g                                                       : 1;
    uint64_t sw                                                      : 3;
    uint64_t physical_address                                        : 40;
    uint64_t available                                               : 5;
    uint64_t vpw                                                     : 1;
    uint64_t pw                                                      : 1;
    uint64_t protection_key                                          : 4;
    uint64_t nx                                                      : 1;
  };

  uint64_t flags;
} npt_pte;

typedef enum {
  legacy                                                       = 0x00000000,
  pae                                                          = 0x00000001,
  long_4level                                                  = 0x00000002,
  long_5level                                                  = 0x00000003,
  npt                                                          = 0x00000004,
} paging_mode;

typedef enum {
  page_size_size_4k                                            = 0x00001000,
  page_size_size_2m                                            = 0x00200000,
  page_size_size_1g                                            = 0x40000000,
} page_size;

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
    uint16_t ti                                                      : 1;
    uint16_t index                                                   : 13;
  };

  uint16_t flags;
} segment_selector;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t l                                                       : 1;
    uint64_t d_b                                                     : 1;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t a                                                       : 1;
    uint64_t r                                                       : 1;
    uint64_t c                                                       : 1;
    uint64_t code                                                    : 1;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t l                                                       : 1;
    uint64_t d                                                       : 1;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} code_segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t a                                                       : 1;
    uint64_t w                                                       : 1;
    uint64_t e                                                       : 1;
    uint64_t data                                                    : 1;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t reserved                                                : 1;
    uint64_t d_b                                                     : 1;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} data_segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t reserved                                                : 2;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} system_segment_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t reserved                                                : 2;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} ldt_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t reserved                                                : 2;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} tss_descriptor;

typedef union {
  struct {
    uint64_t limit_low                                               : 16;
    uint64_t base_low                                                : 16;
    uint64_t base_mid                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t limit_high                                              : 4;
    uint64_t avl                                                     : 1;
    uint64_t reserved                                                : 2;
    uint64_t g                                                       : 1;
    uint64_t base_high                                               : 8;
  };

  uint64_t flags;
} system_segment_descriptor_64_low;

typedef union {
  struct {
    uint64_t base_upper                                              : 32;
    uint64_t reserved0                                               : 8;
    uint64_t zero                                                    : 5;
    uint64_t reserved1                                               : 19;
  };

  uint64_t flags;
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
    uint64_t selector                                                : 16;
    uint64_t param_count                                             : 5;
    uint64_t reserved                                                : 3;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t offset_high                                             : 16;
  };

  uint64_t flags;
} call_gate_descriptor;

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
    uint64_t selector                                                : 16;
    uint64_t reserved                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t offset_high                                             : 16;
  };

  uint64_t flags;
} interrupt_gate_descriptor;

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
    uint64_t selector                                                : 16;
    uint64_t reserved                                                : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t offset_high                                             : 16;
  };

  uint64_t flags;
} trap_gate_descriptor;

typedef union {
  struct {
    uint64_t reserved_low                                            : 16;
    uint64_t tss_selector                                            : 16;
    uint64_t reserved0                                               : 8;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t reserved1                                               : 16;
  };

  uint64_t flags;
} task_gate_descriptor;

typedef union {
  struct {
    uint64_t offset_low                                              : 16;
    uint64_t selector                                                : 16;
    uint64_t reserved_count                                          : 5;
    uint64_t reserved                                                : 3;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t offset_mid                                              : 16;
  };

  uint64_t flags;
} call_gate_descriptor_64_low;

typedef union {
  struct {
    uint64_t offset_high                                             : 32;
    uint64_t reserved0                                               : 8;
    uint64_t zero                                                    : 5;
    uint64_t reserved1                                               : 19;
  };

  uint64_t flags;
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
    uint64_t selector                                                : 16;
    uint64_t ist                                                     : 3;
    uint64_t reserved0                                               : 5;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t offset_mid                                              : 16;
  };

  uint64_t flags;
} interrupt_gate_descriptor_64_low;

typedef union {
  struct {
    uint64_t offset_high                                             : 32;
    uint64_t reserved                                                : 32;
  };

  uint64_t flags;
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
    uint64_t selector                                                : 16;
    uint64_t ist                                                     : 3;
    uint64_t reserved0                                               : 5;
    uint64_t type                                                    : 4;
    uint64_t s                                                       : 1;
    uint64_t dpl                                                     : 2;
    uint64_t p                                                       : 1;
    uint64_t offset_mid                                              : 16;
  };

  uint64_t flags;
} trap_gate_descriptor_64_low;

typedef union {
  struct {
    uint64_t offset_high                                             : 32;
    uint64_t reserved                                                : 32;
  };

  uint64_t flags;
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

typedef enum {
  descriptor_type_system_reserved_0                            = 0x00000000,
  descriptor_type_tss_16_available                             = 0x00000001,
  descriptor_type_ldt                                          = 0x00000002,
  descriptor_type_tss_16_busy                                  = 0x00000003,
  descriptor_type_call_gate_16                                 = 0x00000004,
  descriptor_type_task_gate                                    = 0x00000005,
  descriptor_type_interrupt_gate_16                            = 0x00000006,
  descriptor_type_trap_gate_16                                 = 0x00000007,
  descriptor_type_system_reserved_8                            = 0x00000008,
  descriptor_type_tss_32_available                             = 0x00000009,
  descriptor_type_system_reserved_a                            = 0x0000000A,
  descriptor_type_tss_32_busy                                  = 0x0000000B,
  descriptor_type_call_gate_32                                 = 0x0000000C,
  descriptor_type_system_reserved_d                            = 0x0000000D,
  descriptor_type_interrupt_gate_32                            = 0x0000000E,
  descriptor_type_trap_gate_32                                 = 0x0000000F,
} descriptor_type;

typedef enum {
  segment_type_data_read_only                                  = 0x00000000,
  segment_type_data_read_only_accessed                         = 0x00000001,
  segment_type_data_read_write                                 = 0x00000002,
  segment_type_data_read_write_accessed                        = 0x00000003,
  segment_type_data_expand_down_read_only                      = 0x00000004,
  segment_type_data_expand_down_read_only_accessed             = 0x00000005,
  segment_type_data_expand_down_read_write                     = 0x00000006,
  segment_type_data_expand_down_read_write_accessed            = 0x00000007,
  segment_type_code_execute_only                               = 0x00000008,
  segment_type_code_execute_only_accessed                      = 0x00000009,
  segment_type_code_execute_readable                           = 0x0000000A,
  segment_type_code_execute_readable_accessed                  = 0x0000000B,
  segment_type_code_conforming_execute_only                    = 0x0000000C,
  segment_type_code_conforming_execute_only_accessed           = 0x0000000D,
  segment_type_code_conforming_execute_readable                = 0x0000000E,
  segment_type_code_conforming_execute_readable_accessed       = 0x0000000F,
} segment_type;

typedef enum {
  gate_type_call_gate_16                                       = 0x00000004,
  gate_type_task_gate                                          = 0x00000005,
  gate_type_interrupt_gate_16                                  = 0x00000006,
  gate_type_trap_gate_16                                       = 0x00000007,
  gate_type_call_gate_32_or_64                                 = 0x0000000C,
  gate_type_interrupt_gate_32_or_64                            = 0x0000000E,
  gate_type_trap_gate_32_or_64                                 = 0x0000000F,
} gate_type;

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
typedef enum {
  exception_vector_de                                          = 0x00000000,
  exception_vector_db                                          = 0x00000001,
  exception_vector_nmi                                         = 0x00000002,
  exception_vector_bp                                          = 0x00000003,
  exception_vector_of                                          = 0x00000004,
  exception_vector_br                                          = 0x00000005,
  exception_vector_ud                                          = 0x00000006,
  exception_vector_nm                                          = 0x00000007,
  exception_vector_df                                          = 0x00000008,
  exception_vector_coprocessor_segment_overrun                 = 0x00000009,
  exception_vector_ts                                          = 0x0000000A,
  exception_vector_np                                          = 0x0000000B,
  exception_vector_ss                                          = 0x0000000C,
  exception_vector_gp                                          = 0x0000000D,
  exception_vector_pf                                          = 0x0000000E,
  exception_vector_reserved_15                                 = 0x0000000F,
  exception_vector_mf                                          = 0x00000010,
  exception_vector_ac                                          = 0x00000011,
  exception_vector_mc                                          = 0x00000012,
  exception_vector_xm                                          = 0x00000013,
  exception_vector_reserved_20                                 = 0x00000014,
  exception_vector_cp                                          = 0x00000015,
  exception_vector_reserved_22                                 = 0x00000016,
  exception_vector_reserved_23                                 = 0x00000017,
  exception_vector_reserved_24                                 = 0x00000018,
  exception_vector_reserved_25                                 = 0x00000019,
  exception_vector_reserved_26                                 = 0x0000001A,
  exception_vector_reserved_27                                 = 0x0000001B,
  exception_vector_hv                                          = 0x0000001C,
  exception_vector_vc                                          = 0x0000001D,
  exception_vector_sx                                          = 0x0000001E,
  exception_vector_reserved_31                                 = 0x0000001F,
} exception_vector;

typedef enum {
  fault                                                        = 0x00000000,
  trap                                                         = 0x00000001,
  abort                                                        = 0x00000002,
  interrupt                                                    = 0x00000003,
  benign                                                       = 0x00000004,
  contributory                                                 = 0x00000005,
  page_fault                                                   = 0x00000006,
} exception_class;

typedef enum {
  exception_priority_reset                                     = 0x00000000,
  exception_priority_machine_check_init_smi_stpclk             = 0x00000001,
  exception_priority_debug_breakpoint_or_single_step           = 0x00000002,
  exception_priority_nmi                                       = 0x00000003,
  exception_priority_external_interrupt                        = 0x00000004,
  exception_priority_instruction_breakpoint_or_fetch_fault     = 0x00000005,
  exception_priority_data_access_or_instruction_fault          = 0x00000006,
  exception_priority_floating_point_or_other_fault             = 0x00000007,
} exception_priority;

typedef union {
  struct {
    uint32_t p                                                       : 1;
    uint32_t wr                                                      : 1;
    uint32_t us                                                      : 1;
    uint32_t rsvd                                                    : 1;
    uint32_t id                                                      : 1;
    uint32_t pk                                                      : 1;
    uint32_t ss                                                      : 1;
    uint32_t gaat                                                    : 1;
    uint32_t reserved_1                                              : 23;
    uint32_t rmp                                                     : 1;
  };

  uint32_t flags;
} page_fault_error_code;

typedef union {
  struct {
    uint32_t ext                                                     : 1;
    uint32_t idt                                                     : 1;
    uint32_t ti                                                      : 1;
    uint32_t selector_index                                          : 13;
  };

  uint32_t flags;
} general_protection_error_code;

typedef union {
  struct {
    uint32_t error_code                                              : 15;
  };

  uint32_t flags;
} control_protection_error_code;

typedef union {
  struct {
    uint32_t vmexit_code                                             : 32;
  };

  uint32_t flags;
} vmm_communication_error_code;

typedef union {
  struct {
    uint32_t error_code                                              : 32;
  };

  uint32_t flags;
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
    uint64_t reserved_1                                              : 5;
    uint64_t pa1                                                     : 3;
    uint64_t reserved_2                                              : 5;
    uint64_t pa2                                                     : 3;
    uint64_t reserved_3                                              : 5;
    uint64_t pa3                                                     : 3;
    uint64_t reserved_4                                              : 5;
    uint64_t pa4                                                     : 3;
    uint64_t reserved_5                                              : 5;
    uint64_t pa5                                                     : 3;
    uint64_t reserved_6                                              : 5;
    uint64_t pa6                                                     : 3;
    uint64_t reserved_7                                              : 5;
    uint64_t pa7                                                     : 3;
  };

  uint64_t flags;
} pat;

typedef enum {
  uc                                                           = 0x00000000,
  wc                                                           = 0x00000001,
  wt                                                           = 0x00000004,
  wp                                                           = 0x00000005,
  wb                                                           = 0x00000006,
  uc_minus                                                     = 0x00000007,
} memory_type;

typedef union {
  struct {
    uint64_t vcnt                                                    : 8;
    uint64_t fix                                                     : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t wc                                                      : 1;
  };

  uint64_t flags;
} mtrr_cap;

typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 2;
    uint64_t fe                                                      : 1;
    uint64_t e                                                       : 1;
  };

  uint64_t flags;
} mtrr_def_type;

typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  uint64_t flags;
} mtrr_phys_base;

typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  uint64_t flags;
} mtrr_phys_mask;

typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  uint64_t flags;
} mtrr_fix64k;

typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  uint64_t flags;
} mtrr_fix16k;

typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  uint64_t flags;
} mtrr_fix4k;

typedef union {
  struct {
    uint8_t type                                                    : 3;
    uint8_t wr_mem                                                  : 1;
    uint8_t rd_mem                                                  : 1;
  };

  uint8_t flags;
} mtrr_fix_type;

typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t wr                                                      : 1;
    uint64_t rd                                                      : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t phys_base                                               : 40;
  };

  uint64_t flags;
} iorr_base;

typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  uint64_t flags;
} iorr_mask;

typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t top_of_memory                                           : 29;
  };

  uint64_t flags;
} top_mem;

typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t top_of_memory                                           : 29;
  };

  uint64_t flags;
} top_mem2;

/**
 * @}
 */

/**
 * @defgroup apic \
 *           Local APIC and x2APIC registers, bitfields, and encodings from AMD64 APM Volume 2, Chapter 16
 * @{
 */
typedef enum {
  apic_register_offset_apic_id                                 = 0x00000020,
  apic_register_offset_apic_version                            = 0x00000030,
  apic_register_offset_apic_tpr                                = 0x00000080,
  apic_register_offset_apic_apr                                = 0x00000090,
  apic_register_offset_apic_ppr                                = 0x000000A0,
  apic_register_offset_apic_eoi                                = 0x000000B0,
  apic_register_offset_apic_remote_read                        = 0x000000C0,
  apic_register_offset_apic_ldr                                = 0x000000D0,
  apic_register_offset_apic_dfr                                = 0x000000E0,
  apic_register_offset_apic_svr                                = 0x000000F0,
  apic_register_offset_apic_isr                                = 0x00000100,
  apic_register_offset_apic_tmr                                = 0x00000180,
  apic_register_offset_apic_irr                                = 0x00000200,
  apic_register_offset_apic_esr                                = 0x00000280,
  apic_register_offset_apic_icr_low                            = 0x00000300,
  apic_register_offset_apic_icr_high                           = 0x00000310,
  apic_register_offset_apic_lvt_timer                          = 0x00000320,
  apic_register_offset_apic_lvt_thermal                        = 0x00000330,
  apic_register_offset_apic_lvt_perf                           = 0x00000340,
  apic_register_offset_apic_lvt_lint0                          = 0x00000350,
  apic_register_offset_apic_lvt_lint1                          = 0x00000360,
  apic_register_offset_apic_lvt_error                          = 0x00000370,
  apic_register_offset_apic_timer_icr                          = 0x00000380,
  apic_register_offset_apic_timer_ccr                          = 0x00000390,
  apic_register_offset_apic_timer_divide_config                = 0x000003E0,
  apic_register_offset_apic_ext_feature                        = 0x00000400,
  apic_register_offset_apic_ext_control                        = 0x00000410,
  apic_register_offset_apic_seoi                               = 0x00000420,
  apic_register_offset_apic_ier                                = 0x00000480,
  apic_ext_lvt                                                 = 0x00000500,
} apic_register_offset;

typedef enum {
  apic_x2apic_msr_apic_x2apic_id                               = 0x00000802,
  apic_x2apic_version                                          = 0x00000803,
  apic_x2apic_tpr                                              = 0x00000808,
  apic_x2apic_apr                                              = 0x00000809,
  apic_x2apic_ppr                                              = 0x0000080A,
  apic_x2apic_eoi                                              = 0x0000080B,
  apic_x2apic_ldr                                              = 0x0000080D,
  apic_x2apic_svr                                              = 0x0000080F,
  apic_x2apic_isr                                              = 0x00000810,
  apic_x2apic_tmr                                              = 0x00000818,
  apic_x2apic_irr                                              = 0x00000820,
  apic_x2apic_esr                                              = 0x00000828,
  apic_x2apic_icr                                              = 0x00000830,
  apic_x2apic_lvt_timer                                        = 0x00000832,
  apic_x2apic_lvt_thermal                                      = 0x00000833,
  apic_x2apic_lvt_perf                                         = 0x00000834,
  apic_x2apic_lvt_lint0                                        = 0x00000835,
  apic_x2apic_lvt_lint1                                        = 0x00000836,
  apic_x2apic_lvt_error                                        = 0x00000837,
  apic_x2apic_timer_icr                                        = 0x00000838,
  apic_x2apic_timer_ccr                                        = 0x00000839,
  apic_x2apic_timer_divide_config                              = 0x0000083E,
  apic_x2apic_self_ipi                                         = 0x0000083F,
  apic_x2apic_ext_feature                                      = 0x00000840,
  apic_x2apic_ext_control                                      = 0x00000841,
  apic_x2apic_seoi                                             = 0x00000842,
  apic_x2apic_ier                                              = 0x00000848,
  apic_x2apic_ext_lvt                                          = 0x00000850,
} apic_x2apic_msr;

typedef enum {
  apic_delivery_mode_fixed                                     = 0x00000000,
  apic_delivery_mode_lowest_priority                           = 0x00000001,
  apic_delivery_mode_smi                                       = 0x00000002,
  apic_delivery_mode_remote_read                               = 0x00000003,
  apic_delivery_mode_nmi                                       = 0x00000004,
  apic_delivery_mode_init                                      = 0x00000005,
  apic_delivery_mode_startup                                   = 0x00000006,
  apic_delivery_mode_external_interrupt                        = 0x00000007,
} apic_delivery_mode;

typedef enum {
  physical                                                     = 0x00000000,
  logical                                                      = 0x00000001,
} apic_destination_mode;

typedef enum {
  edge                                                         = 0x00000000,
  level                                                        = 0x00000001,
} apic_trigger_mode;

typedef enum {
  destination                                                  = 0x00000000,
  self                                                         = 0x00000001,
  all_including_self                                           = 0x00000002,
  all_excluding_self                                           = 0x00000003,
} apic_destination_shorthand;

typedef enum {
  apic_remote_read_status_invalid                              = 0x00000000,
  apic_remote_read_status_delivery_pending                     = 0x00000001,
  apic_remote_read_status_delivery_done                        = 0x00000002,
  apic_remote_read_status_reserved                             = 0x00000003,
} apic_remote_read_status;

typedef enum {
  one_shot                                                     = 0x00000000,
  periodic                                                     = 0x00000001,
} apic_timer_mode;

typedef enum {
  divide_by_2                                                  = 0x00000000,
  divide_by_4                                                  = 0x00000001,
  divide_by_8                                                  = 0x00000002,
  divide_by_16                                                 = 0x00000003,
  divide_by_32                                                 = 0x00000004,
  divide_by_64                                                 = 0x00000005,
  divide_by_128                                                = 0x00000006,
  divide_by_1                                                  = 0x00000007,
} apic_timer_divide_value;

typedef enum {
  cluster                                                      = 0x00000000,
  flat                                                         = 0x0000000F,
} apic_dfr_model;

typedef union {
  struct {
    uint64_t reserved_1                                              : 8;
    uint64_t bsc                                                     : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t extd                                                    : 1;
    uint64_t ae                                                      : 1;
    uint64_t aba                                                     : 40;
  };

  uint64_t flags;
} apic_base_address;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t aid                                                     : 8;
  };

  uint32_t flags;
} apic_id;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t aid                                                     : 8;
  };

  uint32_t flags;
} apic_apic_id;

typedef union {
  struct {
    uint32_t ver                                                     : 8;
    uint32_t reserved_1                                              : 8;
    uint32_t mle                                                     : 8;
    uint32_t reserved_2                                              : 7;
    uint32_t eas                                                     : 1;
  };

  uint32_t flags;
} apic_version;

typedef union {
  struct {
    uint32_t tps                                                     : 4;
    uint32_t tp                                                      : 4;
  };

  uint32_t flags;
} apic_tpr;

typedef union {
  struct {
    uint32_t aps                                                     : 4;
    uint32_t ap                                                      : 4;
  };

  uint32_t flags;
} apic_apr;

typedef union {
  struct {
    uint32_t pps                                                     : 4;
    uint32_t pp                                                      : 4;
  };

  uint32_t flags;
} apic_ppr;

typedef union {
  struct {
    uint32_t eoi                                                     : 32;
  };

  uint32_t flags;
} apic_eoi;

typedef union {
  struct {
    uint32_t rrd                                                     : 32;
  };

  uint32_t flags;
} apic_remote_read;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t dlid                                                    : 8;
  };

  uint32_t flags;
} apic_ldr;

typedef union {
  struct {
    uint32_t reserved_1                                              : 28;
    uint32_t mod                                                     : 4;
  };

  uint32_t flags;
} apic_dfr;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t ase                                                     : 1;
    uint32_t fcc                                                     : 1;
  };

  uint32_t flags;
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
    uint32_t rae                                                     : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t siv                                                     : 1;
    uint32_t riv                                                     : 1;
    uint32_t ira                                                     : 1;
  };

  uint32_t flags;
} apic_esr;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t dm                                                      : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t l                                                       : 1;
    uint32_t tgm                                                     : 1;
    uint32_t rrs                                                     : 2;
    uint32_t dsh                                                     : 2;
  };

  uint32_t flags;
} apic_icr_low;

typedef union {
  struct {
    uint32_t reserved_1                                              : 24;
    uint32_t des                                                     : 8;
  };

  uint32_t flags;
} apic_icr_high;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t rir                                                     : 1;
    uint32_t tgm                                                     : 1;
    uint32_t m                                                       : 1;
    uint32_t tmm                                                     : 1;
  };

  uint32_t flags;
} apic_lvt_cmci;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
    uint32_t tmm                                                     : 1;
  };

  uint32_t flags;
} apic_lvt_timer;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
  };

  uint32_t flags;
} apic_lvt_thermal;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
  };

  uint32_t flags;
} apic_lvt_perf;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t rir                                                     : 1;
    uint32_t tgm                                                     : 1;
    uint32_t m                                                       : 1;
  };

  uint32_t flags;
} apic_lvt_lint0;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t rir                                                     : 1;
    uint32_t tgm                                                     : 1;
    uint32_t m                                                       : 1;
  };

  uint32_t flags;
} apic_lvt_lint1;

typedef union {
  struct {
    uint32_t vec                                                     : 8;
    uint32_t mt                                                      : 3;
    uint32_t reserved_1                                              : 1;
    uint32_t ds                                                      : 1;
    uint32_t reserved_2                                              : 3;
    uint32_t m                                                       : 1;
  };

  uint32_t flags;
} apic_lvt_error;

typedef union {
  struct {
    uint32_t apictic                                                 : 32;
  };

  uint32_t flags;
} apic_timer_icr;

typedef union {
  struct {
    uint32_t apictcc                                                 : 32;
  };

  uint32_t flags;
} apic_timer_ccr;

typedef union {
  struct {
    uint32_t dv_low                                                  : 2;
    uint32_t reserved_1                                              : 1;
    uint32_t dv_high                                                 : 1;
  };

  uint32_t flags;
} apic_timer_divide_config;

typedef union {
  struct {
    uint32_t inc                                                     : 1;
    uint32_t snic                                                    : 1;
    uint32_t xaidc                                                   : 1;
    uint32_t reserved_1                                              : 13;
    uint32_t xlc                                                     : 8;
  };

  uint32_t flags;
} apic_ext_feature;

typedef union {
  struct {
    uint32_t iern                                                    : 1;
    uint32_t sn                                                      : 1;
    uint32_t xaidn                                                   : 1;
  };

  uint32_t flags;
} apic_ext_control;

typedef union {
  struct {
    uint32_t vector                                                  : 8;
  };

  uint32_t flags;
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
  };

  uint32_t flags;
} apic_self_ipi;

typedef union {
  struct {
    uint32_t x2apic_id                                               : 32;
  };

  uint32_t flags;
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
    uint16_t reserved12                                              : 15;
  };

  uint16_t flags;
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

typedef enum {
  available_16_bit_tss                                         = 0x00000001,
  busy_16_bit_tss                                              = 0x00000003,
  available_32_bit_tss                                         = 0x00000009,
  busy_32_bit_tss                                              = 0x0000000B,
  available_64_bit_tss                                         = 0x00000009,
  busy_64_bit_tss                                              = 0x0000000B,
} tss_type;

typedef enum {
  no_ist                                                       = 0x00000000,
  ist1                                                         = 0x00000001,
  ist2                                                         = 0x00000002,
  ist3                                                         = 0x00000003,
  ist4                                                         = 0x00000004,
  ist5                                                         = 0x00000005,
  ist6                                                         = 0x00000006,
  ist7                                                         = 0x00000007,
} ist_index;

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
    uint32_t io_instruction_restart                                  : 1;
    uint32_t smm_base_relocation                                     : 1;
    uint32_t reserved                                                : 14;
  };

  uint32_t flags;
} smm_revision_identifier;

#define SMBASE                                                       0xC0010111
typedef union {
  struct {
    uint64_t smram_base                                              : 32;
    uint64_t reserved                                                : 32;
  };

  uint64_t flags;
} smbase_register;

#define SMM_ADDR                                                     0xC0010112
typedef union {
  struct {
    uint64_t reserved_low                                            : 17;
    uint64_t base                                                    : 35;
    uint64_t reserved_high                                           : 12;
  };

  uint64_t flags;
} smm_addr_register;

#define SMM_MASK                                                     0xC0010113
typedef union {
  struct {
    uint64_t ae                                                      : 1;
    uint64_t te                                                      : 1;
    uint64_t reserved_low                                            : 15;
    uint64_t mask                                                    : 35;
    uint64_t reserved_high                                           : 12;
  };

  uint64_t flags;
} smm_mask_register;

#define SMM_CTL                                                      0xC0010116
typedef union {
  struct {
    uint64_t dismiss                                                 : 1;
    uint64_t enter                                                   : 1;
    uint64_t smi_cycle                                               : 1;
    uint64_t exit                                                    : 1;
    uint64_t rsm_cycle                                               : 1;
    uint64_t reserved                                                : 59;
  };

  uint64_t flags;
} smm_ctl_register;

#define SMM_KEY                                                      0xC0010119
typedef union {
  struct {
    uint64_t key                                                     : 64;
  };

  uint64_t flags;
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
    uint64_t ctlp                                                    : 1;
  };

  uint64_t flags;
} mcg_cap;

typedef union {
  struct {
    uint64_t ripv                                                    : 1;
    uint64_t eipv                                                    : 1;
    uint64_t mcip                                                    : 1;
  };

  uint64_t flags;
} mcg_status;

typedef union {
  struct {
    uint64_t en0                                                     : 1;
    uint64_t en1                                                     : 1;
    uint64_t en2                                                     : 1;
    uint64_t en3                                                     : 1;
    uint64_t en4                                                     : 1;
    uint64_t en5                                                     : 1;
    uint64_t en6                                                     : 1;
    uint64_t en7                                                     : 1;
    uint64_t en8                                                     : 1;
    uint64_t en9                                                     : 1;
    uint64_t en10                                                    : 1;
    uint64_t en11                                                    : 1;
    uint64_t en12                                                    : 1;
    uint64_t en13                                                    : 1;
    uint64_t en14                                                    : 1;
    uint64_t en15                                                    : 1;
    uint64_t en16                                                    : 1;
    uint64_t en17                                                    : 1;
    uint64_t en18                                                    : 1;
    uint64_t en19                                                    : 1;
    uint64_t en20                                                    : 1;
    uint64_t en21                                                    : 1;
    uint64_t en22                                                    : 1;
    uint64_t en23                                                    : 1;
    uint64_t en24                                                    : 1;
    uint64_t en25                                                    : 1;
    uint64_t en26                                                    : 1;
    uint64_t en27                                                    : 1;
    uint64_t en28                                                    : 1;
    uint64_t en29                                                    : 1;
    uint64_t en30                                                    : 1;
    uint64_t en31                                                    : 1;
    uint64_t en32                                                    : 1;
    uint64_t en33                                                    : 1;
    uint64_t en34                                                    : 1;
    uint64_t en35                                                    : 1;
    uint64_t en36                                                    : 1;
    uint64_t en37                                                    : 1;
    uint64_t en38                                                    : 1;
    uint64_t en39                                                    : 1;
    uint64_t en40                                                    : 1;
    uint64_t en41                                                    : 1;
    uint64_t en42                                                    : 1;
    uint64_t en43                                                    : 1;
    uint64_t en44                                                    : 1;
    uint64_t en45                                                    : 1;
    uint64_t en46                                                    : 1;
    uint64_t en47                                                    : 1;
    uint64_t en48                                                    : 1;
    uint64_t en49                                                    : 1;
    uint64_t en50                                                    : 1;
    uint64_t en51                                                    : 1;
    uint64_t en52                                                    : 1;
    uint64_t en53                                                    : 1;
    uint64_t en54                                                    : 1;
    uint64_t en55                                                    : 1;
    uint64_t en56                                                    : 1;
    uint64_t en57                                                    : 1;
    uint64_t en58                                                    : 1;
    uint64_t en59                                                    : 1;
    uint64_t en60                                                    : 1;
    uint64_t en61                                                    : 1;
    uint64_t en62                                                    : 1;
    uint64_t en63                                                    : 1;
  };

  uint64_t flags;
} mcg_ctl;

typedef union {
  struct {
    uint64_t reserved_1                                              : 4;
    uint64_t deferred_lvt_offset                                     : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t threshold_lvt_offset                                    : 4;
  };

  uint64_t flags;
} mca_intr_cfg;

typedef union {
  struct {
    uint64_t en                                                      : 1;
    uint64_t tb                                                      : 2;
    uint64_t cs                                                      : 4;
  };

  uint64_t flags;
} cpu_watchdog_timer;

typedef union {
  struct {
    uint64_t bank_val                                                : 64;
  };

  uint64_t flags;
} mca_query0;

typedef union {
  struct {
    uint64_t reserved                                                : 64;
  };

  uint64_t flags;
} mca_query1;

typedef union {
  struct {
    uint64_t reserved                                                : 64;
  };

  uint64_t flags;
} mca_query2;

typedef union {
  struct {
    uint64_t reserved                                                : 64;
  };

  uint64_t flags;
} mca_query3;

typedef union {
  struct {
    uint64_t en0                                                     : 1;
    uint64_t en1                                                     : 1;
    uint64_t en2                                                     : 1;
    uint64_t en3                                                     : 1;
    uint64_t en4                                                     : 1;
    uint64_t en5                                                     : 1;
    uint64_t en6                                                     : 1;
    uint64_t en7                                                     : 1;
    uint64_t en8                                                     : 1;
    uint64_t en9                                                     : 1;
    uint64_t en10                                                    : 1;
    uint64_t en11                                                    : 1;
    uint64_t en12                                                    : 1;
    uint64_t en13                                                    : 1;
    uint64_t en14                                                    : 1;
    uint64_t en15                                                    : 1;
    uint64_t en16                                                    : 1;
    uint64_t en17                                                    : 1;
    uint64_t en18                                                    : 1;
    uint64_t en19                                                    : 1;
    uint64_t en20                                                    : 1;
    uint64_t en21                                                    : 1;
    uint64_t en22                                                    : 1;
    uint64_t en23                                                    : 1;
    uint64_t en24                                                    : 1;
    uint64_t en25                                                    : 1;
    uint64_t en26                                                    : 1;
    uint64_t en27                                                    : 1;
    uint64_t en28                                                    : 1;
    uint64_t en29                                                    : 1;
    uint64_t en30                                                    : 1;
    uint64_t en31                                                    : 1;
    uint64_t en32                                                    : 1;
    uint64_t en33                                                    : 1;
    uint64_t en34                                                    : 1;
    uint64_t en35                                                    : 1;
    uint64_t en36                                                    : 1;
    uint64_t en37                                                    : 1;
    uint64_t en38                                                    : 1;
    uint64_t en39                                                    : 1;
    uint64_t en40                                                    : 1;
    uint64_t en41                                                    : 1;
    uint64_t en42                                                    : 1;
    uint64_t en43                                                    : 1;
    uint64_t en44                                                    : 1;
    uint64_t en45                                                    : 1;
    uint64_t en46                                                    : 1;
    uint64_t en47                                                    : 1;
    uint64_t en48                                                    : 1;
    uint64_t en49                                                    : 1;
    uint64_t en50                                                    : 1;
    uint64_t en51                                                    : 1;
    uint64_t en52                                                    : 1;
    uint64_t en53                                                    : 1;
    uint64_t en54                                                    : 1;
    uint64_t en55                                                    : 1;
    uint64_t en56                                                    : 1;
    uint64_t en57                                                    : 1;
    uint64_t en58                                                    : 1;
    uint64_t en59                                                    : 1;
    uint64_t en60                                                    : 1;
    uint64_t en61                                                    : 1;
    uint64_t en62                                                    : 1;
    uint64_t en63                                                    : 1;
  };

  uint64_t flags;
} mca_ctl;

typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific_32_42                           : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific_45_52                           : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific_56                              : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t over                                                    : 1;
    uint64_t val                                                     : 1;
  };

  uint64_t flags;
} mca_status;

typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  uint64_t flags;
} mca_addr;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  uint64_t flags;
} mca_misc0;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  uint64_t flags;
} mca_misc1;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  uint64_t flags;
} mca_misc2;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  uint64_t flags;
} mca_misc3;

typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t intp                                                    : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  uint64_t flags;
} mca_misc4;

typedef union {
  struct {
    uint64_t mcax                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t deferred_logging_supported                              : 1;
    uint64_t reserved_2                                              : 2;
    uint64_t deferred_int_type_supported                             : 1;
    uint64_t fatal_mask_supported                                    : 1;
    uint64_t de_stat_err_code_supported                              : 1;
    uint64_t lsb_in_stat_supported                                   : 1;
    uint64_t fru_text_in_mca                                         : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t phys_addr_v_supported                                   : 1;
    uint64_t reserved_4                                              : 20;
    uint64_t mcax_en                                                 : 1;
    uint64_t reserved_5                                              : 1;
    uint64_t log_deferred_en                                         : 1;
    uint64_t reserved_6                                              : 2;
    uint64_t deferred_int_type                                       : 2;
    uint64_t reserved_7                                              : 1;
    uint64_t int_en                                                  : 1;
  };

  uint64_t flags;
} mca_config;

typedef union {
  struct {
    uint64_t instance_id                                             : 32;
    uint64_t hwid                                                    : 12;
    uint64_t instance_id_hi                                          : 4;
    uint64_t mca_type                                                : 16;
  };

  uint64_t flags;
} mca_ipid;

typedef union {
  struct {
    uint64_t syndrome                                                : 64;
  };

  uint64_t flags;
} mca_synd;

typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t model_dependent_32_43                                   : 12;
    uint64_t deferred                                                : 1;
    uint64_t model_dependent_45_52                                   : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t model_dependent_55_57                                   : 3;
    uint64_t addrv                                                   : 1;
    uint64_t model_dependent_59_61                                   : 3;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  uint64_t flags;
} mca_destat;

typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  uint64_t flags;
} mca_deaddr;

typedef union {
  struct {
    uint64_t syndrome                                                : 64;
  };

  uint64_t flags;
} mca_synd1;

typedef union {
  struct {
    uint64_t syndrome                                                : 64;
  };

  uint64_t flags;
} mca_synd2;

typedef enum {
  corrected                                                    = 0x00000000,
  deferred                                                     = 0x00000001,
  uncorrected                                                  = 0x00000002,
} mca_error_type;

typedef enum {
  mca_deferred_int_type_no_interrupt                           = 0x00000000,
  mca_deferred_int_type_apic                                   = 0x00000001,
  mca_deferred_int_type_smi                                    = 0x00000002,
  mca_deferred_int_type_reserved                               = 0x00000003,
} mca_deferred_int_type;

typedef enum {
  mca_misc_interrupt_type_no_interrupt                         = 0x00000000,
  mca_misc_interrupt_type_apic                                 = 0x00000001,
  mca_misc_interrupt_type_reserved_2                           = 0x00000002,
  mca_misc_interrupt_type_reserved_3                           = 0x00000003,
} mca_misc_interrupt_type;

typedef enum {
  cpu_watchdog_timer_time_base_one_millisecond                 = 0x00000000,
  cpu_watchdog_timer_time_base_one_microsecond                 = 0x00000001,
  cpu_watchdog_timer_time_base_reserved_2                      = 0x00000002,
  cpu_watchdog_timer_time_base_reserved_3                      = 0x00000003,
} cpu_watchdog_timer_time_base;

typedef enum {
  cpu_watchdog_timer_count_select_count_4095                   = 0x00000000,
  cpu_watchdog_timer_count_select_count_2047                   = 0x00000001,
  cpu_watchdog_timer_count_select_count_1023                   = 0x00000002,
  cpu_watchdog_timer_count_select_count_511                    = 0x00000003,
  cpu_watchdog_timer_count_select_count_255                    = 0x00000004,
  cpu_watchdog_timer_count_select_count_127                    = 0x00000005,
  cpu_watchdog_timer_count_select_count_63                     = 0x00000006,
  cpu_watchdog_timer_count_select_count_31                     = 0x00000007,
  cpu_watchdog_timer_count_select_count_8191                   = 0x00000008,
  cpu_watchdog_timer_count_select_count_16383                  = 0x00000009,
  cpu_watchdog_timer_count_select_reserved_10                  = 0x0000000A,
  cpu_watchdog_timer_count_select_reserved_11                  = 0x0000000B,
  cpu_watchdog_timer_count_select_reserved_12                  = 0x0000000C,
  cpu_watchdog_timer_count_select_reserved_13                  = 0x0000000D,
  cpu_watchdog_timer_count_select_reserved_14                  = 0x0000000E,
  cpu_watchdog_timer_count_select_reserved_15                  = 0x0000000F,
} cpu_watchdog_timer_count_select;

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
  };

  uint64_t flags;
} dr0;

typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
  };

  uint64_t flags;
} dr1;

typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
  };

  uint64_t flags;
} dr2;

typedef union {
  struct {
    uint64_t breakpoint_address                                      : 64;
  };

  uint64_t flags;
} dr3;

typedef union {
  struct {
    uint64_t reserved_0_63                                           : 64;
  };

  uint64_t flags;
} dr4;

typedef union {
  struct {
    uint64_t reserved_0_63                                           : 64;
  };

  uint64_t flags;
} dr5;

typedef union {
  struct {
    uint64_t b0                                                      : 1;
    uint64_t b1                                                      : 1;
    uint64_t b2                                                      : 1;
    uint64_t b3                                                      : 1;
    uint64_t reserved_4_10                                           : 7;
    uint64_t bld                                                     : 1;
    uint64_t reserved_12                                             : 1;
    uint64_t bd                                                      : 1;
    uint64_t bs                                                      : 1;
    uint64_t bt                                                      : 1;
    uint64_t reserved_16_31                                          : 16;
    uint64_t reserved_32_63                                          : 32;
  };

  uint64_t flags;
} dr6;

typedef union {
  struct {
    uint64_t l0                                                      : 1;
    uint64_t g0                                                      : 1;
    uint64_t l1                                                      : 1;
    uint64_t g1                                                      : 1;
    uint64_t l2                                                      : 1;
    uint64_t g2                                                      : 1;
    uint64_t l3                                                      : 1;
    uint64_t g3                                                      : 1;
    uint64_t le                                                      : 1;
    uint64_t ge                                                      : 1;
    uint64_t reserved_10                                             : 1;
    uint64_t reserved_11_12                                          : 2;
    uint64_t gd                                                      : 1;
    uint64_t reserved_14_15                                          : 2;
    uint64_t r_w0                                                    : 2;
    uint64_t len0                                                    : 2;
    uint64_t r_w1                                                    : 2;
    uint64_t len1                                                    : 2;
    uint64_t r_w2                                                    : 2;
    uint64_t len2                                                    : 2;
    uint64_t r_w3                                                    : 2;
    uint64_t len3                                                    : 2;
    uint64_t reserved_32_63                                          : 32;
  };

  uint64_t flags;
} dr7;

typedef union {
  struct {
    uint64_t lbr                                                     : 1;
    uint64_t btf                                                     : 1;
    uint64_t blckdb                                                  : 1;
    uint64_t reserved_3_6                                            : 4;
    uint64_t reserved_7_10                                           : 4;
    uint64_t flbri                                                   : 1;
    uint64_t fpmci                                                   : 1;
    uint64_t reserved_13_63                                          : 51;
  };

  uint64_t flags;
} debug_ctl;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
  };

  uint64_t flags;
} last_branch_from_ip;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
  };

  uint64_t flags;
} last_branch_to_ip;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
  };

  uint64_t flags;
} last_int_from_ip;

typedef union {
  struct {
    uint64_t segment_offset                                          : 64;
  };

  uint64_t flags;
} last_int_to_ip;

typedef union {
  struct {
    uint64_t reserved_0_5                                            : 6;
    uint64_t lbrse                                                   : 1;
    uint64_t reserved_7_63                                           : 57;
  };

  uint64_t flags;
} debug_extn_ctl;

typedef union {
  struct {
    uint64_t branch_from_ip                                          : 57;
    uint64_t reserved_57_62                                          : 6;
    uint64_t m                                                       : 1;
  };

  uint64_t flags;
} last_branch_stack_from_ip;

typedef union {
  struct {
    uint64_t branch_to_ip                                            : 57;
    uint64_t reserved_57_61                                          : 5;
    uint64_t spec                                                    : 1;
    uint64_t v                                                       : 1;
  };

  uint64_t flags;
} last_branch_stack_to_ip;

typedef union {
  struct {
    uint64_t cpl_eq0                                                 : 1;
    uint64_t cpl_gt0                                                 : 1;
    uint64_t jcc                                                     : 1;
    uint64_t call_near_rel                                           : 1;
    uint64_t call_near_ind                                           : 1;
    uint64_t ret_near                                                : 1;
    uint64_t jmp_near_ind                                            : 1;
    uint64_t jmp_near_rel                                            : 1;
    uint64_t far_branch                                              : 1;
    uint64_t reserved_9_63                                           : 55;
  };

  uint64_t flags;
} last_branch_stack_select;

#pragma pack(push, 1)
typedef struct {
  uint64_t from_ip;
  uint64_t to_ip;
} lbr_stack;
#pragma pack(pop)

typedef enum {
  debug_breakpoint_rw_instruction_execution                    = 0x00000000,
  debug_breakpoint_rw_data_write                               = 0x00000001,
  debug_breakpoint_rw_io_read_write                            = 0x00000002,
  debug_breakpoint_rw_data_read_write                          = 0x00000003,
} debug_breakpoint_rw;

typedef enum {
  bytes_1                                                      = 0x00000000,
  bytes_2                                                      = 0x00000001,
  bytes_8                                                      = 0x00000002,
  bytes_4                                                      = 0x00000003,
} debug_breakpoint_length;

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
  };

  uint64_t flags;
} perf_ctr0;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} perf_ctr1;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} perf_ctr2;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} perf_ctr3;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} perf_ctr4;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} perf_ctr5;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_39                                          : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_42                                             : 1;
    uint64_t reserved_43                                             : 1;
    uint64_t reserved_44_63                                          : 20;
  };

  uint64_t flags;
} perf_evt_sel0;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_39                                          : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_42                                             : 1;
    uint64_t reserved_43                                             : 1;
    uint64_t reserved_44_63                                          : 20;
  };

  uint64_t flags;
} perf_evt_sel1;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_39                                          : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_42                                             : 1;
    uint64_t prec_ret                                                : 1;
    uint64_t reserved_44_63                                          : 20;
  };

  uint64_t flags;
} perf_evt_sel2;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_39                                          : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_42                                             : 1;
    uint64_t reserved_43                                             : 1;
    uint64_t reserved_44_63                                          : 20;
  };

  uint64_t flags;
} perf_evt_sel3;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_39                                          : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_42                                             : 1;
    uint64_t reserved_43                                             : 1;
    uint64_t reserved_44_63                                          : 20;
  };

  uint64_t flags;
} perf_evt_sel4;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_19                                             : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_39                                          : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_42                                             : 1;
    uint64_t reserved_43                                             : 1;
    uint64_t reserved_44_63                                          : 20;
  };

  uint64_t flags;
} perf_evt_sel5;

typedef union {
  struct {
    uint64_t en                                                      : 6;
    uint64_t reserved_6_63                                           : 58;
  };

  uint64_t flags;
} perf_cntr_global_ctl;

typedef union {
  struct {
    uint64_t cnt_of                                                  : 6;
    uint64_t reserved_6_57                                           : 52;
    uint64_t lbrsf                                                   : 1;
    uint64_t pmcf                                                    : 1;
    uint64_t reserved_60_63                                          : 4;
  };

  uint64_t flags;
} perf_cntr_global_status;

typedef union {
  struct {
    uint64_t s_cnt_of                                                : 6;
    uint64_t reserved_6_57                                           : 52;
    uint64_t s_lbrsf                                                 : 1;
    uint64_t s_pmcf                                                  : 1;
    uint64_t reserved_60_63                                          : 4;
  };

  uint64_t flags;
} perf_cntr_global_status_set;

typedef union {
  struct {
    uint64_t c_cnt_of                                                : 6;
    uint64_t reserved_6_57                                           : 52;
    uint64_t c_lbrsf                                                 : 1;
    uint64_t c_pmcf                                                  : 1;
    uint64_t reserved_60_63                                          : 4;
  };

  uint64_t flags;
} perf_cntr_global_status_clr;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} nb_perf_evt_sel0;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} nb_perf_ctr0;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} nb_perf_evt_sel1;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} nb_perf_ctr1;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} nb_perf_evt_sel2;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} nb_perf_ctr2;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} nb_perf_evt_sel3;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} nb_perf_ctr3;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} l2i_perf_evt_sel0;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} l2i_perf_ctr0;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} l2i_perf_evt_sel1;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} l2i_perf_ctr1;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} l2i_perf_evt_sel2;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
} l2i_perf_ctr2;

typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_16_19                                          : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_21                                             : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_23_31                                          : 9;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_36_63                                          : 28;
  };

  uint64_t flags;
} l2i_perf_evt_sel3;

typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  uint64_t flags;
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
    uint16_t dm                                                      : 1;
    uint16_t zm                                                      : 1;
    uint16_t om                                                      : 1;
    uint16_t um                                                      : 1;
    uint16_t pm                                                      : 1;
    uint16_t reserved_1                                              : 2;
    uint16_t pc                                                      : 2;
    uint16_t rc                                                      : 2;
    uint16_t y                                                       : 1;
  };

  uint16_t flags;
} fcw;

typedef union {
  struct {
    uint16_t ie                                                      : 1;
    uint16_t de                                                      : 1;
    uint16_t ze                                                      : 1;
    uint16_t oe                                                      : 1;
    uint16_t ue                                                      : 1;
    uint16_t pe                                                      : 1;
    uint16_t sf                                                      : 1;
    uint16_t es                                                      : 1;
    uint16_t c0                                                      : 1;
    uint16_t c1                                                      : 1;
    uint16_t c2                                                      : 1;
    uint16_t top                                                     : 3;
    uint16_t c3                                                      : 1;
    uint16_t b                                                       : 1;
  };

  uint16_t flags;
} fsw;

typedef union {
  struct {
    uint16_t tag0                                                    : 2;
    uint16_t tag1                                                    : 2;
    uint16_t tag2                                                    : 2;
    uint16_t tag3                                                    : 2;
    uint16_t tag4                                                    : 2;
    uint16_t tag5                                                    : 2;
    uint16_t tag6                                                    : 2;
    uint16_t tag7                                                    : 2;
  };

  uint16_t flags;
} ftw;

typedef union {
  struct {
    uint16_t opcode                                                  : 11;
  };

  uint16_t flags;
} fop;

typedef union {
  struct {
    uint64_t offset                                                  : 64;
  };

  uint64_t flags;
} fip;

typedef union {
  struct {
    uint64_t offset                                                  : 64;
  };

  uint64_t flags;
} fdp;

typedef union {
  struct {
    uint16_t selector                                                : 16;
  };

  uint16_t flags;
} fcs;

typedef union {
  struct {
    uint16_t selector                                                : 16;
  };

  uint16_t flags;
} fds;

typedef union {
  struct {
    uint32_t offset                                                  : 32;
  };

  uint32_t flags;
} eip;

typedef union {
  struct {
    uint32_t offset                                                  : 32;
  };

  uint32_t flags;
} dp;

typedef enum {
  valid                                                        = 0x00000000,
  zero                                                         = 0x00000001,
  special                                                      = 0x00000002,
  empty                                                        = 0x00000003,
} x87_tag;

typedef enum {
  nearest                                                      = 0x00000000,
  down                                                         = 0x00000001,
  up                                                           = 0x00000002,
  truncate                                                     = 0x00000003,
} x87_rounding;

typedef enum {
  x87_precision_single                                         = 0x00000000,
  x87_precision_reserved                                       = 0x00000001,
  x87_precision_double                                         = 0x00000002,
  x87_precision_extended                                       = 0x00000003,
} x87_precision;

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
    uint32_t de                                                      : 1;
    uint32_t ze                                                      : 1;
    uint32_t oe                                                      : 1;
    uint32_t ue                                                      : 1;
    uint32_t pe                                                      : 1;
    uint32_t daz                                                     : 1;
    uint32_t im                                                      : 1;
    uint32_t dm                                                      : 1;
    uint32_t zm                                                      : 1;
    uint32_t om                                                      : 1;
    uint32_t um                                                      : 1;
    uint32_t pm                                                      : 1;
    uint32_t rc                                                      : 2;
    uint32_t fz                                                      : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t mm                                                      : 1;
  };

  uint32_t flags;
} mxcsr;

typedef union {
  struct {
    uint32_t ie                                                      : 1;
    uint32_t de                                                      : 1;
    uint32_t ze                                                      : 1;
    uint32_t oe                                                      : 1;
    uint32_t ue                                                      : 1;
    uint32_t pe                                                      : 1;
    uint32_t daz                                                     : 1;
    uint32_t im                                                      : 1;
    uint32_t dm                                                      : 1;
    uint32_t zm                                                      : 1;
    uint32_t om                                                      : 1;
    uint32_t um                                                      : 1;
    uint32_t pm                                                      : 1;
    uint32_t rc                                                      : 2;
    uint32_t fz                                                      : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t mm                                                      : 1;
  };

  uint32_t flags;
} mxcsr_mask;

typedef enum {
  mxcsr_round_nearest                                          = 0x00000000,
  mxcsr_round_down                                             = 0x00000001,
  mxcsr_round_up                                               = 0x00000002,
  mxcsr_round_truncate                                         = 0x00000003,
} mxcsr_rounding;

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
    uint64_t sse                                                     : 1;
    uint64_t ymm                                                     : 1;
    uint64_t reserved_1                                              : 2;
    uint64_t k                                                       : 1;
    uint64_t zmm_hi256                                               : 1;
    uint64_t hi16_zmm                                                : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t mpk                                                     : 1;
    uint64_t reserved_3                                              : 52;
    uint64_t lwp                                                     : 1;
    uint64_t x                                                       : 1;
  };

  uint64_t flags;
} xcr0;

typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t cet_u                                                   : 1;
    uint64_t cet_s                                                   : 1;
  };

  uint64_t flags;
} xss_register;

typedef union {
  struct {
    uint64_t x87                                                     : 1;
    uint64_t sse                                                     : 1;
    uint64_t ymm                                                     : 1;
    uint64_t reserved_1                                              : 2;
    uint64_t k                                                       : 1;
    uint64_t zmm_hi256                                               : 1;
    uint64_t hi16_zmm                                                : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t mpk                                                     : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t cet_u                                                   : 1;
    uint64_t cet_s                                                   : 1;
    uint64_t reserved_4                                              : 49;
    uint64_t lwp                                                     : 1;
  };

  uint64_t flags;
} xstate_bv;

typedef union {
  struct {
    uint64_t x87                                                     : 1;
    uint64_t sse                                                     : 1;
    uint64_t ymm                                                     : 1;
    uint64_t reserved_1                                              : 2;
    uint64_t k                                                       : 1;
    uint64_t zmm_hi256                                               : 1;
    uint64_t hi16_zmm                                                : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t mpk                                                     : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t cet_u                                                   : 1;
    uint64_t cet_s                                                   : 1;
    uint64_t reserved_4                                              : 49;
    uint64_t lwp                                                     : 1;
    uint64_t compacted_format                                        : 1;
  };

  uint64_t flags;
} xcomp_bv;

typedef enum {
  xsave_state_component_x87                                    = 0x00000000,
  xsave_state_component_sse                                    = 0x00000001,
  xsave_state_component_ymm                                    = 0x00000002,
  xsave_state_component_k                                      = 0x00000005,
  xsave_state_component_zmm_hi256                              = 0x00000006,
  xsave_state_component_hi16_zmm                               = 0x00000007,
  xsave_state_component_mpk                                    = 0x00000009,
  xsave_state_component_cet_u                                  = 0x0000000B,
  xsave_state_component_cet_s                                  = 0x0000000C,
  xsave_state_component_lwp                                    = 0x0000003E,
} xsave_state_component;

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
    uint64_t wr_shstk_en                                             : 1;
    uint64_t reserved                                                : 62;
  };

  uint64_t flags;
} u_cet;

typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
    uint64_t wr_shstk_en                                             : 1;
    uint64_t reserved                                                : 62;
  };

  uint64_t flags;
} s_cet;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
  };

  uint64_t flags;
} ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
  };

  uint64_t flags;
} pl0_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
  };

  uint64_t flags;
} pl1_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
  };

  uint64_t flags;
} pl2_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
  };

  uint64_t flags;
} pl3_ssp;

typedef union {
  struct {
    uint64_t linear_address                                          : 64;
  };

  uint64_t flags;
} isst_addr;

typedef union {
  struct {
    uint64_t busy                                                    : 1;
    uint64_t rsvd                                                    : 2;
    uint64_t linear_address                                          : 61;
  };

  uint64_t flags;
} shadow_stack_supervisor_token;

typedef union {
  struct {
    uint64_t mode                                                    : 1;
    uint64_t busy                                                    : 1;
    uint64_t ssp_restore_value                                       : 62;
  };

  uint64_t flags;
} shadow_stack_restore_token;

typedef union {
  struct {
    uint64_t mode                                                    : 1;
    uint64_t busy                                                    : 1;
    uint64_t previous_ssp                                            : 62;
  };

  uint64_t flags;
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
    uint64_t reserved_1                                              : 20;
    uint64_t cos                                                     : 4;
  };

  uint64_t flags;
} pqr_assoc;

typedef union {
  struct {
    uint64_t rmid                                                    : 12;
    uint64_t reserved_1                                              : 19;
    uint64_t rmid_en                                                 : 1;
    uint64_t cos                                                     : 4;
    uint64_t reserved_2                                              : 11;
    uint64_t cos_en                                                  : 1;
    uint64_t reserved_3                                              : 15;
    uint64_t plza_en                                                 : 1;
  };

  uint64_t flags;
} pqr_plza_assoc;

typedef union {
  struct {
    uint64_t evt_id                                                  : 8;
    uint64_t reserved_1                                              : 23;
    uint64_t ext_evt_id                                              : 1;
    uint64_t rmid                                                    : 12;
  };

  uint64_t flags;
} qm_evtsel;

typedef union {
  struct {
    uint64_t cnt                                                     : 62;
    uint64_t u                                                       : 1;
    uint64_t e                                                       : 1;
  };

  uint64_t flags;
} qm_ctr;

typedef union {
  struct {
    uint64_t lclfill                                                 : 1;
    uint64_t rmtfill                                                 : 1;
    uint64_t lclntwr                                                 : 1;
    uint64_t rmtntwr                                                 : 1;
    uint64_t lclslowfill                                             : 1;
    uint64_t rmtslowfill                                             : 1;
    uint64_t victimbw                                                : 1;
  };

  uint64_t flags;
} qos_evt_cfg_n;

typedef union {
  struct {
    uint64_t bwtype                                                  : 32;
    uint64_t bwsrc                                                   : 15;
    uint64_t iscos                                                   : 1;
    uint64_t ctrid                                                   : 12;
    uint64_t reserved_1                                              : 2;
    uint64_t ctren                                                   : 1;
    uint64_t cfgen                                                   : 1;
  };

  uint64_t flags;
} l3_qos_abmc_cfg;

typedef union {
  struct {
    uint64_t bwtype                                                  : 32;
    uint64_t bwsrc                                                   : 15;
    uint64_t iscos                                                   : 1;
    uint64_t ctrid                                                   : 12;
    uint64_t reserved_1                                              : 2;
    uint64_t ctren                                                   : 1;
    uint64_t cfgerr                                                  : 1;
  };

  uint64_t flags;
} l3_qos_abmc_dsc;

typedef union {
  struct {
    uint64_t abmc_en                                                 : 1;
    uint64_t sdciae_en                                               : 1;
  };

  uint64_t flags;
} l3_qos_ext_cfg;

typedef union {
  struct {
    uint64_t mask                                                    : 32;
  };

  uint64_t flags;
} l3_mask_n;

typedef union {
  struct {
    uint64_t cdp_en                                                  : 1;
  };

  uint64_t flags;
} l3_qos_cfg1;

typedef union {
  struct {
    uint64_t bw                                                      : 63;
    uint64_t u                                                       : 1;
  };

  uint64_t flags;
} l3qos_bw_control_n;

typedef union {
  struct {
    uint64_t smbw                                                    : 63;
    uint64_t u                                                       : 1;
  };

  uint64_t flags;
} l3qos_smbw_control_n;

typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
    uint64_t u                                                       : 1;
  };

  uint64_t flags;
} l3qos_gl_bw_control_n;

typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
    uint64_t u                                                       : 1;
  };

  uint64_t flags;
} l3qos_gl_slowbw_control_n;

typedef enum {
  l3occmon                                                     = 0x00000001,
  l3bwmonevt0                                                  = 0x00000002,
  l3bwmonevt1                                                  = 0x00000003,
} qos_event_id;

typedef enum {
  l3cacheabmc                                                  = 0x00000001,
} qos_ext_event_id;

typedef enum {
  l3_cache                                                     = 0x00000001,
} qos_resource_type;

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
    uint64_t ire                                                     : 1;
    uint64_t bre                                                     : 1;
    uint64_t dme                                                     : 1;
    uint64_t cnh                                                     : 1;
    uint64_t rnh                                                     : 1;
    uint64_t reserved_2                                              : 22;
    uint64_t cont                                                    : 1;
    uint64_t ptsc                                                    : 1;
    uint64_t int_                                                    : 1;
    uint64_t coreid                                                  : 8;
    uint64_t vector                                                  : 8;
  };

  uint64_t flags;
} lwp_cfg_layout;

typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  uint64_t flags;
} lwp_cbaddr_layout;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t val                                                     : 1;
    uint32_t ire                                                     : 1;
    uint32_t bre                                                     : 1;
    uint32_t dme                                                     : 1;
    uint32_t cnh                                                     : 1;
    uint32_t rnh                                                     : 1;
    uint32_t reserved_2                                              : 22;
    uint32_t cont                                                    : 1;
    uint32_t ptsc                                                    : 1;
    uint32_t int_                                                    : 1;
  };

  uint32_t flags;
} lwpcb_flags;

typedef union {
  struct {
    uint32_t min_latency                                             : 8;
    uint32_t clf                                                     : 1;
    uint32_t nbc                                                     : 1;
    uint32_t rdc                                                     : 1;
    uint32_t ram                                                     : 1;
    uint32_t oth                                                     : 1;
    uint32_t reserved_1                                              : 12;
    uint32_t nmb                                                     : 1;
    uint32_t npb                                                     : 1;
    uint32_t nab                                                     : 1;
    uint32_t ncb                                                     : 1;
    uint32_t nrb                                                     : 1;
    uint32_t ipi                                                     : 1;
    uint32_t ipf                                                     : 1;
  };

  uint32_t flags;
} lwpcb_filters;

typedef union {
  struct {
    uint64_t event_interval                                          : 26;
    uint64_t reserved_1                                              : 6;
    uint64_t event_counter                                           : 26;
  };

  uint64_t flags;
} lwpcb_event_spec;

typedef union {
  struct {
    uint16_t reserved_1                                              : 12;
    uint16_t fus                                                     : 1;
    uint16_t prv                                                     : 1;
    uint16_t prd                                                     : 1;
    uint16_t tkn                                                     : 1;
  };

  uint16_t flags;
} lwp_branch_flags;

typedef union {
  struct {
    uint16_t reserved_1                                              : 12;
    uint16_t dav                                                     : 1;
    uint16_t src                                                     : 3;
  };

  uint16_t flags;
} lwp_dcache_flags;

typedef union {
  struct {
    uint16_t reserved_1                                              : 1;
    uint16_t counter1                                                : 1;
    uint16_t countern                                                : 5;
  };

  uint16_t flags;
} lwp_xsave_cntr_flags;

typedef union {
  struct {
    uint32_t buffer_size                                             : 28;
    uint32_t random                                                  : 4;
  };

  uint32_t flags;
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
    uint32_t reserved_27_31                                          : 4;
  };

  uint32_t flags;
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

typedef enum {
  reserved_0                                                   = 0x00000000,
  programmed_value_sample                                      = 0x00000001,
  instructions_retired                                         = 0x00000002,
  branches_retired                                             = 0x00000003,
  dcache_misses                                                = 0x00000004,
  cpu_clocks_not_halted                                        = 0x00000005,
  cpu_reference_clocks_not_halted                              = 0x00000006,
  programmed_event                                             = 0x000000FF,
} lwp_event_id;

typedef enum {
  no_valid_status                                              = 0x00000000,
  local_l3_cache                                               = 0x00000001,
  remote_cpu_or_l3_cache                                       = 0x00000002,
  dram                                                         = 0x00000003,
  reserved_remote_cache                                        = 0x00000004,
  reserved_5                                                   = 0x00000005,
  reserved_6                                                   = 0x00000006,
  other                                                        = 0x00000007,
} lwp_dcache_src;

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
    uint64_t ibs_fetch_cnt                                           : 16;
    uint64_t ibs_fetch_lat                                           : 16;
    uint64_t ibs_fetch_en                                            : 1;
    uint64_t ibs_fetch_val                                           : 1;
    uint64_t ibs_fetch_comp                                          : 1;
    uint64_t ibs_ic_miss                                             : 1;
    uint64_t ibs_phy_addr_valid                                      : 1;
    uint64_t ibs_l1tlb_pg_sz                                         : 2;
    uint64_t ibs_l1tlb_miss                                          : 1;
    uint64_t ibs_fetch_l2tlb_miss                                    : 1;
    uint64_t ibs_rand_en                                             : 1;
    uint64_t ibs_fetch_l2miss                                        : 1;
    uint64_t ibs_l3miss_only                                         : 1;
    uint64_t ibs_fetch_oc_miss                                       : 1;
    uint64_t ibs_fetch_l3miss                                        : 1;
  };

  uint64_t flags;
} ibs_fetch_ctl;

typedef union {
  struct {
    uint64_t ibs_fetch_lin_ad                                        : 64;
  };

  uint64_t flags;
} ibs_fetch_lin_ad;

typedef union {
  struct {
    uint64_t ibs_fetch_phys_ad                                       : 52;
  };

  uint64_t flags;
} ibs_fetch_phys_ad;

typedef union {
  struct {
    uint64_t ibs_fetch_itlb_refill_lat                               : 16;
  };

  uint64_t flags;
} ibs_fetch_extd_ctl;

typedef union {
  struct {
    uint64_t ibs_fetch_dis                                           : 1;
    uint64_t ibs_fetch_lat_filter                                    : 4;
    uint64_t ibs_fetch_excl_addr63eq1                                : 1;
    uint64_t ibs_fetch_excl_addr63eq0                                : 1;
  };

  uint64_t flags;
} ibs_fetch_ctl2;

typedef union {
  struct {
    uint64_t ibs_ext_lvt_offset                                      : 4;
    uint64_t reserved_1                                              : 4;
    uint64_t ibs_ext_lvt_offset_val                                  : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t ibs_mem_ext_lvt_offset                                  : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t ibs_mem_ext_lvt_offset_val                              : 1;
  };

  uint64_t flags;
} ibs_ctl;

typedef union {
  struct {
    uint64_t ibs_op_max_cnt_19_4                                     : 16;
    uint64_t ibs_op_l3miss_only                                      : 1;
    uint64_t ibs_op_en                                               : 1;
    uint64_t ibs_op_val                                              : 1;
    uint64_t ibs_op_cnt_ctl                                          : 1;
    uint64_t ibs_op_max_cnt_26_20                                    : 7;
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_op_cur_cnt                                          : 27;
    uint64_t ibs_op_lat_thrsh                                        : 4;
    uint64_t ibs_op_lat_flt_en                                       : 1;
  };

  uint64_t flags;
} ibs_op_ctl;

typedef union {
  struct {
    uint64_t ibs_op_rip                                              : 64;
  };

  uint64_t flags;
} ibs_op_rip;

typedef union {
  struct {
    uint64_t reserved_1                                              : 34;
    uint64_t ibs_op_return                                           : 1;
    uint64_t ibs_op_brn_taken                                        : 1;
    uint64_t ibs_op_brn_misp                                         : 1;
    uint64_t ibs_op_brn_ret                                          : 1;
    uint64_t ibs_rip_invalid                                         : 1;
  };

  uint64_t flags;
} ibs_op_data1;

typedef union {
  struct {
    uint64_t data                                                    : 64;
  };

  uint64_t flags;
} ibs_op_data2;

typedef union {
  struct {
    uint64_t ibs_ld_op                                               : 1;
    uint64_t ibs_st_op                                               : 1;
    uint64_t ibs_dc_l1tlb_miss                                       : 1;
    uint64_t ibs_dc_l2tlb_miss                                       : 1;
    uint64_t ibs_dc_page_size                                        : 2;
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_dc_miss                                             : 1;
    uint64_t ibs_dc_mis_acc                                          : 1;
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_dc_wc_mem_acc                                       : 1;
    uint64_t ibs_dc_uc_mem_acc                                       : 1;
    uint64_t ibs_dc_locked_op                                        : 1;
    uint64_t ibs_dc_miss_no_mab_alloc                                : 1;
    uint64_t ibs_dc_lin_addr_valid                                   : 1;
    uint64_t ibs_dc_phy_addr_valid                                   : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_dc_l2miss                                           : 1;
    uint64_t ibs_dc_sw_pf                                            : 1;
    uint64_t ibs_dc_mem_width                                        : 4;
    uint64_t ibs_dc_miss_open_mem_reqs                               : 6;
    uint64_t ibs_dc_miss_lat                                         : 16;
    uint64_t ibs_dc_tlb_refill_lat                                   : 16;
  };

  uint64_t flags;
} ibs_op_data3;

typedef union {
  struct {
    uint64_t ibs_dc_lin_ad                                           : 64;
  };

  uint64_t flags;
} ibs_dc_lin_ad;

typedef union {
  struct {
    uint64_t ibs_dc_phys_ad                                          : 52;
  };

  uint64_t flags;
} ibs_dc_phys_ad;

typedef union {
  struct {
    uint64_t ibs_br_target                                           : 64;
  };

  uint64_t flags;
} ibs_br_target;

typedef union {
  struct {
    uint64_t ibs_op_dis                                              : 1;
    uint64_t ibs_op_excl_rip63eq0                                    : 1;
    uint64_t ibs_op_excl_rip63eq1                                    : 1;
    uint64_t ibs_op_strm_st_filter                                   : 1;
  };

  uint64_t flags;
} ibs_op_ctl2;

typedef union {
  struct {
    uint64_t ibs_buffer_en                                           : 1;
    uint64_t tsc_record_en                                           : 1;
    uint64_t reserved_1                                              : 10;
    uint64_t ibs_buffer_lin_addr                                     : 52;
  };

  uint64_t flags;
} ibs_buffer_base;

typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t ibs_buffer_size                                         : 17;
  };

  uint64_t flags;
} ibs_buffer_size;

typedef union {
  struct {
    uint64_t ibs_buffer_full                                         : 1;
    uint64_t ibs_buffer_fail                                         : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_buffer_tail                                         : 17;
  };

  uint64_t flags;
} ibs_buffer_tail;

typedef union {
  struct {
    uint64_t ibs_mem_max_cnt_19_4                                    : 16;
    uint64_t ibs_mem_l3miss_only                                     : 1;
    uint64_t ibs_mem_en                                              : 1;
    uint64_t ibs_mem_val                                             : 1;
    uint64_t ibs_mem_cnt_ctl                                         : 1;
    uint64_t ibs_mem_max_cnt_26_20                                   : 7;
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_cur_cnt                                         : 27;
    uint64_t ibs_mem_lat_thrsh                                       : 4;
    uint64_t ibs_mem_lat_flt_en                                      : 1;
  };

  uint64_t flags;
} ibs_mem_ctl;

typedef union {
  struct {
    uint64_t ibs_mem_dis                                             : 1;
    uint64_t ibs_mem_excl_rip63eq0                                   : 1;
    uint64_t ibs_mem_excl_rip63eq1                                   : 1;
    uint64_t ibs_mem_strm_st_filter                                  : 1;
  };

  uint64_t flags;
} ibs_mem_ctl2;

typedef union {
  struct {
    uint64_t data                                                    : 64;
  };

  uint64_t flags;
} ibs_mem_data2;

typedef union {
  struct {
    uint64_t ibs_mem_ld_op                                           : 1;
    uint64_t ibs_mem_st_op                                           : 1;
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_dc_miss                                         : 1;
    uint64_t ibs_mem_mis_acc                                         : 1;
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_mem_wc_mem_acc                                      : 1;
    uint64_t ibs_mem_uc_mem_acc                                      : 1;
    uint64_t ibs_mem_locked_op                                       : 1;
    uint64_t ibs_mem_miss_no_mab_alloc                               : 1;
    uint64_t ibs_mem_dc_lin_addr_valid                               : 1;
    uint64_t ibs_mem_dc_phy_addr_valid                               : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_mem_l2miss                                          : 1;
    uint64_t ibs_mem_sw_pf                                           : 1;
    uint64_t ibs_mem_width                                           : 4;
    uint64_t ibs_mem_dc_miss_open_reqs                               : 6;
    uint64_t ibs_mem_dc_miss_lat                                     : 16;
  };

  uint64_t flags;
} ibs_mem_data3;

typedef union {
  struct {
    uint64_t ibs_mem_rip                                             : 64;
  };

  uint64_t flags;
} ibs_mem_rip;

typedef union {
  struct {
    uint64_t ibs_mem_lin_ad                                          : 64;
  };

  uint64_t flags;
} ibs_mem_lin_ad;

typedef union {
  struct {
    uint64_t ibs_mem_phys_ad                                         : 52;
  };

  uint64_t flags;
} ibs_mem_phys_ad;

typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t size                                                    : 8;
  };

  uint64_t flags;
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

typedef enum {
  ibs_l1_tlb_page_size_size_4k                                 = 0x00000000,
  ibs_l1_tlb_page_size_size_2m                                 = 0x00000001,
  ibs_l1_tlb_page_size_size_1g                                 = 0x00000002,
  ibs_l1_tlb_page_size_size_4k_coalesced                       = 0x00000003,
} ibs_l1_tlb_page_size;

typedef enum {
  ibs_dc_page_size_size_4k                                     = 0x00000000,
  ibs_dc_page_size_size_2m                                     = 0x00000001,
  ibs_dc_page_size_size_1g                                     = 0x00000002,
  ibs_dc_page_size_reserved_3                                  = 0x00000003,
} ibs_dc_page_size;

typedef enum {
  ibs_dc_mem_width_no_info                                     = 0x00000000,
  ibs_dc_mem_width_byte                                        = 0x00000001,
  ibs_dc_mem_width_word                                        = 0x00000002,
  ibs_dc_mem_width_dword                                       = 0x00000003,
  ibs_dc_mem_width_qword                                       = 0x00000004,
  ibs_dc_mem_width_octword                                     = 0x00000005,
  ibs_dc_mem_width_size_32                                     = 0x00000006,
  ibs_dc_mem_width_size_64                                     = 0x00000007,
} ibs_dc_mem_width;

typedef enum {
  ibs_mem_width_no_info                                        = 0x00000000,
  ibs_mem_width_byte                                           = 0x00000001,
  ibs_mem_width_word                                           = 0x00000002,
  ibs_mem_width_dword                                          = 0x00000003,
  ibs_mem_width_qword                                          = 0x00000004,
  ibs_mem_width_octword                                        = 0x00000005,
  ibs_mem_width_size_32                                        = 0x00000006,
  ibs_mem_width_size_64                                        = 0x00000007,
} ibs_mem_width;

typedef enum {
  fetch                                                        = 0x00000001,
  execution                                                    = 0x00000002,
  tsc                                                          = 0x00000003,
} ibs_buffer_record_type;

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
    uint64_t mcredir                                                 : 1;
    uint64_t reserved_1                                              : 8;
    uint64_t seg                                                     : 3;
    uint64_t reserved_2                                              : 19;
    uint64_t type                                                    : 1;
    uint64_t val                                                     : 1;
    uint64_t str                                                     : 1;
    uint64_t rep                                                     : 1;
    uint64_t sz8                                                     : 1;
    uint64_t sz16                                                    : 1;
    uint64_t sz32                                                    : 1;
    uint64_t a16                                                     : 1;
    uint64_t a32                                                     : 1;
    uint64_t a64                                                     : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t tf                                                      : 1;
    uint64_t brp                                                     : 4;
    uint64_t port                                                    : 16;
  };

  uint64_t flags;
} vmcb_exitinfo1_smi;

typedef union {
  struct {
    uint64_t icrl_value_written                                      : 32;
    uint64_t icrh_value_written                                      : 32;
  };

  uint64_t flags;
} vmcb_exitinfo1_avic_incomplete_ipi;

typedef union {
  struct {
    uint64_t reserved_1                                              : 32;
    uint64_t r_w_if_set_write                                        : 1;
  };

  uint64_t flags;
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
    uint32_t cr1_read                                                : 1;
    uint32_t cr2_read                                                : 1;
    uint32_t cr3_read                                                : 1;
    uint32_t cr4_read                                                : 1;
    uint32_t cr5_read                                                : 1;
    uint32_t cr6_read                                                : 1;
    uint32_t cr7_read                                                : 1;
    uint32_t cr8_read                                                : 1;
    uint32_t cr9_read                                                : 1;
    uint32_t cr10_read                                               : 1;
    uint32_t cr11_read                                               : 1;
    uint32_t cr12_read                                               : 1;
    uint32_t cr13_read                                               : 1;
    uint32_t cr14_read                                               : 1;
    uint32_t cr15_read                                               : 1;
    uint32_t cr0_write                                               : 1;
    uint32_t cr1_write                                               : 1;
    uint32_t cr2_write                                               : 1;
    uint32_t cr3_write                                               : 1;
    uint32_t cr4_write                                               : 1;
    uint32_t cr5_write                                               : 1;
    uint32_t cr6_write                                               : 1;
    uint32_t cr7_write                                               : 1;
    uint32_t cr8_write                                               : 1;
    uint32_t cr9_write                                               : 1;
    uint32_t cr10_write                                              : 1;
    uint32_t cr11_write                                              : 1;
    uint32_t cr12_write                                              : 1;
    uint32_t cr13_write                                              : 1;
    uint32_t cr14_write                                              : 1;
    uint32_t cr15_write                                              : 1;
  };

  uint32_t flags;
} vmcb_intercept_vector0;

typedef union {
  struct {
    uint32_t dr0_read                                                : 1;
    uint32_t dr1_read                                                : 1;
    uint32_t dr2_read                                                : 1;
    uint32_t dr3_read                                                : 1;
    uint32_t dr4_read                                                : 1;
    uint32_t dr5_read                                                : 1;
    uint32_t dr6_read                                                : 1;
    uint32_t dr7_read                                                : 1;
    uint32_t dr8_read                                                : 1;
    uint32_t dr9_read                                                : 1;
    uint32_t dr10_read                                               : 1;
    uint32_t dr11_read                                               : 1;
    uint32_t dr12_read                                               : 1;
    uint32_t dr13_read                                               : 1;
    uint32_t dr14_read                                               : 1;
    uint32_t dr15_read                                               : 1;
    uint32_t dr0_write                                               : 1;
    uint32_t dr1_write                                               : 1;
    uint32_t dr2_write                                               : 1;
    uint32_t dr3_write                                               : 1;
    uint32_t dr4_write                                               : 1;
    uint32_t dr5_write                                               : 1;
    uint32_t dr6_write                                               : 1;
    uint32_t dr7_write                                               : 1;
    uint32_t dr8_write                                               : 1;
    uint32_t dr9_write                                               : 1;
    uint32_t dr10_write                                              : 1;
    uint32_t dr11_write                                              : 1;
    uint32_t dr12_write                                              : 1;
    uint32_t dr13_write                                              : 1;
    uint32_t dr14_write                                              : 1;
    uint32_t dr15_write                                              : 1;
  };

  uint32_t flags;
} vmcb_intercept_vector1;

typedef union {
  struct {
    uint32_t vector_0                                                : 1;
    uint32_t vector_1                                                : 1;
    uint32_t vector_2                                                : 1;
    uint32_t vector_3                                                : 1;
    uint32_t vector_4                                                : 1;
    uint32_t vector_5                                                : 1;
    uint32_t vector_6                                                : 1;
    uint32_t vector_7                                                : 1;
    uint32_t vector_8                                                : 1;
    uint32_t vector_9                                                : 1;
    uint32_t vector_10                                               : 1;
    uint32_t vector_11                                               : 1;
    uint32_t vector_12                                               : 1;
    uint32_t vector_13                                               : 1;
    uint32_t vector_14                                               : 1;
    uint32_t vector_15                                               : 1;
    uint32_t vector_16                                               : 1;
    uint32_t vector_17                                               : 1;
    uint32_t vector_18                                               : 1;
    uint32_t vector_19                                               : 1;
    uint32_t vector_20                                               : 1;
    uint32_t vector_21                                               : 1;
    uint32_t vector_22                                               : 1;
    uint32_t vector_23                                               : 1;
    uint32_t vector_24                                               : 1;
    uint32_t vector_25                                               : 1;
    uint32_t vector_26                                               : 1;
    uint32_t vector_27                                               : 1;
    uint32_t vector_28                                               : 1;
    uint32_t vector_29                                               : 1;
    uint32_t vector_30                                               : 1;
    uint32_t vector_31                                               : 1;
  };

  uint32_t flags;
} vmcb_intercept_vector2;

typedef union {
  struct {
    uint32_t intr                                                    : 1;
    uint32_t nmi                                                     : 1;
    uint32_t smi                                                     : 1;
    uint32_t init                                                    : 1;
    uint32_t vintr                                                   : 1;
    uint32_t cr0_write                                               : 1;
    uint32_t idtr_read                                               : 1;
    uint32_t gdtr_read                                               : 1;
    uint32_t ldtr_read                                               : 1;
    uint32_t tr_read                                                 : 1;
    uint32_t idtr_write                                              : 1;
    uint32_t gdtr_write                                              : 1;
    uint32_t ldtr_write                                              : 1;
    uint32_t tr_write                                                : 1;
    uint32_t rdtsc                                                   : 1;
    uint32_t rdpmc                                                   : 1;
    uint32_t pushf                                                   : 1;
    uint32_t popf                                                    : 1;
    uint32_t cpuid                                                   : 1;
    uint32_t rsm                                                     : 1;
    uint32_t iret                                                    : 1;
    uint32_t intn                                                    : 1;
    uint32_t invd                                                    : 1;
    uint32_t pause                                                   : 1;
    uint32_t hlt                                                     : 1;
    uint32_t invlpg                                                  : 1;
    uint32_t invlpga                                                 : 1;
    uint32_t ioio_prot                                               : 1;
    uint32_t msr_prot                                                : 1;
    uint32_t task_switch                                             : 1;
    uint32_t ferr_freeze                                             : 1;
    uint32_t shutdown                                                : 1;
  };

  uint32_t flags;
} vmcb_intercept_vector3;

typedef union {
  struct {
    uint32_t vmrun                                                   : 1;
    uint32_t vmmcall                                                 : 1;
    uint32_t vmload                                                  : 1;
    uint32_t vmsave                                                  : 1;
    uint32_t stgi                                                    : 1;
    uint32_t clgi                                                    : 1;
    uint32_t skinit                                                  : 1;
    uint32_t rdtscp                                                  : 1;
    uint32_t icebp                                                   : 1;
    uint32_t wbinvd                                                  : 1;
    uint32_t monitor                                                 : 1;
    uint32_t mwait                                                   : 1;
    uint32_t mwait_armed                                             : 1;
    uint32_t xsetbv                                                  : 1;
    uint32_t rdpru                                                   : 1;
    uint32_t efer_write_trap                                         : 1;
    uint32_t cr0_write_trap                                          : 1;
    uint32_t reserved_1                                              : 2;
    uint32_t cr3_write_trap                                          : 1;
    uint32_t cr4_write_trap                                          : 1;
  };

  uint32_t flags;
} vmcb_intercept_vector4;

typedef union {
  struct {
    uint32_t invlpgb_all                                             : 1;
    uint32_t invlpgb_illegal                                         : 1;
    uint32_t invpcid                                                 : 1;
    uint32_t mcommit                                                 : 1;
    uint32_t tlbsync                                                 : 1;
    uint32_t bus_lock                                                : 1;
    uint32_t hlt_virtual_interrupt                                   : 1;
  };

  uint32_t flags;
} vmcb_intercept_vector5;

typedef union {
  struct {
    uint64_t asid                                                    : 32;
    uint64_t tlb_control                                             : 8;
    uint64_t allow_larger_rap                                        : 1;
    uint64_t clear_rap                                               : 1;
  };

  uint64_t flags;
} vmcb_asid_tlb_control;

typedef union {
  struct {
    uint64_t v_tpr                                                   : 8;
    uint64_t v_irq                                                   : 1;
    uint64_t vgif                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t v_nmi                                                   : 1;
    uint64_t v_nmi_mask                                              : 1;
    uint64_t reserved_2                                              : 3;
    uint64_t v_intr_prio                                             : 4;
    uint64_t v_ign_tpr                                               : 1;
    uint64_t reserved_3                                              : 3;
    uint64_t v_intr_masking                                          : 1;
    uint64_t vgif_en                                                 : 1;
    uint64_t v_nmi_enable                                            : 1;
    uint64_t reserved_4                                              : 3;
    uint64_t x2avic_enable                                           : 1;
    uint64_t avic_enable                                             : 1;
    uint64_t v_intr_vector                                           : 8;
  };

  uint64_t flags;
} vmcb_virq;

typedef union {
  struct {
    uint64_t interrupt_shadow                                        : 1;
    uint64_t guest_interrupt_mask                                    : 1;
  };

  uint64_t flags;
} vmcb_control_flags;

typedef union {
  struct {
    uint64_t np_enable                                               : 1;
    uint64_t sev_enable                                              : 1;
    uint64_t sev_es_enable                                           : 1;
    uint64_t gmet                                                    : 1;
    uint64_t sss_check_en                                            : 1;
    uint64_t vte                                                     : 1;
    uint64_t rogpt_en                                                : 1;
    uint64_t invlpgb_en                                              : 1;
    uint64_t gaat_en                                                 : 1;
    uint64_t paging_write_en                                         : 1;
    uint64_t verify_paging_write_en                                  : 1;
    uint64_t pml_en                                                  : 1;
  };

  uint64_t flags;
} vmcb_np_flags;

typedef union {
  struct {
    uint64_t apic_bar                                                : 52;
  };

  uint64_t flags;
} vmcb_avic_bar;

typedef union {
  struct {
    uint64_t vector                                                  : 8;
    uint64_t type                                                    : 3;
    uint64_t ev                                                      : 1;
    uint64_t reserved_1                                              : 19;
    uint64_t v                                                       : 1;
    uint64_t errorcode                                               : 32;
  };

  uint64_t flags;
} vmcb_eventinj;

typedef union {
  struct {
    uint64_t lbr_virt_en                                             : 1;
    uint64_t vmsave_vmload_virt_en                                   : 1;
    uint64_t ibs_virt_en                                             : 1;
    uint64_t pmc_virt_en                                             : 1;
  };

  uint64_t flags;
} vmcb_misc_flags;

typedef union {
  struct {
    uint64_t apic_backing_page                                       : 52;
  };

  uint64_t flags;
} vmcb_avic_apic_backing_page;

typedef union {
  struct {
    uint64_t reserved_1                                              : 12;
    uint64_t pointer                                                 : 40;
  };

  uint64_t flags;
} vmcb_avic_logical_table;

typedef union {
  struct {
    uint64_t physical_max_index                                      : 12;
    uint64_t pointer                                                 : 40;
  };

  uint64_t flags;
} vmcb_avic_physical_table;

typedef union {
  struct {
    uint64_t reserved_1                                              : 12;
    uint64_t pointer                                                 : 40;
  };

  uint64_t flags;
} vmcb_vmsa_pointer;

typedef union {
  struct {
    uint64_t cpl                                                     : 8;
  };

  uint64_t flags;
} vmcb_vmgexit_cpl;

typedef union {
  struct {
    uint64_t count                                                   : 16;
  };

  uint64_t flags;
} vmcb_bus_lock_threshold_counter;

typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t pwt                                                     : 1;
    uint64_t pcd                                                     : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t pointer                                                 : 40;
  };

  uint64_t flags;
} vmcb_gaat_pointer;

typedef union {
  struct {
    uint64_t prefix_width                                            : 6;
  };

  uint64_t flags;
} vmcb_gaat_prefix;

typedef union {
  struct {
    uint32_t update_irr                                              : 1;
  };

  uint32_t flags;
} vmcb_update_irr;

typedef union {
  struct {
    uint64_t features                                                : 62;
    uint64_t reserved_1                                              : 1;
    uint64_t enable                                                  : 1;
  };

  uint64_t flags;
} vmcb_allowed_sev_features;

typedef union {
  struct {
    uint64_t features                                                : 62;
  };

  uint64_t flags;
} vmcb_guest_sev_features;

typedef union {
  struct {
    uint64_t intercepts                                              : 1;
    uint64_t iopm                                                    : 1;
    uint64_t asid                                                    : 1;
    uint64_t tpr                                                     : 1;
    uint64_t np                                                      : 1;
    uint64_t crx                                                     : 1;
    uint64_t drx                                                     : 1;
    uint64_t dt                                                      : 1;
    uint64_t seg                                                     : 1;
    uint64_t cr2                                                     : 1;
    uint64_t lbr                                                     : 1;
    uint64_t avic                                                    : 1;
    uint64_t cet                                                     : 1;
  };

  uint64_t flags;
} vmcb_clean;

typedef union {
  struct {
    uint64_t vector                                                  : 8;
    uint64_t type                                                    : 3;
    uint64_t ev                                                      : 1;
    uint64_t reserved_1                                              : 19;
    uint64_t v                                                       : 1;
    uint64_t errorcode                                               : 32;
  };

  uint64_t flags;
} vmcb_exitintinfo;

typedef union {
  struct {
    uint64_t exitcode                                                : 64;
  };

  uint64_t flags;
} vmcb_exitcode;

typedef union {
  struct {
    uint64_t p                                                       : 1;
    uint64_t rw                                                      : 1;
    uint64_t us                                                      : 1;
    uint64_t rsv                                                     : 1;
    uint64_t id                                                      : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ss                                                      : 1;
    uint64_t reserved_2                                              : 24;
    uint64_t rmp                                                     : 1;
    uint64_t final_gpa                                               : 1;
    uint64_t guest_page_table                                        : 1;
    uint64_t enc                                                     : 1;
    uint64_t sizem                                                   : 1;
    uint64_t vmpl                                                    : 1;
    uint64_t sss                                                     : 1;
    uint64_t vpw                                                     : 1;
  };

  uint64_t flags;
} vmcb_exitinfo1_npf;

typedef union {
  struct {
    uint64_t index                                                   : 12;
    uint64_t reserved_1                                              : 20;
    uint64_t id                                                      : 32;
  };

  uint64_t flags;
} vmcb_exitinfo2_avic_incomplete_ipi;

typedef union {
  struct {
    uint64_t vector                                                  : 8;
  };

  uint64_t flags;
} vmcb_exitinfo2_avic_noaccel;

typedef union {
  struct {
    uint64_t physical_apic_id                                        : 8;
  };

  uint64_t flags;
} avic_doorbell;

typedef union {
  struct {
    uint64_t host_physical_apic_id                                   : 12;
    uint64_t backing_page_pointer                                    : 40;
    uint64_t reserved_1                                              : 10;
    uint64_t ir                                                      : 1;
    uint64_t v                                                       : 1;
  };

  uint64_t flags;
} avic_physical_table_entry;

typedef union {
  struct {
    uint32_t guest_physical_apic_id                                  : 8;
    uint32_t reserved_1                                              : 23;
    uint32_t v                                                       : 1;
  };

  uint32_t flags;
} avic_logical_table_entry;

typedef union {
  struct {
    uint8_t vmpl                                                    : 8;
  };

  uint8_t flags;
} vmpl;

typedef union {
  struct {
    uint8_t rd                                                      : 1;
    uint8_t wr                                                      : 1;
    uint8_t xu                                                      : 1;
    uint8_t xs                                                      : 1;
    uint8_t sss                                                     : 1;
  };

  uint8_t flags;
} vmpl_permission;

typedef union {
  struct {
    uint64_t covered_size                                            : 20;
    uint64_t seg_rmp_base                                            : 32;
  };

  uint64_t flags;
} rmp_segment_table_entry;

typedef enum {
  invalid_interrupt_type                                       = 0x00000000,
  ipi_target_not_running                                       = 0x00000001,
  invalid_ipi_target                                           = 0x00000002,
  invalid_backing_page_pointer                                 = 0x00000003,
  invalid_ipi_vector                                           = 0x00000004,
  unaccelerated_ipi                                            = 0x00000005,
} avic_incomplete_ipi_id;

typedef union {
  struct {
    uint64_t snp_active                                              : 1;
    uint64_t vtom                                                    : 1;
    uint64_t reflect_vc                                              : 1;
    uint64_t restricted_injection                                    : 1;
    uint64_t alternate_injection                                     : 1;
    uint64_t debug_virtualization                                    : 1;
    uint64_t prevent_host_ibs                                        : 1;
    uint64_t btb_isolation                                           : 1;
    uint64_t vmpl_sss                                                : 1;
    uint64_t secure_tsc                                              : 1;
    uint64_t vmgexit_parameter                                       : 1;
    uint64_t pmc_virtualization                                      : 1;
    uint64_t ibs_virtualization                                      : 1;
    uint64_t guest_intercept_ctl                                     : 1;
    uint64_t vmsa_reg_prot                                           : 1;
    uint64_t smt_protection                                          : 1;
    uint64_t secure_avic                                             : 1;
    uint64_t enhanced_smt_protection                                 : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t ibpb_on_entry                                           : 1;
  };

  uint64_t flags;
} sev_features;

typedef union {
  struct {
    uint64_t v_tpr                                                   : 8;
    uint64_t v_irq                                                   : 1;
    uint64_t vgif                                                    : 1;
    uint64_t int_shadow                                              : 1;
    uint64_t v_nmi                                                   : 1;
    uint64_t v_nmi_mask                                              : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t v_intr_prio                                             : 4;
    uint64_t v_ign_tpr                                               : 1;
    uint64_t reserved_2                                              : 5;
    uint64_t v_nmi_enable                                            : 1;
    uint64_t reserved_3                                              : 5;
    uint64_t v_intr_vector                                           : 8;
    uint64_t reserved_4                                              : 23;
    uint64_t busy                                                    : 1;
  };

  uint64_t flags;
} vmsa_vintr_ctrl;

typedef union {
  struct {
    uint64_t rdmsr_fs_base                                           : 1;
    uint64_t wrmsr_fs_base                                           : 1;
    uint64_t rdmsr_gs_base                                           : 1;
    uint64_t wrmsr_gs_base                                           : 1;
    uint64_t rdmsr_kernel_gs_base                                    : 1;
    uint64_t wrmsr_kernel_gs_base                                    : 1;
    uint64_t rdmsr_efer                                              : 1;
    uint64_t wrmsr_efer                                              : 1;
    uint64_t rdmsr_star                                              : 1;
    uint64_t wrmsr_star                                              : 1;
    uint64_t rdmsr_lstar                                             : 1;
    uint64_t wrmsr_lstar                                             : 1;
    uint64_t rdmsr_cstar                                             : 1;
    uint64_t wrmsr_cstar                                             : 1;
    uint64_t rdmsr_sf_mask                                           : 1;
    uint64_t wrmsr_sf_mask                                           : 1;
    uint64_t rdmsr_sysenter_cs                                       : 1;
    uint64_t wrmsr_sysenter_cs                                       : 1;
    uint64_t rdmsr_sysenter_rsp                                      : 1;
    uint64_t wrmsr_sysenter_rsp                                      : 1;
    uint64_t rdmsr_sysenter_rip                                      : 1;
    uint64_t wrmsr_sysenter_rip                                      : 1;
    uint64_t rdmsr_cet_u                                             : 1;
    uint64_t wrmsr_cet_u                                             : 1;
    uint64_t rdmsr_cet_s                                             : 1;
    uint64_t wrmsr_cet_s                                             : 1;
    uint64_t rdmsr_pl0_ssp                                           : 1;
    uint64_t wrmsr_pl0_ssp                                           : 1;
    uint64_t rdmsr_pl1_ssp                                           : 1;
    uint64_t wrmsr_pl1_ssp                                           : 1;
    uint64_t rdmsr_pl2_ssp                                           : 1;
    uint64_t wrmsr_pl2_ssp                                           : 1;
    uint64_t rdmsr_pl3_ssp                                           : 1;
    uint64_t wrmsr_pl3_ssp                                           : 1;
    uint64_t rdmsr_isst_addr                                         : 1;
    uint64_t wrmsr_isst_addr                                         : 1;
    uint64_t rdmsr_xss                                               : 1;
    uint64_t wrmsr_xss                                               : 1;
    uint64_t rdmsr_dbg_ctl                                           : 1;
    uint64_t wrmsr_dbg_ctl                                           : 1;
    uint64_t rdmsr_last_br_from_ip                                   : 1;
    uint64_t wrmsr_last_br_from_ip                                   : 1;
    uint64_t rdmsr_last_br_to_ip                                     : 1;
    uint64_t wrmsr_last_br_to_ip                                     : 1;
    uint64_t rdmsr_last_int_from_ip                                  : 1;
    uint64_t wrmsr_last_int_from_ip                                  : 1;
    uint64_t rdmsr_last_int_to_ip                                    : 1;
    uint64_t wrmsr_last_int_to_ip                                    : 1;
    uint64_t rdmsr_lbr_select                                        : 1;
    uint64_t wrmsr_lbr_select                                        : 1;
    uint64_t rdmsr_debugextnctl                                      : 1;
    uint64_t wrmsr_debugextnctl                                      : 1;
    uint64_t rdmsr_dr0_addr_mask                                     : 1;
    uint64_t wrmsr_dr0_addr_mask                                     : 1;
    uint64_t rdmsr_dr1_addr_mask                                     : 1;
    uint64_t wrmsr_dr1_addr_mask                                     : 1;
    uint64_t rdmsr_dr2_addr_mask                                     : 1;
    uint64_t wrmsr_dr2_addr_mask                                     : 1;
    uint64_t rdmsr_dr3_addr_mask                                     : 1;
    uint64_t wrmsr_dr3_addr_mask                                     : 1;
    uint64_t rdmsr_spec_ctrl                                         : 1;
    uint64_t wrmsr_spec_ctrl                                         : 1;
    uint64_t rdmsr_pred_cmd                                          : 1;
    uint64_t wrmsr_pred_cmd                                          : 1;
  };

  uint64_t flags;
} vmsa_intercept_msr_vec0;

typedef union {
  struct {
    uint64_t rdmsr_perf_ctl0                                         : 1;
    uint64_t wrmsr_perf_ctl0                                         : 1;
    uint64_t rdmsr_perf_ctr0                                         : 1;
    uint64_t wrmsr_perf_ctr0                                         : 1;
    uint64_t rdmsr_perf_ctl1                                         : 1;
    uint64_t wrmsr_perf_ctl1                                         : 1;
    uint64_t rdmsr_perf_ctr1                                         : 1;
    uint64_t wrmsr_perf_ctr1                                         : 1;
    uint64_t rdmsr_perf_ctl2                                         : 1;
    uint64_t wrmsr_perf_ctl2                                         : 1;
    uint64_t rdmsr_perf_ctr2                                         : 1;
    uint64_t wrmsr_perf_ctr2                                         : 1;
    uint64_t rdmsr_perf_ctl3                                         : 1;
    uint64_t wrmsr_perf_ctl3                                         : 1;
    uint64_t rdmsr_perf_ctr3                                         : 1;
    uint64_t wrmsr_perf_ctr3                                         : 1;
    uint64_t rdmsr_perf_ctl4                                         : 1;
    uint64_t wrmsr_perf_ctl4                                         : 1;
    uint64_t rdmsr_perf_ctr4                                         : 1;
    uint64_t wrmsr_perf_ctr4                                         : 1;
    uint64_t rdmsr_perf_ctl5                                         : 1;
    uint64_t wrmsr_perf_ctl5                                         : 1;
    uint64_t rdmsr_perf_ctr5                                         : 1;
    uint64_t wrmsr_perf_ctr5                                         : 1;
    uint64_t reserved_1                                              : 8;
    uint64_t rdmsr_inst_ret_cnt                                      : 1;
    uint64_t wrmsr_inst_ret_cnt                                      : 1;
    uint64_t rdmsr_ibs_fetch_ctl                                     : 1;
    uint64_t wrmsr_ibs_fetch_ctl                                     : 1;
    uint64_t rdmsr_ibs_fetch_lin_addr                                : 1;
    uint64_t wrmsr_ibs_fetch_lin_addr                                : 1;
    uint64_t rdmsr_ibs_op_ctl                                        : 1;
    uint64_t wrmsr_ibs_op_ctl                                        : 1;
    uint64_t rdmsr_ibs_op_rip                                        : 1;
    uint64_t wrmsr_ibs_op_rip                                        : 1;
    uint64_t rdmsr_ibs_op_data                                       : 1;
    uint64_t wrmsr_ibs_op_data                                       : 1;
    uint64_t rdmsr_ibs_op_data2                                      : 1;
    uint64_t wrmsr_ibs_op_data2                                      : 1;
    uint64_t rdmsr_ibs_op_data3                                      : 1;
    uint64_t wrmsr_ibs_op_data3                                      : 1;
    uint64_t rdmsr_ibs_dc_linaddr                                    : 1;
    uint64_t wrmsr_ibs_dc_linaddr                                    : 1;
    uint64_t rdmsr_ibs_br_tgt_rip                                    : 1;
    uint64_t wrmsr_ibs_br_tgt_rip                                    : 1;
    uint64_t rdmsr_ibs_fetch_extd_ctl                                : 1;
    uint64_t wrmsr_ibs_fetch_extd_ctl                                : 1;
    uint64_t rdmsr_last_branch_stack_from_to                         : 1;
    uint64_t wrmsr_last_branch_stack_from_to                         : 1;
    uint64_t rdmsr_perf_global_sts                                   : 1;
    uint64_t wrmsr_perf_global_sts                                   : 1;
    uint64_t rdmsr_perf_global_ctl                                   : 1;
    uint64_t wrmsr_perf_global_ctl                                   : 1;
    uint64_t rdmsr_perf_global_sts_clr                               : 1;
    uint64_t wrmsr_perf_global_sts_clr                               : 1;
    uint64_t rdmsr_perf_global_sts_set                               : 1;
    uint64_t wrmsr_perf_global_sts_set                               : 1;
  };

  uint64_t flags;
} vmsa_intercept_msr_vec1;

typedef union {
  struct {
    uint64_t rdmsr_pat                                               : 1;
    uint64_t wrmsr_pat                                               : 1;
    uint64_t rdmsr_tsc_aux                                           : 1;
    uint64_t wrmsr_tsc_aux                                           : 1;
    uint64_t rdmsr_ghcb                                              : 1;
    uint64_t wrmsr_ghcb                                              : 1;
    uint64_t rdmsr_guest_tsc_freq                                    : 1;
    uint64_t wrmsr_guest_tsc_freq                                    : 1;
    uint64_t rdmsr_sev_status                                        : 1;
    uint64_t wrmsr_sev_status                                        : 1;
    uint64_t rdmsr_virtual_tom                                       : 1;
    uint64_t wrmsr_virtual_tom                                       : 1;
    uint64_t rdmsr_fred_rsp0                                         : 1;
    uint64_t wrmsr_fred_rsp0                                         : 1;
    uint64_t rdmsr_fred_rsp1                                         : 1;
    uint64_t wrmsr_fred_rsp1                                         : 1;
    uint64_t rdmsr_fred_rsp2                                         : 1;
    uint64_t wrmsr_fred_rsp2                                         : 1;
    uint64_t rdmsr_fred_rsp3                                         : 1;
    uint64_t wrmsr_fred_rsp3                                         : 1;
    uint64_t rdmsr_fred_stklvls                                      : 1;
    uint64_t wrmsr_fred_stklvls                                      : 1;
    uint64_t rdmsr_fred_ssp1                                         : 1;
    uint64_t wrmsr_fred_ssp1                                         : 1;
    uint64_t rdmsr_fred_ssp2                                         : 1;
    uint64_t wrmsr_fred_ssp2                                         : 1;
    uint64_t rdmsr_fred_ssp3                                         : 1;
    uint64_t wrmsr_fred_ssp3                                         : 1;
    uint64_t rdmsr_fred_config                                       : 1;
    uint64_t wrmsr_fred_config                                       : 1;
    uint64_t reserved_1                                              : 4;
    uint64_t rdmsr_ibsopctl2                                         : 1;
    uint64_t wrmsr_ibsopctl2                                         : 1;
    uint64_t rdmsr_ibsfetchctl2                                      : 1;
    uint64_t wrmsr_ibsfetchctl2                                      : 1;
    uint64_t rdmsr_ibsbufferbase_ibsbuffersize_ibsbuffertail         : 1;
    uint64_t wrmsr_ibsbufferbase_ibsbuffersize_ibsbuffertail         : 1;
  };

  uint64_t flags;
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

typedef enum {
  vmexit_cr_0_15_read                                          = 0x00000000,
  vmexit_cr_0_15_write                                         = 0x00000010,
  vmexit_dr_0_15_read                                          = 0x00000020,
  vmexit_dr_0_15_write                                         = 0x00000030,
  vmexit_excp_0_31                                             = 0x00000040,
  vmexit_intr                                                  = 0x00000060,
  vmexit_nmi                                                   = 0x00000061,
  vmexit_smi                                                   = 0x00000062,
  vmexit_init                                                  = 0x00000063,
  vmexit_vintr                                                 = 0x00000064,
  vmexit_cr0_sel_write                                         = 0x00000065,
  vmexit_idtr_read                                             = 0x00000066,
  vmexit_gdtr_read                                             = 0x00000067,
  vmexit_ldtr_read                                             = 0x00000068,
  vmexit_tr_read                                               = 0x00000069,
  vmexit_idtr_write                                            = 0x0000006A,
  vmexit_gdtr_write                                            = 0x0000006B,
  vmexit_ldtr_write                                            = 0x0000006C,
  vmexit_tr_write                                              = 0x0000006D,
  vmexit_rdtsc                                                 = 0x0000006E,
  vmexit_rdpmc                                                 = 0x0000006F,
  vmexit_pushf                                                 = 0x00000070,
  vmexit_popf                                                  = 0x00000071,
  vmexit_cpuid                                                 = 0x00000072,
  vmexit_rsm                                                   = 0x00000073,
  vmexit_iret                                                  = 0x00000074,
  vmexit_swint                                                 = 0x00000075,
  vmexit_invd                                                  = 0x00000076,
  vmexit_pause                                                 = 0x00000077,
  vmexit_hlt                                                   = 0x00000078,
  vmexit_invlpg                                                = 0x00000079,
  vmexit_invlpga                                               = 0x0000007A,
  vmexit_ioio                                                  = 0x0000007B,
  vmexit_msr                                                   = 0x0000007C,
  vmexit_task_switch                                           = 0x0000007D,
  vmexit_ferr_freeze                                           = 0x0000007E,
  vmexit_shutdown                                              = 0x0000007F,
  vmexit_vmrun                                                 = 0x00000080,
  vmexit_vmmcall                                               = 0x00000081,
  vmexit_vmload                                                = 0x00000082,
  vmexit_vmsave                                                = 0x00000083,
  vmexit_stgi                                                  = 0x00000084,
  vmexit_clgi                                                  = 0x00000085,
  vmexit_skinit                                                = 0x00000086,
  vmexit_rdtscp                                                = 0x00000087,
  vmexit_icebp                                                 = 0x00000088,
  vmexit_wbinvd                                                = 0x00000089,
  vmexit_monitor                                               = 0x0000008A,
  vmexit_mwait                                                 = 0x0000008B,
  vmexit_mwait_conditional                                     = 0x0000008C,
  vmexit_xsetbv                                                = 0x0000008D,
  vmexit_rdpru                                                 = 0x0000008E,
  vmexit_efer_write_trap                                       = 0x0000008F,
  vmexit_cr0_write_trap                                        = 0x00000090,
  vmexit_cr3_write_trap                                        = 0x00000093,
  vmexit_cr4_write_trap                                        = 0x00000094,
  vmexit_invlpgb                                               = 0x000000A0,
  vmexit_invlpgb_illegal                                       = 0x000000A1,
  vmexit_invpcid                                               = 0x000000A2,
  vmexit_mcommit                                               = 0x000000A3,
  vmexit_tlbsync                                               = 0x000000A4,
  vmexit_buslock                                               = 0x000000A5,
  vmexit_idle_hlt                                              = 0x000000A6,
  vmexit_npf                                                   = 0x00000400,
  vmexit_avic_incomplete_ipi                                   = 0x00000401,
  vmexit_avic_noaccel                                          = 0x00000402,
  vmexit_vmgexit                                               = 0x00000403,
  vmexit_pml_full                                              = 0x00000407,
} svm_exit_code;

#define VMEXIT_INVALID                                               0xFFFFFFFFFFFFFFFF
/**
 * @}
 */

/**
 * @defgroup enums \
 *           AMD64 register, operand-size, and encoding enumerations
 * @{
 */
typedef enum {
  rax                                                          = 0x00000000,
  rcx                                                          = 0x00000001,
  rdx                                                          = 0x00000002,
  rbx                                                          = 0x00000003,
  rsp                                                          = 0x00000004,
  rbp                                                          = 0x00000005,
  rsi                                                          = 0x00000006,
  rdi                                                          = 0x00000007,
  r8                                                           = 0x00000008,
  r9                                                           = 0x00000009,
  r10                                                          = 0x0000000A,
  r11                                                          = 0x0000000B,
  r12                                                          = 0x0000000C,
  r13                                                          = 0x0000000D,
  r14                                                          = 0x0000000E,
  r15                                                          = 0x0000000F,
} general_purpose_register;

typedef enum {
  register_size_bits_8                                         = 0x00000008,
  register_size_bits_16                                        = 0x00000010,
  register_size_bits_32                                        = 0x00000020,
  register_size_bits_64                                        = 0x00000040,
  register_size_bits_128                                       = 0x00000080,
  register_size_bits_256                                       = 0x00000100,
  register_size_bits_512                                       = 0x00000200,
} register_size;

typedef enum {
  seg_es                                                       = 0x00000000,
  seg_cs                                                       = 0x00000001,
  seg_ss                                                       = 0x00000002,
  seg_ds                                                       = 0x00000003,
  seg_fs                                                       = 0x00000004,
  seg_gs                                                       = 0x00000005,
} segment_register_encoding;

typedef enum {
  st0                                                          = 0x00000000,
  st1                                                          = 0x00000001,
  st2                                                          = 0x00000002,
  st3                                                          = 0x00000003,
  st4                                                          = 0x00000004,
  st5                                                          = 0x00000005,
  st6                                                          = 0x00000006,
  st7                                                          = 0x00000007,
} x87_register;

typedef enum {
  control_register_cr0                                         = 0x00000000,
  control_register_cr2                                         = 0x00000002,
  control_register_cr3                                         = 0x00000003,
  control_register_cr4                                         = 0x00000004,
  control_register_cr8                                         = 0x00000008,
} control_register;

typedef enum {
  debug_register_dr0                                           = 0x00000000,
  debug_register_dr1                                           = 0x00000001,
  debug_register_dr2                                           = 0x00000002,
  debug_register_dr3                                           = 0x00000003,
  debug_register_dr4                                           = 0x00000004,
  debug_register_dr5                                           = 0x00000005,
  debug_register_dr6                                           = 0x00000006,
  debug_register_dr7                                           = 0x00000007,
} debug_register;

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
  };

  uint32_t flags;
} cpuid_fn00000000_eax;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn00000000_ebx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn00000000_ecx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn00000000_edx;

#define CPUID_FN00000001                                             0x00000001
typedef union {
  struct {
    uint32_t stepping                                                : 4;
    uint32_t base_model                                              : 4;
    uint32_t base_family                                             : 4;
    uint32_t reserved_1                                              : 4;
    uint32_t ext_model                                               : 4;
    uint32_t ext_family                                              : 8;
  };

  uint32_t flags;
} cpuid_fn00000001_eax;

typedef union {
  struct {
    uint32_t field_8bit_brand_id                                     : 8;
    uint32_t cl_flush                                                : 8;
    uint32_t logical_processor_count                                 : 8;
    uint32_t local_apic_id                                           : 8;
  };

  uint32_t flags;
} cpuid_fn00000001_ebx;

typedef union {
  struct {
    uint32_t sse3                                                    : 1;
    uint32_t pclmulqdq                                               : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t monitor                                                 : 1;
    uint32_t reserved_2                                              : 5;
    uint32_t ssse3                                                   : 1;
    uint32_t reserved_3                                              : 2;
    uint32_t fma                                                     : 1;
    uint32_t cmpxchg16b                                              : 1;
    uint32_t reserved_4                                              : 5;
    uint32_t sse41                                                   : 1;
    uint32_t sse42                                                   : 1;
    uint32_t x2apic                                                  : 1;
    uint32_t movbe                                                   : 1;
    uint32_t popcnt                                                  : 1;
    uint32_t reserved_5                                              : 1;
    uint32_t aes                                                     : 1;
    uint32_t xsave                                                   : 1;
    uint32_t osxsave                                                 : 1;
    uint32_t avx                                                     : 1;
    uint32_t f16c                                                    : 1;
    uint32_t rdrand                                                  : 1;
  };

  uint32_t flags;
} cpuid_fn00000001_ecx;

typedef union {
  struct {
    uint32_t fpu                                                     : 1;
    uint32_t vme                                                     : 1;
    uint32_t de                                                      : 1;
    uint32_t pse                                                     : 1;
    uint32_t tsc                                                     : 1;
    uint32_t msr                                                     : 1;
    uint32_t pae                                                     : 1;
    uint32_t mce                                                     : 1;
    uint32_t cmpxchg8b                                               : 1;
    uint32_t apic                                                    : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t sys_enter_sys_exit                                      : 1;
    uint32_t mtrr                                                    : 1;
    uint32_t pge                                                     : 1;
    uint32_t mca                                                     : 1;
    uint32_t cmov                                                    : 1;
    uint32_t pat                                                     : 1;
    uint32_t pse36                                                   : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t clfsh                                                   : 1;
    uint32_t reserved_3                                              : 3;
    uint32_t mmx                                                     : 1;
    uint32_t fxsr                                                    : 1;
    uint32_t sse                                                     : 1;
    uint32_t sse2                                                    : 1;
    uint32_t reserved_4                                              : 1;
    uint32_t htt                                                     : 1;
  };

  uint32_t flags;
} cpuid_fn00000001_edx;

#define CPUID_FN00000002_00000004                                    0x00000002
#define CPUID_FN00000005                                             0x00000005
typedef union {
  struct {
    uint32_t mon_line_size_min                                       : 16;
  };

  uint32_t flags;
} cpuid_fn00000005_eax;

typedef union {
  struct {
    uint32_t mon_line_size_max                                       : 16;
  };

  uint32_t flags;
} cpuid_fn00000005_ebx;

typedef union {
  struct {
    uint32_t emx                                                     : 1;
    uint32_t ibe                                                     : 1;
  };

  uint32_t flags;
} cpuid_fn00000005_ecx;

#define CPUID_FN00000006                                             0x00000006
typedef union {
  struct {
    uint32_t reserved_1                                              : 2;
    uint32_t arat                                                    : 1;
  };

  uint32_t flags;
} cpuid_fn00000006_eax;

typedef union {
  struct {
    uint32_t eff_freq                                                : 1;
  };

  uint32_t flags;
} cpuid_fn00000006_ecx;

#define CPUID_FN00000007                                             0x00000007
typedef union {
  struct {
    uint32_t max_sub_fn                                              : 32;
  };

  uint32_t flags;
} cpuid_fn00000007_x0_eax;

typedef union {
  struct {
    uint32_t fsgsbase                                                : 1;
    uint32_t tscadjust                                               : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t bmi1                                                    : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t avx2                                                    : 1;
    uint32_t reserved_3                                              : 1;
    uint32_t smep                                                    : 1;
    uint32_t bmi2                                                    : 1;
    uint32_t erms                                                    : 1;
    uint32_t invpcid                                                 : 1;
    uint32_t reserved_4                                              : 1;
    uint32_t pqm                                                     : 1;
    uint32_t reserved_5                                              : 2;
    uint32_t pqe                                                     : 1;
    uint32_t avx512f                                                 : 1;
    uint32_t avx512dq                                                : 1;
    uint32_t rdseed                                                  : 1;
    uint32_t adx                                                     : 1;
    uint32_t smap                                                    : 1;
    uint32_t avx512_ifma                                             : 1;
    uint32_t reserved_6                                              : 1;
    uint32_t clflushopt                                              : 1;
    uint32_t clwb                                                    : 1;
    uint32_t reserved_7                                              : 3;
    uint32_t avx512cd                                                : 1;
    uint32_t sha                                                     : 1;
    uint32_t avx512bw                                                : 1;
    uint32_t avx512vl                                                : 1;
  };

  uint32_t flags;
} cpuid_fn00000007_x0_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t avx512_vbmi                                             : 1;
    uint32_t umip                                                    : 1;
    uint32_t pku                                                     : 1;
    uint32_t ospke                                                   : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t avx512_vbmi2                                            : 1;
    uint32_t cet_ss                                                  : 1;
    uint32_t gfni                                                    : 1;
    uint32_t vaes                                                    : 1;
    uint32_t vpcmulqdq                                               : 1;
    uint32_t avx512_vnni                                             : 1;
    uint32_t avx512_bitalg                                           : 1;
    uint32_t reserved_3                                              : 1;
    uint32_t avx512_vpopc_ntdq                                       : 1;
    uint32_t reserved_4                                              : 1;
    uint32_t la57                                                    : 1;
    uint32_t reserved_5                                              : 5;
    uint32_t rdpid                                                   : 1;
    uint32_t reserved_6                                              : 1;
    uint32_t buslocktrap                                             : 1;
    uint32_t reserved_7                                              : 2;
    uint32_t movdiri                                                 : 1;
    uint32_t movdir64b                                               : 1;
  };

  uint32_t flags;
} cpuid_fn00000007_x0_ecx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 23;
    uint32_t avx512_fp16                                             : 1;
    uint32_t reserved_2                                              : 4;
    uint32_t l1d_flush                                               : 1;
  };

  uint32_t flags;
} cpuid_fn00000007_x0_edx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 4;
    uint32_t avx_vnni                                                : 1;
    uint32_t avx512_bf16                                             : 1;
    uint32_t reserved_2                                              : 11;
    uint32_t fred                                                    : 1;
    uint32_t lkgs                                                    : 1;
    uint32_t reserved_3                                              : 4;
    uint32_t avx_ifma                                                : 1;
  };

  uint32_t flags;
} cpuid_fn00000007_x1_eax;

typedef union {
  struct {
    uint32_t reserved_1                                              : 4;
    uint32_t avx_vnni_int8                                           : 1;
    uint32_t avx_ne_convert                                          : 1;
  };

  uint32_t flags;
} cpuid_fn00000007_x1_edx;

#define CPUID_FN00000007_SUBLEAF_X0                                  0x00000000
#define CPUID_FN00000007_SUBLEAF_X1                                  0x00000001
#define CPUID_FN00000008_0000000A                                    0x00000008
#define CPUID_FN0000000B                                             0x0000000B
typedef union {
  struct {
    uint32_t thread_mask_width                                       : 5;
  };

  uint32_t flags;
} cpuid_fn0000000b_x0_eax;

typedef union {
  struct {
    uint32_t num_log_proc                                            : 16;
  };

  uint32_t flags;
} cpuid_fn0000000b_x0_ebx;

typedef union {
  struct {
    uint32_t input_ecx                                               : 8;
    uint32_t hierarchy_level                                         : 8;
  };

  uint32_t flags;
} cpuid_fn0000000b_x0_ecx;

typedef union {
  struct {
    uint32_t x2apic_id                                               : 32;
  };

  uint32_t flags;
} cpuid_fn0000000b_x0_edx;

typedef union {
  struct {
    uint32_t core_mask_width                                         : 5;
  };

  uint32_t flags;
} cpuid_fn0000000b_x1_eax;

typedef union {
  struct {
    uint32_t num_log_cores                                           : 16;
  };

  uint32_t flags;
} cpuid_fn0000000b_x1_ebx;

typedef union {
  struct {
    uint32_t input_ecx                                               : 8;
    uint32_t hierarchy_level                                         : 8;
  };

  uint32_t flags;
} cpuid_fn0000000b_x1_ecx;

typedef union {
  struct {
    uint32_t x2apic_id                                               : 32;
  };

  uint32_t flags;
} cpuid_fn0000000b_x1_edx;

#define CPUID_FN0000000B_SUBLEAF_X0                                  0x00000000
#define CPUID_FN0000000B_SUBLEAF_X1                                  0x00000001
#define CPUID_FN0000000C                                             0x0000000C
#define CPUID_FN0000000D                                             0x0000000D
typedef union {
  struct {
    uint32_t x_feature_supported_mask_31_0                           : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0_eax;

typedef union {
  struct {
    uint32_t x_feature_enabled_size_max                              : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0_ebx;

typedef union {
  struct {
    uint32_t x_feature_supported_size_max                            : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0_ecx;

typedef union {
  struct {
    uint32_t x_feature_supported_mask_63_32                          : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0_edx;

typedef union {
  struct {
    uint32_t xsaveopt                                                : 1;
    uint32_t xsavec                                                  : 1;
    uint32_t xgetbv                                                  : 1;
    uint32_t xsaves                                                  : 1;
  };

  uint32_t flags;
} cpuid_fn0000000d_x1_eax;

typedef union {
  struct {
    uint32_t reserved_1                                              : 11;
    uint32_t cet_u                                                   : 1;
    uint32_t cet_s                                                   : 1;
  };

  uint32_t flags;
} cpuid_fn0000000d_x1_ecx;

typedef union {
  struct {
    uint32_t ymm_save_state_size                                     : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x2_eax;

typedef union {
  struct {
    uint32_t ymm_save_state_offset                                   : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x2_ebx;

typedef union {
  struct {
    uint32_t cet_user_size                                           : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0b_eax;

typedef union {
  struct {
    uint32_t cet_user_offset                                         : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0b_ebx;

typedef union {
  struct {
    uint32_t u_s                                                     : 1;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0b_ecx;

typedef union {
  struct {
    uint32_t cet_supervisor_size                                     : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0c_eax;

typedef union {
  struct {
    uint32_t cet_supervisor_offset                                   : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0c_ebx;

typedef union {
  struct {
    uint32_t u_s                                                     : 1;
  };

  uint32_t flags;
} cpuid_fn0000000d_x0c_ecx;

typedef union {
  struct {
    uint32_t lwp_save_state_size                                     : 32;
  };

  uint32_t flags;
} cpuid_fn0000000d_x3e_eax;

typedef union {
  struct {
    uint32_t lwp_save_state_offset                                   : 32;
  };

  uint32_t flags;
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
  };

  uint32_t flags;
} cpuid_fn0000000f_x0_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t l3cache_mon                                             : 1;
  };

  uint32_t flags;
} cpuid_fn0000000f_x0_edx;

typedef union {
  struct {
    uint32_t counter_size                                            : 8;
    uint32_t overflow_bit                                            : 1;
  };

  uint32_t flags;
} cpuid_fn0000000f_x1_eax;

typedef union {
  struct {
    uint32_t scale_factor                                            : 32;
  };

  uint32_t flags;
} cpuid_fn0000000f_x1_ebx;

typedef union {
  struct {
    uint32_t max_rmid                                                : 32;
  };

  uint32_t flags;
} cpuid_fn0000000f_x1_ecx;

typedef union {
  struct {
    uint32_t l3cache_occ_mon                                         : 1;
    uint32_t l3cache_bw_mon_evt0                                     : 1;
    uint32_t l3cache_bw_mon_evt1                                     : 1;
  };

  uint32_t flags;
} cpuid_fn0000000f_x1_edx;

#define CPUID_FN0000000F_SUBLEAF_X0                                  0x00000000
#define CPUID_FN0000000F_SUBLEAF_X1                                  0x00000001
#define CPUID_FN00000010                                             0x00000010
typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t l3alloc                                                 : 1;
  };

  uint32_t flags;
} cpuid_fn00000010_x0_edx;

typedef union {
  struct {
    uint32_t cbm_len                                                 : 5;
  };

  uint32_t flags;
} cpuid_fn00000010_x1_eax;

typedef union {
  struct {
    uint32_t l3share_alloc_mask                                      : 32;
  };

  uint32_t flags;
} cpuid_fn00000010_x1_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 2;
    uint32_t cdp                                                     : 1;
  };

  uint32_t flags;
} cpuid_fn00000010_x1_ecx;

typedef union {
  struct {
    uint32_t cos_max                                                 : 16;
  };

  uint32_t flags;
} cpuid_fn00000010_x1_edx;

#define CPUID_FN00000010_SUBLEAF_X0                                  0x00000000
#define CPUID_FN00000010_SUBLEAF_X1                                  0x00000001
#define CPUID_FN40000000_400000FF                                    0x40000000
#define CPUID_FN80000000                                             0x80000000
typedef union {
  struct {
    uint32_t l_func_ext                                              : 32;
  };

  uint32_t flags;
} cpuid_fn80000000_eax;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000000_ebx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000000_ecx;

typedef union {
  struct {
    uint32_t vendor                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000000_edx;

#define CPUID_FN80000001                                             0x80000001
typedef union {
  struct {
    uint32_t family_model_stepping                                   : 32;
  };

  uint32_t flags;
} cpuid_fn80000001_eax;

typedef union {
  struct {
    uint32_t brand_id                                                : 16;
    uint32_t reserved_1                                              : 12;
    uint32_t pkg_type                                                : 4;
  };

  uint32_t flags;
} cpuid_fn80000001_ebx;

typedef union {
  struct {
    uint32_t lahf_sahf                                               : 1;
    uint32_t cmp_legacy                                              : 1;
    uint32_t svm                                                     : 1;
    uint32_t ext_apic_space                                          : 1;
    uint32_t alt_mov_cr8                                             : 1;
    uint32_t abm                                                     : 1;
    uint32_t sse4a                                                   : 1;
    uint32_t mis_align_sse                                           : 1;
    uint32_t field_3d_now_prefetch                                   : 1;
    uint32_t osvw                                                    : 1;
    uint32_t ibs                                                     : 1;
    uint32_t xop                                                     : 1;
    uint32_t skinit                                                  : 1;
    uint32_t wdt                                                     : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t lwp                                                     : 1;
    uint32_t fma4                                                    : 1;
    uint32_t tce                                                     : 1;
    uint32_t reserved_2                                              : 3;
    uint32_t tbm                                                     : 1;
    uint32_t topology_extensions                                     : 1;
    uint32_t perf_ctr_ext_core                                       : 1;
    uint32_t perf_ctr_ext_nb                                         : 1;
    uint32_t reserved_3                                              : 1;
    uint32_t data_bkpt_ext                                           : 1;
    uint32_t perf_tsc                                                : 1;
    uint32_t perf_ctr_ext_llc                                        : 1;
    uint32_t monitorx                                                : 1;
    uint32_t addr_mask_ext                                           : 1;
  };

  uint32_t flags;
} cpuid_fn80000001_ecx;

typedef union {
  struct {
    uint32_t fpu                                                     : 1;
    uint32_t vme                                                     : 1;
    uint32_t de                                                      : 1;
    uint32_t pse                                                     : 1;
    uint32_t tsc                                                     : 1;
    uint32_t msr                                                     : 1;
    uint32_t pae                                                     : 1;
    uint32_t mce                                                     : 1;
    uint32_t cmpxchg8b                                               : 1;
    uint32_t apic                                                    : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t sys_call_sys_ret                                        : 1;
    uint32_t mtrr                                                    : 1;
    uint32_t pge                                                     : 1;
    uint32_t mca                                                     : 1;
    uint32_t cmov                                                    : 1;
    uint32_t pat                                                     : 1;
    uint32_t pse36                                                   : 1;
    uint32_t reserved_2                                              : 2;
    uint32_t nx                                                      : 1;
    uint32_t reserved_3                                              : 1;
    uint32_t mmx_ext                                                 : 1;
    uint32_t mmx                                                     : 1;
    uint32_t fxsr                                                    : 1;
    uint32_t ffxsr                                                   : 1;
    uint32_t page1gb                                                 : 1;
    uint32_t rdtscp                                                  : 1;
    uint32_t reserved_4                                              : 1;
    uint32_t lm                                                      : 1;
    uint32_t field_3d_now_ext                                        : 1;
    uint32_t field_3d_now                                            : 1;
  };

  uint32_t flags;
} cpuid_fn80000001_edx;

#define CPUID_FN80000002_80000004                                    0x80000002
typedef union {
  struct {
    uint32_t proc_name                                               : 32;
  };

  uint32_t flags;
} cpuid_fn80000002_80000004_eax;

typedef union {
  struct {
    uint32_t proc_name                                               : 32;
  };

  uint32_t flags;
} cpuid_fn80000002_80000004_ebx;

typedef union {
  struct {
    uint32_t proc_name                                               : 32;
  };

  uint32_t flags;
} cpuid_fn80000002_80000004_ecx;

typedef union {
  struct {
    uint32_t proc_name                                               : 32;
  };

  uint32_t flags;
} cpuid_fn80000002_80000004_edx;

#define CPUID_FN80000005                                             0x80000005
typedef union {
  struct {
    uint32_t l1i_tlb2and4m_size                                      : 8;
    uint32_t l1i_tlb2and4m_assoc                                     : 8;
    uint32_t l1d_tlb2and4m_size                                      : 8;
    uint32_t l1d_tlb2and4m_assoc                                     : 8;
  };

  uint32_t flags;
} cpuid_fn80000005_eax;

typedef union {
  struct {
    uint32_t l1i_tlb4k_size                                          : 8;
    uint32_t l1i_tlb4k_assoc                                         : 8;
    uint32_t l1d_tlb4k_size                                          : 8;
    uint32_t l1d_tlb4k_assoc                                         : 8;
  };

  uint32_t flags;
} cpuid_fn80000005_ebx;

typedef union {
  struct {
    uint32_t l1dc_line_size                                          : 8;
    uint32_t l1dc_lines_per_tag                                      : 8;
    uint32_t l1dc_assoc                                              : 8;
    uint32_t l1dc_size                                               : 8;
  };

  uint32_t flags;
} cpuid_fn80000005_ecx;

typedef union {
  struct {
    uint32_t l1ic_line_size                                          : 8;
    uint32_t l1ic_lines_per_tag                                      : 8;
    uint32_t l1ic_assoc                                              : 8;
    uint32_t l1ic_size                                               : 8;
  };

  uint32_t flags;
} cpuid_fn80000005_edx;

#define CPUID_FN80000006                                             0x80000006
typedef union {
  struct {
    uint32_t l2i_tlb2and4m_size                                      : 12;
    uint32_t l2i_tlb2and4m_assoc                                     : 4;
    uint32_t l2d_tlb2and4m_size                                      : 12;
    uint32_t l2d_tlb2and4m_assoc                                     : 4;
  };

  uint32_t flags;
} cpuid_fn80000006_eax;

typedef union {
  struct {
    uint32_t l2i_tlb4k_size                                          : 12;
    uint32_t l2i_tlb4k_assoc                                         : 4;
    uint32_t l2d_tlb4k_size                                          : 12;
    uint32_t l2d_tlb4k_assoc                                         : 4;
  };

  uint32_t flags;
} cpuid_fn80000006_ebx;

typedef union {
  struct {
    uint32_t l2line_size                                             : 8;
    uint32_t l2lines_per_tag                                         : 4;
    uint32_t l2assoc                                                 : 4;
    uint32_t l2size                                                  : 16;
  };

  uint32_t flags;
} cpuid_fn80000006_ecx;

typedef union {
  struct {
    uint32_t l3line_size                                             : 8;
    uint32_t l3lines_per_tag                                         : 4;
    uint32_t l3assoc                                                 : 4;
    uint32_t reserved_1                                              : 2;
    uint32_t l3size                                                  : 14;
  };

  uint32_t flags;
} cpuid_fn80000006_edx;

#define CPUID_FN80000007                                             0x80000007
typedef union {
  struct {
    uint32_t mca_overflow_recov                                      : 1;
    uint32_t succor                                                  : 1;
    uint32_t hwa                                                     : 1;
    uint32_t scalable_mca                                            : 1;
    uint32_t reserved_1                                              : 11;
    uint32_t mca_query_msr                                           : 1;
  };

  uint32_t flags;
} cpuid_fn80000007_ebx;

typedef union {
  struct {
    uint32_t cpu_pwr_sample_time_ratio                               : 32;
  };

  uint32_t flags;
} cpuid_fn80000007_ecx;

typedef union {
  struct {
    uint32_t ts                                                      : 1;
    uint32_t fid                                                     : 1;
    uint32_t vid                                                     : 1;
    uint32_t ttp                                                     : 1;
    uint32_t tm                                                      : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t field_100m_hz_steps                                     : 1;
    uint32_t hw_pstate                                               : 1;
    uint32_t tsc_invariant                                           : 1;
    uint32_t cpb                                                     : 1;
    uint32_t eff_freq_ro                                             : 1;
    uint32_t proc_feedback_interface                                 : 1;
    uint32_t proc_power_reporting                                    : 1;
    uint32_t reserved_2                                              : 3;
    uint32_t cppc_perf_priority                                      : 1;
  };

  uint32_t flags;
} cpuid_fn80000007_edx;

#define CPUID_FN80000008                                             0x80000008
typedef union {
  struct {
    uint32_t phys_addr_size                                          : 8;
    uint32_t lin_addr_size                                           : 8;
    uint32_t guest_phys_addr_size                                    : 8;
  };

  uint32_t flags;
} cpuid_fn80000008_eax;

typedef union {
  struct {
    uint32_t clzero                                                  : 1;
    uint32_t inst_ret_cnt_msr                                        : 1;
    uint32_t rstr_fp_err_ptrs                                        : 1;
    uint32_t invlpgb                                                 : 1;
    uint32_t rdpru                                                   : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t be                                                      : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t mcommit                                                 : 1;
    uint32_t wbnoinvd                                                : 1;
    uint32_t reserved_3                                              : 2;
    uint32_t ibpb                                                    : 1;
    uint32_t int_wbinvd                                              : 1;
    uint32_t ibrs                                                    : 1;
    uint32_t stibp                                                   : 1;
    uint32_t ibrs_always_on                                          : 1;
    uint32_t stibp_always_on                                         : 1;
    uint32_t ibrs_preferred                                          : 1;
    uint32_t ibrs_same_mode                                          : 1;
    uint32_t efer_lmsle_unsupported                                  : 1;
    uint32_t invlpg_bnested_pages                                    : 1;
    uint32_t reserved_4                                              : 2;
    uint32_t ssbd                                                    : 1;
    uint32_t ssbd_virt_spec_ctrl                                     : 1;
    uint32_t ssbd_not_required                                       : 1;
    uint32_t cppc                                                    : 1;
    uint32_t psfd                                                    : 1;
    uint32_t btc_no                                                  : 1;
    uint32_t ibpb_ret                                                : 1;
  };

  uint32_t flags;
} cpuid_fn80000008_ebx;

typedef union {
  struct {
    uint32_t nc                                                      : 8;
    uint32_t reserved_1                                              : 4;
    uint32_t apic_id_size                                            : 4;
    uint32_t perf_tsc_size                                           : 2;
  };

  uint32_t flags;
} cpuid_fn80000008_ecx;

typedef union {
  struct {
    uint32_t invlpgb_count_max                                       : 16;
    uint32_t max_rdpru_id                                            : 16;
  };

  uint32_t flags;
} cpuid_fn80000008_edx;

#define CPUID_FN80000009                                             0x80000009
#define CPUID_FN8000000A                                             0x8000000A
typedef union {
  struct {
    uint32_t svm_rev                                                 : 8;
  };

  uint32_t flags;
} cpuid_fn8000000a_eax;

typedef union {
  struct {
    uint32_t nasid                                                   : 32;
  };

  uint32_t flags;
} cpuid_fn8000000a_ebx;

typedef union {
  struct {
    uint32_t gaat                                                    : 1;
    uint32_t pw                                                      : 1;
    uint32_t vpw                                                     : 1;
    uint32_t guest_pmc_filtering                                     : 1;
    uint32_t pml                                                     : 1;
    uint32_t enhanced_tlbi                                           : 1;
    uint32_t x2avic_ext                                              : 1;
  };

  uint32_t flags;
} cpuid_fn8000000a_ecx;

typedef union {
  struct {
    uint32_t np                                                      : 1;
    uint32_t lbr_virt                                                : 1;
    uint32_t svml                                                    : 1;
    uint32_t nrips                                                   : 1;
    uint32_t tsc_rate_msr                                            : 1;
    uint32_t vmcb_clean                                              : 1;
    uint32_t flush_by_asid                                           : 1;
    uint32_t decode_assists                                          : 1;
    uint32_t pmc_virt                                                : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t pause_filter                                            : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t pause_filter_threshold                                  : 1;
    uint32_t avic                                                    : 1;
    uint32_t reserved_3                                              : 1;
    uint32_t vmsav_evirt                                             : 1;
    uint32_t vgif                                                    : 1;
    uint32_t gmet                                                    : 1;
    uint32_t x2avic                                                  : 1;
    uint32_t sss_check                                               : 1;
    uint32_t spec_ctrl                                               : 1;
    uint32_t rogpt                                                   : 1;
    uint32_t reserved_4                                              : 1;
    uint32_t host_mce_override                                       : 1;
    uint32_t tlbi_ctl                                                : 1;
    uint32_t vnmi                                                    : 1;
    uint32_t ibs_virt                                                : 1;
    uint32_t ext_lvt_avic_access_chg                                 : 1;
    uint32_t nested_virt_vmcb_addr_chk                               : 1;
    uint32_t bus_lock_threshold                                      : 1;
    uint32_t idle_hlt_intercept                                      : 1;
  };

  uint32_t flags;
} cpuid_fn8000000a_edx;

#define CPUID_FN8000000B_80000018                                    0x8000000B
#define CPUID_FN80000019                                             0x80000019
typedef union {
  struct {
    uint32_t l1i_tlb1g_size                                          : 12;
    uint32_t l1i_tlb1g_assoc                                         : 4;
    uint32_t l1d_tlb1g_size                                          : 12;
    uint32_t l1d_tlb1g_assoc                                         : 4;
  };

  uint32_t flags;
} cpuid_fn80000019_eax;

typedef union {
  struct {
    uint32_t l2i_tlb1g_size                                          : 12;
    uint32_t l2i_tlb1g_assoc                                         : 4;
    uint32_t l2d_tlb1g_size                                          : 12;
    uint32_t l2d_tlb1g_assoc                                         : 4;
  };

  uint32_t flags;
} cpuid_fn80000019_ebx;

#define CPUID_FN8000001A                                             0x8000001A
typedef union {
  struct {
    uint32_t fp128                                                   : 1;
    uint32_t movu                                                    : 1;
    uint32_t fp256                                                   : 1;
    uint32_t fp512                                                   : 1;
  };

  uint32_t flags;
} cpuid_fn8000001a_eax;

#define CPUID_FN8000001B                                             0x8000001B
typedef union {
  struct {
    uint32_t ibsffv                                                  : 1;
    uint32_t fetch_sam                                               : 1;
    uint32_t op_sam                                                  : 1;
    uint32_t rd_wr_op_cnt                                            : 1;
    uint32_t op_cnt                                                  : 1;
    uint32_t brn_trgt                                                : 1;
    uint32_t op_cnt_ext                                              : 1;
    uint32_t rip_invalid_chk                                         : 1;
    uint32_t op_brn_fuse                                             : 1;
    uint32_t ibs_fetch_ctl_extd                                      : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t ibs_l3miss_filtering                                    : 1;
    uint32_t ibs_load_latency_filtering                              : 1;
    uint32_t ibs_dis                                                 : 1;
    uint32_t ibs_fetch_latency_filtering                             : 1;
    uint32_t ibs_addr_bit63filtering                                 : 1;
    uint32_t ibs_strm_st_and_rmt_socket                              : 1;
    uint32_t ibs_buffer_v1                                           : 1;
    uint32_t ibs_mem_profiler_v1                                     : 1;
    uint32_t ibs_updtd_dtlb_stats                                    : 1;
  };

  uint32_t flags;
} cpuid_fn8000001b_eax;

#define CPUID_FN8000001C                                             0x8000001C
typedef union {
  struct {
    uint32_t lwp_avail                                               : 1;
    uint32_t lwp_val                                                 : 1;
    uint32_t lwp_ire                                                 : 1;
    uint32_t lwp_bre                                                 : 1;
    uint32_t lwp_dme                                                 : 1;
    uint32_t lwp_cnh                                                 : 1;
    uint32_t lwp_rnh                                                 : 1;
    uint32_t reserved_1                                              : 22;
    uint32_t lwp_cont                                                : 1;
    uint32_t lwp_ptsc                                                : 1;
    uint32_t lwp_int                                                 : 1;
  };

  uint32_t flags;
} cpuid_fn8000001c_eax;

typedef union {
  struct {
    uint32_t lwp_cb_size                                             : 8;
    uint32_t lwp_event_size                                          : 8;
    uint32_t lwp_max_events                                          : 8;
    uint32_t lwp_event_offset                                        : 8;
  };

  uint32_t flags;
} cpuid_fn8000001c_ebx;

typedef union {
  struct {
    uint32_t lwp_latency_max                                         : 5;
    uint32_t lwp_data_address                                        : 1;
    uint32_t lwp_latency_rnd                                         : 3;
    uint32_t lwp_version                                             : 7;
    uint32_t lwp_min_buffer_size                                     : 8;
    uint32_t reserved_1                                              : 4;
    uint32_t lwp_branch_prediction                                   : 1;
    uint32_t lwp_ip_filtering                                        : 1;
    uint32_t lwp_cache_levels                                        : 1;
    uint32_t lwp_cache_latency                                       : 1;
  };

  uint32_t flags;
} cpuid_fn8000001c_ecx;

typedef union {
  struct {
    uint32_t lwp_avail                                               : 1;
    uint32_t lwp_val                                                 : 1;
    uint32_t lwp_ire                                                 : 1;
    uint32_t lwp_bre                                                 : 1;
    uint32_t lwp_dme                                                 : 1;
    uint32_t lwp_cnh                                                 : 1;
    uint32_t lwp_rnh                                                 : 1;
    uint32_t reserved_1                                              : 22;
    uint32_t lwp_cont                                                : 1;
    uint32_t lwp_ptsc                                                : 1;
    uint32_t lwp_int                                                 : 1;
  };

  uint32_t flags;
} cpuid_fn8000001c_edx;

#define CPUID_FN8000001D                                             0x8000001D
typedef union {
  struct {
    uint32_t cache_type                                              : 5;
    uint32_t cache_level                                             : 3;
    uint32_t self_initialization                                     : 1;
    uint32_t fully_associative                                       : 1;
    uint32_t reserved_1                                              : 4;
    uint32_t num_sharing_cache                                       : 12;
  };

  uint32_t flags;
} cpuid_fn8000001d_xn_eax;

typedef union {
  struct {
    uint32_t cache_line_size                                         : 12;
    uint32_t cache_phys_partitions                                   : 10;
    uint32_t cache_num_ways                                          : 10;
  };

  uint32_t flags;
} cpuid_fn8000001d_xn_ebx;

typedef union {
  struct {
    uint32_t cache_num_sets                                          : 32;
  };

  uint32_t flags;
} cpuid_fn8000001d_xn_ecx;

typedef union {
  struct {
    uint32_t wbinvd                                                  : 1;
    uint32_t cache_inclusive                                         : 1;
  };

  uint32_t flags;
} cpuid_fn8000001d_xn_edx;

#define CPUID_FN8000001E                                             0x8000001E
typedef union {
  struct {
    uint32_t extended_apic_id                                        : 32;
  };

  uint32_t flags;
} cpuid_fn8000001e_eax;

typedef union {
  struct {
    uint32_t compute_unit_id                                         : 8;
    uint32_t threads_per_compute_unit                                : 8;
  };

  uint32_t flags;
} cpuid_fn8000001e_ebx;

typedef union {
  struct {
    uint32_t node_id                                                 : 8;
    uint32_t nodes_per_processor                                     : 3;
  };

  uint32_t flags;
} cpuid_fn8000001e_ecx;

#define CPUID_FN8000001F                                             0x8000001F
typedef union {
  struct {
    uint32_t sme                                                     : 1;
    uint32_t sev                                                     : 1;
    uint32_t page_flush_msr                                          : 1;
    uint32_t sev_es                                                  : 1;
    uint32_t sev_snp                                                 : 1;
    uint32_t vmpl                                                    : 1;
    uint32_t rmpquery                                                : 1;
    uint32_t vmpl_sss                                                : 1;
    uint32_t secure_tsc                                              : 1;
    uint32_t tsc_aux_virtualization                                  : 1;
    uint32_t hw_enf_cache_coh                                        : 1;
    uint32_t field_64bit_host                                        : 1;
    uint32_t restricted_injection                                    : 1;
    uint32_t alternate_injection                                     : 1;
    uint32_t debug_virt                                              : 1;
    uint32_t prevent_host_ibs                                        : 1;
    uint32_t vte                                                     : 1;
    uint32_t vmgexit_parameter                                       : 1;
    uint32_t virtual_tom_msr                                         : 1;
    uint32_t ibs_virt_guest_ctl                                      : 1;
    uint32_t pmc_virt_guest_ctl                                      : 1;
    uint32_t rmpread                                                 : 1;
    uint32_t guest_intercept_ctl                                     : 1;
    uint32_t segmented_rmp                                           : 1;
    uint32_t vmsa_reg_prot                                           : 1;
    uint32_t smt_protection                                          : 1;
    uint32_t secure_avic                                             : 1;
    uint32_t allowed_sev_features                                    : 1;
    uint32_t svsm_comm_page_msr                                      : 1;
    uint32_t nested_virt_snp_msr                                     : 1;
    uint32_t hv_in_use_wr_allowed                                    : 1;
    uint32_t ibpb_on_entry                                           : 1;
  };

  uint32_t flags;
} cpuid_fn8000001f_eax;

typedef union {
  struct {
    uint32_t cbit_position                                           : 6;
    uint32_t phys_addr_reduction                                     : 6;
    uint32_t num_vmpl                                                : 4;
    uint32_t reserved_1                                              : 15;
    uint32_t coherency_sfw_no                                        : 1;
  };

  uint32_t flags;
} cpuid_fn8000001f_ebx;

typedef union {
  struct {
    uint32_t num_encrypted_guests                                    : 32;
  };

  uint32_t flags;
} cpuid_fn8000001f_ecx;

typedef union {
  struct {
    uint32_t min_sev_no_es_asid                                      : 32;
  };

  uint32_t flags;
} cpuid_fn8000001f_edx;

#define CPUID_FN80000020                                             0x80000020
typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t l3mbe                                                   : 1;
    uint32_t l3smbe                                                  : 1;
    uint32_t bmec                                                    : 1;
    uint32_t l3rr                                                    : 1;
    uint32_t abmc                                                    : 1;
    uint32_t sdciae                                                  : 1;
    uint32_t glbe                                                    : 1;
    uint32_t glsbe                                                   : 1;
    uint32_t plza                                                    : 1;
  };

  uint32_t flags;
} cpuid_fn80000020_x0_ebx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x1_eax;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x1_edx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x2_eax;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x2_edx;

typedef union {
  struct {
    uint32_t evt_num                                                 : 8;
  };

  uint32_t flags;
} cpuid_fn80000020_x3_ebx;

typedef union {
  struct {
    uint32_t l3cache_lcl_bw_fill_mon                                 : 1;
    uint32_t l3cache_rmt_bw_fill_mon                                 : 1;
    uint32_t l3cache_lcl_bw_nt_wr_mon                                : 1;
    uint32_t l3cache_rmt_bw_nt_wr_mon                                : 1;
    uint32_t l3cache_lcl_slow_bw_f_ill_mon                           : 1;
    uint32_t l3cache_rmt_slow_bw_f_ill_mon                           : 1;
    uint32_t l3cache_vic_mon                                         : 1;
  };

  uint32_t flags;
} cpuid_fn80000020_x3_ecx;

typedef union {
  struct {
    uint32_t counter_size                                            : 8;
    uint32_t overflow_bit                                            : 1;
  };

  uint32_t flags;
} cpuid_fn80000020_x5_eax;

typedef union {
  struct {
    uint32_t max_abmc                                                : 16;
  };

  uint32_t flags;
} cpuid_fn80000020_x5_ebx;

typedef union {
  struct {
    uint32_t select_cos                                              : 1;
  };

  uint32_t flags;
} cpuid_fn80000020_x5_ecx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x7_eax;

typedef union {
  struct {
    uint32_t bw_mult                                                 : 16;
  };

  uint32_t flags;
} cpuid_fn80000020_x7_ebx;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x7_edx;

typedef union {
  struct {
    uint32_t bw_len                                                  : 32;
  };

  uint32_t flags;
} cpuid_fn80000020_x8_eax;

typedef union {
  struct {
    uint32_t bw_mult                                                 : 16;
  };

  uint32_t flags;
} cpuid_fn80000020_x8_ebx;

typedef union {
  struct {
    uint32_t cos_max                                                 : 32;
  };

  uint32_t flags;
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
    uint32_t fs_gs_base_write_not_serializing                        : 1;
    uint32_t l_fence_always_serializing                              : 1;
    uint32_t smm_pg_cfg_lock                                         : 1;
    uint32_t reserved_1                                              : 1;
    uint32_t verw_clear                                              : 1;
    uint32_t null_select_clears_base                                 : 1;
    uint32_t upper_address_ignore                                    : 1;
    uint32_t automatic_ibrs                                          : 1;
    uint32_t no_smm_ctl_msr                                          : 1;
    uint32_t fast_short_rep_stosb                                    : 1;
    uint32_t fast_short_repe_cmpsb                                   : 1;
    uint32_t precise_retire_pmc2manual                               : 1;
    uint32_t prefetch_ctl_msr                                        : 1;
    uint32_t l2tlb_size_x32                                          : 1;
    uint32_t amd_ermsb                                               : 1;
    uint32_t opcode0f017reclaim                                      : 1;
    uint32_t cpuid_user_dis                                          : 1;
    uint32_t epsf                                                    : 1;
    uint32_t fast_rep_scasb                                          : 1;
    uint32_t prefetchi                                               : 1;
    uint32_t fp512_downgrade                                         : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t avx512_bmm                                              : 1;
    uint32_t eraps                                                   : 1;
    uint32_t reserved_3                                              : 2;
    uint32_t sbpb                                                    : 1;
    uint32_t ibpb_brtype                                             : 1;
    uint32_t srso_no                                                 : 1;
    uint32_t srso_user_kernel_no                                     : 1;
    uint32_t srso_msr_fix                                            : 1;
  };

  uint32_t flags;
} cpuid_fn80000021_eax;

typedef union {
  struct {
    uint32_t microcode_patch_size                                    : 16;
    uint32_t rap_size                                                : 8;
  };

  uint32_t flags;
} cpuid_fn80000021_ebx;

typedef union {
  struct {
    uint32_t reserved_1                                              : 1;
    uint32_t tsa_sq_no                                               : 1;
    uint32_t tsa_l1_no                                               : 1;
    uint32_t reserved_2                                              : 1;
    uint32_t asp_patch_auth                                          : 1;
    uint32_t sfs_patch_load                                          : 1;
    uint32_t reserved_3                                              : 2;
    uint32_t btb_ctx_isolation                                       : 1;
    uint32_t reserved_4                                              : 1;
    uint32_t same_fp_width_reporting                                 : 1;
  };

  uint32_t flags;
} cpuid_fn80000021_ecx;

#define CPUID_FN80000022                                             0x80000022
typedef union {
  struct {
    uint32_t perf_mon_v2                                             : 1;
    uint32_t lbr_stack                                               : 1;
    uint32_t lbr_and_pmc_freeze                                      : 1;
  };

  uint32_t flags;
} cpuid_fn80000022_eax;

typedef union {
  struct {
    uint32_t num_perf_ctr_core                                       : 4;
    uint32_t lbr_stack_size                                          : 6;
    uint32_t num_perf_ctr_nb                                         : 6;
  };

  uint32_t flags;
} cpuid_fn80000022_ebx;

#define CPUID_FN80000023                                             0x80000023
typedef union {
  struct {
    uint32_t mem_hmk                                                 : 1;
  };

  uint32_t flags;
} cpuid_fn80000023_eax;

typedef union {
  struct {
    uint32_t max_mem_hmk_encr_key_id                                 : 16;
  };

  uint32_t flags;
} cpuid_fn80000023_ebx;

#define CPUID_FN80000024                                             0x80000024
#define CPUID_FN80000025                                             0x80000025
typedef union {
  struct {
    uint32_t min_rmp_seg_size                                        : 6;
    uint32_t max_rmp_seg_size                                        : 6;
  };

  uint32_t flags;
} cpuid_fn80000025_eax;

typedef union {
  struct {
    uint32_t num_cached_segments                                     : 10;
    uint32_t num_seg_reduction                                       : 1;
  };

  uint32_t flags;
} cpuid_fn80000025_ebx;

typedef union {
  struct {
    uint32_t rmp_opt                                                 : 1;
    uint32_t enh_smt_protection                                      : 1;
    uint32_t rmp_dirty                                               : 1;
  };

  uint32_t flags;
} cpuid_fn80000025_edx;

#define CPUID_FN80000026                                             0x80000026
typedef union {
  struct {
    uint32_t mask_width                                              : 5;
    uint32_t reserved_1                                              : 24;
    uint32_t efficiency_ranking_available                            : 1;
    uint32_t heterogeneous_cores                                     : 1;
    uint32_t asymmetric_topology                                     : 1;
  };

  uint32_t flags;
} cpuid_fn80000026_xn_eax;

typedef union {
  struct {
    uint32_t num_log_proc                                            : 16;
    uint32_t pwr_efficiency_ranking                                  : 8;
    uint32_t native_model_id                                         : 4;
    uint32_t core_type                                               : 4;
  };

  uint32_t flags;
} cpuid_fn80000026_xn_ebx;

typedef union {
  struct {
    uint32_t input_ecx                                               : 8;
    uint32_t level_type                                              : 8;
  };

  uint32_t flags;
} cpuid_fn80000026_xn_ecx;

typedef union {
  struct {
    uint32_t extended_apic_id                                        : 32;
  };

  uint32_t flags;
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
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_tsc_register;

#define MSR_APIC_BASE                                                0x0000001B
typedef union {
  struct {
    uint64_t reserved_1                                              : 8;
    uint64_t bsc                                                     : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t extd                                                    : 1;
    uint64_t ae                                                      : 1;
    uint64_t aba                                                     : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 8;
        uint32_t bsc                                                 : 1;
        uint32_t reserved_2                                          : 1;
        uint32_t extd                                                : 1;
        uint32_t ae                                                  : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_apic_base_register;

#define MSR_SPEC_CTRL                                                0x00000048
typedef union {
  struct {
    uint64_t ibrs                                                    : 1;
    uint64_t stibp                                                   : 1;
    uint64_t ssbd                                                    : 1;
    uint64_t reserved_1                                              : 4;
    uint64_t psfd                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t ibrs                                                : 1;
        uint32_t stibp                                               : 1;
        uint32_t ssbd                                                : 1;
        uint32_t reserved_1                                          : 4;
        uint32_t psfd                                                : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_spec_ctrl_register;

#define MSR_PRED_CMD                                                 0x00000049
typedef union {
  struct {
    uint64_t ibpb                                                    : 1;
    uint64_t reserved_1                                              : 6;
    uint64_t sbpb                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t ibpb                                                : 1;
        uint32_t reserved_1                                          : 6;
        uint32_t sbpb                                                : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pred_cmd_register;

#define MSR_MPERF                                                    0x000000E7
typedef union {
  struct {
    uint64_t mperf                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mperf_register;

#define MSR_APERF                                                    0x000000E8
typedef union {
  struct {
    uint64_t aperf                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_aperf_register;

#define MSR_MTRRCAP                                                  0x000000FE
typedef union {
  struct {
    uint64_t vcnt                                                    : 8;
    uint64_t fix                                                     : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t wc                                                      : 1;
  };

  struct {
    union {
      struct {
        uint32_t vcnt                                                : 8;
        uint32_t fix                                                 : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t wc                                                  : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrcap_register;

#define MSR_FLUSH_CMD                                                0x0000010B
typedef union {
  struct {
    uint64_t l1d_flush                                               : 1;
  };

  struct {
    union {
      struct {
        uint32_t l1d_flush                                           : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_flush_cmd_register;

#define MSR_SYSENTER_CS                                              0x00000174
typedef union {
  struct {
    uint64_t cs                                                      : 16;
  };

  struct {
    union {
      struct {
        uint32_t cs                                                  : 16;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_sysenter_cs_register;

#define MSR_SYSENTER_ESP                                             0x00000175
typedef union {
  struct {
    uint64_t esp                                                     : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_sysenter_esp_register;

#define MSR_SYSENTER_EIP                                             0x00000176
typedef union {
  struct {
    uint64_t eip                                                     : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_sysenter_eip_register;

#define MSR_MCG_CAP                                                  0x00000179
typedef union {
  struct {
    uint64_t bank_cnt                                                : 8;
    uint64_t ctlp                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t bank_cnt                                            : 8;
        uint32_t ctlp                                                : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mcg_cap_register;

#define MSR_MCG_STATUS                                               0x0000017A
typedef union {
  struct {
    uint64_t ripv                                                    : 1;
    uint64_t eipv                                                    : 1;
    uint64_t mcip                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t ripv                                                : 1;
        uint32_t eipv                                                : 1;
        uint32_t mcip                                                : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mcg_status_register;

#define MSR_MCG_CTL                                                  0x0000017B
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mcg_ctl_register;

#define MSR_FRED_RSP0                                                0x000001CC
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_rsp0_register;

#define MSR_FRED_RSP1                                                0x000001CD
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_rsp1_register;

#define MSR_FRED_RSP2                                                0x000001CE
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_rsp2_register;

#define MSR_FRED_RSP3                                                0x000001CF
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_rsp3_register;

#define MSR_FRED_STKLVLS                                             0x000001D0
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_stklvls_register;

#define MSR_FRED_SSP1                                                0x000001D1
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_ssp1_register;

#define MSR_FRED_SSP2                                                0x000001D2
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_ssp2_register;

#define MSR_FRED_SSP3                                                0x000001D3
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_ssp3_register;

#define MSR_FRED_CONFIG                                              0x000001D4
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fred_config_register;

#define MSR_DEBUGCTL                                                 0x000001D9
typedef union {
  struct {
    uint64_t lbr                                                     : 1;
    uint64_t btf                                                     : 1;
    uint64_t blckdb                                                  : 1;
    uint64_t reserved_1                                              : 8;
    uint64_t flbri                                                   : 1;
    uint64_t fpmci                                                   : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_debugctl_register;

#define MSR_LASTBRANCHFROMIP                                         0x000001DB
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastbranchfromip_register;

#define MSR_LASTBRANCHTOIP                                           0x000001DC
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastbranchtoip_register;

#define MSR_LASTINTFROMIP                                            0x000001DD
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastintfromip_register;

#define MSR_LASTINTTOIP                                              0x000001DE
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastinttoip_register;

#define MSR_MTRRPHYSBASE0                                            0x00000200
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase0_register;

#define MSR_MTRRPHYSMASK0                                            0x00000201
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask0_register;

#define MSR_MTRRPHYSBASE1                                            0x00000202
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase1_register;

#define MSR_MTRRPHYSMASK1                                            0x00000203
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask1_register;

#define MSR_MTRRPHYSBASE2                                            0x00000204
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase2_register;

#define MSR_MTRRPHYSMASK2                                            0x00000205
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask2_register;

#define MSR_MTRRPHYSBASE3                                            0x00000206
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase3_register;

#define MSR_MTRRPHYSMASK3                                            0x00000207
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask3_register;

#define MSR_MTRRPHYSBASE4                                            0x00000208
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase4_register;

#define MSR_MTRRPHYSMASK4                                            0x00000209
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask4_register;

#define MSR_MTRRPHYSBASE5                                            0x0000020A
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase5_register;

#define MSR_MTRRPHYSMASK5                                            0x0000020B
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask5_register;

#define MSR_MTRRPHYSBASE6                                            0x0000020C
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase6_register;

#define MSR_MTRRPHYSMASK6                                            0x0000020D
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask6_register;

#define MSR_MTRRPHYSBASE7                                            0x0000020E
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysbase7_register;

#define MSR_MTRRPHYSMASK7                                            0x0000020F
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrphysmask7_register;

#define MSR_MTRRFIX64K_00000                                         0x00000250
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix64k_00000_register;

#define MSR_MTRRFIX16K_80000                                         0x00000258
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix16k_80000_register;

#define MSR_MTRRFIX16K_A0000                                         0x00000259
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix16k_a0000_register;

#define MSR_MTRRFIX4K_C0000                                          0x00000268
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_c0000_register;

#define MSR_MTRRFIX4K_C8000                                          0x00000269
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_c8000_register;

#define MSR_MTRRFIX4K_D0000                                          0x0000026A
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_d0000_register;

#define MSR_MTRRFIX4K_D8000                                          0x0000026B
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_d8000_register;

#define MSR_MTRRFIX4K_E0000                                          0x0000026C
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_e0000_register;

#define MSR_MTRRFIX4K_E8000                                          0x0000026D
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_e8000_register;

#define MSR_MTRRFIX4K_F0000                                          0x0000026E
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_f0000_register;

#define MSR_MTRRFIX4K_F8000                                          0x0000026F
typedef union {
  struct {
    uint64_t type0                                                   : 8;
    uint64_t type1                                                   : 8;
    uint64_t type2                                                   : 8;
    uint64_t type3                                                   : 8;
    uint64_t type4                                                   : 8;
    uint64_t type5                                                   : 8;
    uint64_t type6                                                   : 8;
    uint64_t type7                                                   : 8;
  };

  struct {
    union {
      struct {
        uint32_t type0                                               : 8;
        uint32_t type1                                               : 8;
        uint32_t type2                                               : 8;
        uint32_t type3                                               : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t type4                                               : 8;
        uint32_t type5                                               : 8;
        uint32_t type6                                               : 8;
        uint32_t type7                                               : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrfix4k_f8000_register;

#define MSR_PAT                                                      0x00000277
typedef union {
  struct {
    uint64_t pa0                                                     : 8;
    uint64_t pa1                                                     : 8;
    uint64_t pa2                                                     : 8;
    uint64_t pa3                                                     : 8;
    uint64_t pa4                                                     : 8;
    uint64_t pa5                                                     : 8;
    uint64_t pa6                                                     : 8;
    uint64_t pa7                                                     : 8;
  };

  struct {
    union {
      struct {
        uint32_t pa0                                                 : 8;
        uint32_t pa1                                                 : 8;
        uint32_t pa2                                                 : 8;
        uint32_t pa3                                                 : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t pa4                                                 : 8;
        uint32_t pa5                                                 : 8;
        uint32_t pa6                                                 : 8;
        uint32_t pa7                                                 : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pat_register;

#define MSR_MTRRDEFTYPE                                              0x000002FF
typedef union {
  struct {
    uint64_t type                                                    : 8;
    uint64_t reserved_1                                              : 2;
    uint64_t fe                                                      : 1;
    uint64_t e                                                       : 1;
  };

  struct {
    union {
      struct {
        uint32_t type                                                : 8;
        uint32_t reserved_1                                          : 2;
        uint32_t fe                                                  : 1;
        uint32_t e                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mtrrdeftype_register;

#define MSR_MC0_CTL                                                  0x00000400
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc0_ctl_register;

#define MSR_MCI_CTL                                                  0x00000400
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mci_ctl_register;

#define MSR_MC0_STATUS                                               0x00000401
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc0_status_register;

#define MSR_MCI_STATUS                                               0x00000401
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mci_status_register;

#define MSR_MC0_ADDR                                                 0x00000402
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc0_addr_register;

#define MSR_MCI_ADDR                                                 0x00000402
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mci_addr_register;

#define MSR_MC0_MISC                                                 0x00000403
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc0_misc_register;

#define MSR_MCI_MISC                                                 0x00000403
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mci_misc_register;

#define MSR_MC1_CTL                                                  0x00000404
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc1_ctl_register;

#define MSR_MC1_STATUS                                               0x00000405
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc1_status_register;

#define MSR_MC1_ADDR                                                 0x00000406
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc1_addr_register;

#define MSR_MC1_MISC                                                 0x00000407
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc1_misc_register;

#define MSR_MC2_CTL                                                  0x00000408
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc2_ctl_register;

#define MSR_MC2_STATUS                                               0x00000409
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc2_status_register;

#define MSR_MC2_ADDR                                                 0x0000040A
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc2_addr_register;

#define MSR_MC2_MISC                                                 0x0000040B
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc2_misc_register;

#define MSR_MC3_CTL                                                  0x0000040C
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc3_ctl_register;

#define MSR_MC3_STATUS                                               0x0000040D
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc3_status_register;

#define MSR_MC3_ADDR                                                 0x0000040E
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc3_addr_register;

#define MSR_MC3_MISC                                                 0x0000040F
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc3_misc_register;

#define MSR_MC4_CTL                                                  0x00000410
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_ctl_register;

#define MSR_MC4_STATUS                                               0x00000411
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_status_register;

#define MSR_MC4_ADDR                                                 0x00000412
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_addr_register;

#define MSR_MC4_MISC                                                 0x00000413
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_misc_register;

#define MSR_MC5_CTL                                                  0x00000414
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc5_ctl_register;

#define MSR_MC5_STATUS                                               0x00000415
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc5_status_register;

#define MSR_MC5_ADDR                                                 0x00000416
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc5_addr_register;

#define MSR_MC5_MISC                                                 0x00000417
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc5_misc_register;

#define MSR_U_CET                                                    0x000006A0
typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
    uint64_t wr_shstk_en                                             : 1;
  };

  struct {
    union {
      struct {
        uint32_t sh_stk_en                                           : 1;
        uint32_t wr_shstk_en                                         : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_u_cet_register;

#define MSR_S_CET                                                    0x000006A2
typedef union {
  struct {
    uint64_t sh_stk_en                                               : 1;
    uint64_t wr_shstk_en                                             : 1;
  };

  struct {
    union {
      struct {
        uint32_t sh_stk_en                                           : 1;
        uint32_t wr_shstk_en                                         : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_s_cet_register;

#define MSR_PL0_SSP                                                  0x000006A4
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pl0_ssp_register;

#define MSR_PL1_SSP                                                  0x000006A5
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pl1_ssp_register;

#define MSR_PL2_SSP                                                  0x000006A6
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pl2_ssp_register;

#define MSR_PL3_SSP                                                  0x000006A7
typedef union {
  struct {
    uint64_t ssp                                                     : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pl3_ssp_register;

#define MSR_ISST_ADDR                                                0x000006A8
typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_isst_addr_register;

#define MSR_X2APIC_ID                                                0x00000802
typedef union {
  struct {
    uint64_t x2apic_id                                               : 32;
  };

  struct {
    union {
      struct {
        uint32_t x2apic_id                                           : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_id_register;

#define MSR_X2APIC_VERSION                                           0x00000803
typedef union {
  struct {
    uint64_t ver                                                     : 8;
    uint64_t reserved_1                                              : 8;
    uint64_t mle                                                     : 8;
    uint64_t reserved_2                                              : 7;
    uint64_t eas                                                     : 1;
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
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_version_register;

#define MSR_X2APIC_TPR                                               0x00000808
typedef union {
  struct {
    uint64_t tps                                                     : 4;
    uint64_t tp                                                      : 4;
  };

  struct {
    union {
      struct {
        uint32_t tps                                                 : 4;
        uint32_t tp                                                  : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_tpr_register;

#define MSR_X2APIC_APR                                               0x00000809
typedef union {
  struct {
    uint64_t aps                                                     : 4;
    uint64_t ap                                                      : 4;
  };

  struct {
    union {
      struct {
        uint32_t aps                                                 : 4;
        uint32_t ap                                                  : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_apr_register;

#define MSR_X2APIC_PPR                                               0x0000080A
typedef union {
  struct {
    uint64_t pps                                                     : 4;
    uint64_t pp                                                      : 4;
  };

  struct {
    union {
      struct {
        uint32_t pps                                                 : 4;
        uint32_t pp                                                  : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_ppr_register;

#define MSR_X2APIC_EOI                                               0x0000080B
typedef union {
  struct {
    uint64_t eoi                                                     : 32;
  };

  struct {
    union {
      struct {
        uint32_t eoi                                                 : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_eoi_register;

#define MSR_X2APIC_LDR                                               0x0000080D
typedef union {
  struct {
    uint64_t x2logical_id                                            : 32;
  };

  struct {
    union {
      struct {
        uint32_t x2logical_id                                        : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_ldr_register;

#define MSR_X2APIC_SVR                                               0x0000080F
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t ase                                                     : 1;
    uint64_t fcc                                                     : 1;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
        uint32_t ase                                                 : 1;
        uint32_t fcc                                                 : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_svr_register;

#define MSR_X2APIC_ISR                                               0x00000810
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_isr_register;

#define MSR_X2APIC_TMR                                               0x00000818
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_tmr_register;

#define MSR_X2APIC_IRR                                               0x00000820
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_irr_register;

#define MSR_X2APIC_ESR                                               0x00000828
typedef union {
  struct {
    uint64_t reserved_1                                              : 2;
    uint64_t sae                                                     : 1;
    uint64_t rae                                                     : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t siv                                                     : 1;
    uint64_t riv                                                     : 1;
    uint64_t ira                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_esr_register;

#define MSR_X2APIC_ICR                                               0x00000830
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t dm                                                      : 1;
    uint64_t reserved_1                                              : 2;
    uint64_t l                                                       : 1;
    uint64_t tmg                                                     : 1;
    uint64_t reserved_2                                              : 2;
    uint64_t dsh                                                     : 2;
    uint64_t reserved_3                                              : 12;
    uint64_t dest                                                    : 32;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t dest                                                : 32;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_icr_register;

#define MSR_X2APIC_LVT_TIMER                                         0x00000832
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
    uint64_t tgm                                                     : 1;
    uint64_t m                                                       : 1;
    uint64_t tmm                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_lvt_timer_register;

#define MSR_X2APIC_LVT_THERMAL                                       0x00000833
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
    uint64_t tgm                                                     : 1;
    uint64_t m                                                       : 1;
    uint64_t tmm                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_lvt_thermal_register;

#define MSR_X2APIC_LVT_PERF                                          0x00000834
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
    uint64_t tgm                                                     : 1;
    uint64_t m                                                       : 1;
    uint64_t tmm                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_lvt_perf_register;

#define MSR_X2APIC_LVT_LINT0                                         0x00000835
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
    uint64_t tgm                                                     : 1;
    uint64_t m                                                       : 1;
    uint64_t tmm                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_lvt_lint0_register;

#define MSR_X2APIC_LVT_LINT1                                         0x00000836
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
    uint64_t tgm                                                     : 1;
    uint64_t m                                                       : 1;
    uint64_t tmm                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_lvt_lint1_register;

#define MSR_X2APIC_LVT_ERROR                                         0x00000837
typedef union {
  struct {
    uint64_t vec                                                     : 8;
    uint64_t mt                                                      : 3;
    uint64_t reserved_1                                              : 1;
    uint64_t ds                                                      : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t rir                                                     : 1;
    uint64_t tgm                                                     : 1;
    uint64_t m                                                       : 1;
    uint64_t tmm                                                     : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_lvt_error_register;

#define MSR_X2APIC_TIMER_ICR                                         0x00000838
typedef union {
  struct {
    uint64_t apictic                                                 : 32;
  };

  struct {
    union {
      struct {
        uint32_t apictic                                             : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_timer_icr_register;

#define MSR_X2APIC_TIMER_CCR                                         0x00000839
typedef union {
  struct {
    uint64_t apictcc                                                 : 32;
  };

  struct {
    union {
      struct {
        uint32_t apictcc                                             : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_timer_ccr_register;

#define MSR_X2APIC_TIMER_DCR                                         0x0000083E
typedef union {
  struct {
    uint64_t dv_1_0                                                  : 2;
    uint64_t reserved_1                                              : 1;
    uint64_t dv_2                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t dv_1_0                                              : 2;
        uint32_t reserved_1                                          : 1;
        uint32_t dv_2                                                : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_timer_dcr_register;

#define MSR_X2APIC_SELF_IPI                                          0x0000083F
typedef union {
  struct {
    uint64_t vec                                                     : 8;
  };

  struct {
    union {
      struct {
        uint32_t vec                                                 : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_self_ipi_register;

#define MSR_X2APIC_EXT_FEAT                                          0x00000840
typedef union {
  struct {
    uint64_t inc                                                     : 1;
    uint64_t snic                                                    : 1;
    uint64_t xaidc                                                   : 1;
    uint64_t reserved_1                                              : 13;
    uint64_t xlc                                                     : 8;
  };

  struct {
    union {
      struct {
        uint32_t inc                                                 : 1;
        uint32_t snic                                                : 1;
        uint32_t xaidc                                               : 1;
        uint32_t reserved_1                                          : 13;
        uint32_t xlc                                                 : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_ext_feat_register;

#define MSR_X2APIC_EXT_CTRL                                          0x00000841
typedef union {
  struct {
    uint64_t iern                                                    : 1;
    uint64_t sn                                                      : 1;
    uint64_t xaidn                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t iern                                                : 1;
        uint32_t sn                                                  : 1;
        uint32_t xaidn                                               : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_ext_ctrl_register;

#define MSR_X2APIC_SEOI                                              0x00000842
typedef union {
  struct {
    uint64_t vector                                                  : 8;
  };

  struct {
    union {
      struct {
        uint32_t vector                                              : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_seoi_register;

#define MSR_X2APIC_IER                                               0x00000848
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_ier_register;

#define MSR_X2APIC_EILVT                                             0x00000850
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_x2apic_eilvt_register;

#define MSR_L3_QOS_CFG1                                              0x00000C81
typedef union {
  struct {
    uint64_t cdp_en                                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t cdp_en                                              : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3_qos_cfg1_register;

#define MSR_QM_EVTSEL                                                0x00000C8D
typedef union {
  struct {
    uint64_t evt_id                                                  : 8;
    uint64_t reserved_1                                              : 23;
    uint64_t ext_evt_id                                              : 1;
    uint64_t rmid                                                    : 12;
  };

  struct {
    union {
      struct {
        uint32_t evt_id                                              : 8;
        uint32_t reserved_1                                          : 23;
        uint32_t ext_evt_id                                          : 1;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t rmid                                                : 12;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_qm_evtsel_register;

#define MSR_QM_CTR                                                   0x00000C8E
typedef union {
  struct {
    uint64_t cnt                                                     : 62;
    uint64_t u                                                       : 1;
    uint64_t e                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 30;
        uint32_t u                                                   : 1;
        uint32_t e                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_qm_ctr_register;

#define MSR_PQR_ASSOC                                                0x00000C8F
typedef union {
  struct {
    uint64_t rmid                                                    : 12;
    uint64_t reserved_1                                              : 20;
    uint64_t cos                                                     : 4;
  };

  struct {
    union {
      struct {
        uint32_t rmid                                                : 12;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t cos                                                 : 4;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pqr_assoc_register;

#define MSR_L3_MASK_0                                                0x00000C90
typedef union {
  struct {
    uint64_t mask                                                    : 32;
  };

  struct {
    union {
      struct {
        uint32_t mask                                                : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3_mask_0_register;

#define MSR_L3_MASK_N                                                0x00000C90
typedef union {
  struct {
    uint64_t mask                                                    : 32;
  };

  struct {
    union {
      struct {
        uint32_t mask                                                : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3_mask_n_register;

#define MSR_XSS                                                      0x00000DA0
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t cet_u                                                   : 1;
    uint64_t cet_s                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t cet_u                                               : 1;
        uint32_t cet_s                                               : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_xss_register;

#define MSR_EFER                                                     0xC0000080
typedef union {
  struct {
    uint64_t sce                                                     : 1;
    uint64_t reserved_1                                              : 7;
    uint64_t lme                                                     : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t lma                                                     : 1;
    uint64_t nxe                                                     : 1;
    uint64_t svme                                                    : 1;
    uint64_t lmsle                                                   : 1;
    uint64_t ffxsr                                                   : 1;
    uint64_t tce                                                     : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t mcommit                                                 : 1;
    uint64_t intwb                                                   : 1;
    uint64_t reserved_4                                              : 1;
    uint64_t uaie                                                    : 1;
    uint64_t aibrse                                                  : 1;
    uint64_t reserved_5                                              : 2;
    uint64_t enhanced_tlbi                                           : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_efer_register;

#define MSR_STAR                                                     0xC0000081
typedef union {
  struct {
    uint64_t sysret_cs                                               : 32;
    uint64_t syscall_cs                                              : 16;
  };

  struct {
    union {
      struct {
        uint32_t sysret_cs                                           : 32;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t syscall_cs                                          : 16;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_star_register;

#define MSR_LSTAR                                                    0xC0000082
typedef union {
  struct {
    uint64_t target                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lstar_register;

#define MSR_CSTAR                                                    0xC0000083
typedef union {
  struct {
    uint64_t target                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cstar_register;

#define MSR_SF_MASK                                                  0xC0000084
typedef union {
  struct {
    uint64_t fmask                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_sf_mask_register;

#define MSR_MPERFREADONLY                                            0xC00000E7
typedef union {
  struct {
    uint64_t mperf_rd_only                                           : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mperfreadonly_register;

#define MSR_APERFREADONLY                                            0xC00000E8
typedef union {
  struct {
    uint64_t aperf_rd_only                                           : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_aperfreadonly_register;

#define MSR_IRPERFCOUNT                                              0xC00000E9
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_irperfcount_register;

#define MSR_FS_BASE                                                  0xC0000100
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_fs_base_register;

#define MSR_GS_BASE                                                  0xC0000101
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_gs_base_register;

#define MSR_KERNELGSBASE                                             0xC0000102
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_kernelgsbase_register;

#define MSR_TSC_AUX                                                  0xC0000103
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_tsc_aux_register;

#define MSR_TSC_RATIO                                                0xC0000104
typedef union {
  struct {
    uint64_t frac                                                    : 32;
    uint64_t int_                                                    : 8;
  };

  struct {
    union {
      struct {
        uint32_t frac                                                : 32;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t int_                                                : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_tsc_ratio_register;

#define MSR_LWP_CFG                                                  0xC0000105
typedef union {
  struct {
    uint64_t en                                                      : 1;
    uint64_t cont                                                    : 1;
    uint64_t reserved_1                                              : 6;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t coreid                                                  : 8;
    uint64_t reserved_3                                              : 16;
    uint64_t vector                                                  : 8;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 8;
        uint32_t vector                                              : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lwp_cfg_register;

#define MSR_LWP_CBADDR                                               0xC0000106
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lwp_cbaddr_register;

#define MSR_PREFETCHCONTROL                                          0xC0000108
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_prefetchcontrol_register;

#define MSR_LASTBRANCHSTACKSELECT                                    0xC000010E
typedef union {
  struct {
    uint64_t cpl_eq0                                                 : 1;
    uint64_t cpl_gt0                                                 : 1;
    uint64_t jcc                                                     : 1;
    uint64_t call_near_rel                                           : 1;
    uint64_t call_near_ind                                           : 1;
    uint64_t ret_near                                                : 1;
    uint64_t jump_near_ind                                           : 1;
    uint64_t jmp_near_rel                                            : 1;
    uint64_t far_branch                                              : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastbranchstackselect_register;

#define MSR_DEBUGEXTNCTL                                             0xC000010F
typedef union {
  struct {
    uint64_t reserved_1                                              : 6;
    uint64_t lbrse                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 6;
        uint32_t lbrse                                               : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_debugextnctl_register;

#define MSR_L3QOS_BW_CONTROL_0                                       0xC0000200
typedef union {
  struct {
    uint64_t bw                                                      : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_bw_control_0_register;

#define MSR_L3QOS_BW_CONTROL_N                                       0xC0000200
typedef union {
  struct {
    uint64_t bw                                                      : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_bw_control_n_register;

#define MSR_L3QOS_SMBW_CONTROL_0                                     0xC0000280
typedef union {
  struct {
    uint64_t smbw                                                    : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_smbw_control_0_register;

#define MSR_L3QOS_SMBW_CONTROL_N                                     0xC0000280
typedef union {
  struct {
    uint64_t smbw                                                    : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_smbw_control_n_register;

#define MSR_PERFCNTRGLOBALSTATUS                                     0xC0000300
typedef union {
  struct {
    uint64_t cnt_of                                                  : 6;
    uint64_t reserved_1                                              : 52;
    uint64_t lbrsf                                                   : 1;
    uint64_t pmcf                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t cnt_of                                              : 6;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 26;
        uint32_t lbrsf                                               : 1;
        uint32_t pmcf                                                : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfcntrglobalstatus_register;

#define MSR_PERFCNTRGLOBALCTL                                        0xC0000301
typedef union {
  struct {
    uint64_t en                                                      : 6;
  };

  struct {
    union {
      struct {
        uint32_t en                                                  : 6;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfcntrglobalctl_register;

#define MSR_PERFCNTRGLOBALSTATUSCLR                                  0xC0000302
typedef union {
  struct {
    uint64_t c_cnt_of                                                : 6;
    uint64_t reserved_1                                              : 52;
    uint64_t c_lbrsf                                                 : 1;
    uint64_t c_pmcf                                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t c_cnt_of                                            : 6;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 26;
        uint32_t c_lbrsf                                             : 1;
        uint32_t c_pmcf                                              : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfcntrglobalstatusclr_register;

#define MSR_PERFCNTRGLOBALSTATUSSET                                  0xC0000303
typedef union {
  struct {
    uint64_t s_cnt_of                                                : 6;
    uint64_t reserved_1                                              : 52;
    uint64_t s_lbrsf                                                 : 1;
    uint64_t s_pmcf                                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t s_cnt_of                                            : 6;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 26;
        uint32_t s_lbrsf                                             : 1;
        uint32_t s_pmcf                                              : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfcntrglobalstatusset_register;

#define MSR_PQR_PLZA_ASSOC                                           0xC00003FC
typedef union {
  struct {
    uint64_t rmid                                                    : 12;
    uint64_t reserved_1                                              : 19;
    uint64_t rmid_en                                                 : 1;
    uint64_t cos                                                     : 4;
    uint64_t reserved_2                                              : 11;
    uint64_t cos_en                                                  : 1;
    uint64_t reserved_3                                              : 15;
    uint64_t plza_en                                                 : 1;
  };

  struct {
    union {
      struct {
        uint32_t rmid                                                : 12;
        uint32_t reserved_1                                          : 19;
        uint32_t rmid_en                                             : 1;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t cos                                                 : 4;
        uint32_t reserved_1                                          : 11;
        uint32_t cos_en                                              : 1;
        uint32_t reserved_2                                          : 15;
        uint32_t plza_en                                             : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_pqr_plza_assoc_register;

#define MSR_L3_QOS_ABMC_CFG                                          0xC00003FD
typedef union {
  struct {
    uint64_t bw_type                                                 : 32;
    uint64_t bw_src                                                  : 15;
    uint64_t is_cos                                                  : 1;
    uint64_t ctr_id                                                  : 12;
    uint64_t reserved_1                                              : 2;
    uint64_t ctr_en                                                  : 1;
    uint64_t cfg_en                                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t bw_type                                             : 32;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3_qos_abmc_cfg_register;

#define MSR_L3_QOS_ABMC_DSC                                          0xC00003FE
typedef union {
  struct {
    uint64_t bw_type                                                 : 32;
    uint64_t bw_src                                                  : 15;
    uint64_t is_cos                                                  : 1;
    uint64_t ctr_id                                                  : 12;
    uint64_t reserved_1                                              : 2;
    uint64_t ctr_en                                                  : 1;
    uint64_t cfg_err                                                 : 1;
  };

  struct {
    union {
      struct {
        uint32_t bw_type                                             : 32;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3_qos_abmc_dsc_register;

#define MSR_L3_QOS_EXT_CFG                                           0xC00003FF
typedef union {
  struct {
    uint64_t abmc_en                                                 : 1;
    uint64_t sdciae_en                                               : 1;
  };

  struct {
    union {
      struct {
        uint32_t abmc_en                                             : 1;
        uint32_t sdciae_en                                           : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3_qos_ext_cfg_register;

#define MSR_QOS_EVT_CFG_0                                            0xC0000400
typedef union {
  struct {
    uint64_t lclfill                                                 : 1;
    uint64_t rmtfill                                                 : 1;
    uint64_t lclntwr                                                 : 1;
    uint64_t rmtntwr                                                 : 1;
    uint64_t lclslowfill                                             : 1;
    uint64_t rmtslowfill                                             : 1;
    uint64_t victimbw                                                : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_qos_evt_cfg_0_register;

#define MSR_QOS_EVT_CFG_1                                            0xC0000401
typedef union {
  struct {
    uint64_t lclfill                                                 : 1;
    uint64_t rmtfill                                                 : 1;
    uint64_t lclntwr                                                 : 1;
    uint64_t rmtntwr                                                 : 1;
    uint64_t lclslowfill                                             : 1;
    uint64_t rmtslowfill                                             : 1;
    uint64_t victimbw                                                : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_qos_evt_cfg_1_register;

#define MSR_MC4_MISC1                                                0xC0000408
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_misc1_register;

#define MSR_MC4_MISC2                                                0xC0000409
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_misc2_register;

#define MSR_MC4_MISC3                                                0xC000040A
typedef union {
  struct {
    uint64_t reserved_1                                              : 24;
    uint64_t blkp                                                    : 8;
    uint64_t errct                                                   : 16;
    uint64_t of                                                      : 1;
    uint64_t intt                                                    : 2;
    uint64_t cnte                                                    : 1;
    uint64_t lvtoff                                                  : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t int_p                                                   : 1;
    uint64_t lkd                                                     : 1;
    uint64_t cntp                                                    : 1;
    uint64_t val                                                     : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 24;
        uint32_t blkp                                                : 8;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mc4_misc3_register;

#define MSR_MCA_INTR_CFG                                             0xC0000410
typedef union {
  struct {
    uint64_t reserved_1                                              : 4;
    uint64_t deferred_lvt_offset                                     : 4;
    uint64_t reserved_2                                              : 4;
    uint64_t threshold_lvt_offset                                    : 4;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 4;
        uint32_t deferred_lvt_offset                                 : 4;
        uint32_t reserved_2                                          : 4;
        uint32_t threshold_lvt_offset                                : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_intr_cfg_register;

#define MSR_MCA_QUERY0                                               0xC0000420
typedef union {
  struct {
    uint64_t query                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_query0_register;

#define MSR_MCA_QUERY1                                               0xC0000421
typedef union {
  struct {
    uint64_t query                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_query1_register;

#define MSR_MCA_QUERY2                                               0xC0000422
typedef union {
  struct {
    uint64_t query                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_query2_register;

#define MSR_MCA_QUERY3                                               0xC0000423
typedef union {
  struct {
    uint64_t query                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_query3_register;

#define MSR_L3QOS_GL_BW_CONTROL_0                                    0xC0000600
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_gl_bw_control_0_register;

#define MSR_L3QOS_GL_BW_CONTROL_N                                    0xC0000600
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_gl_bw_control_n_register;

#define MSR_L3QOS_GL_SLOWBW_CONTROL_0                                0xC0000680
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_gl_slowbw_control_0_register;

#define MSR_L3QOS_GL_SLOWBW_CONTROL_N                                0xC0000680
typedef union {
  struct {
    uint64_t ceiling                                                 : 63;
    uint64_t u                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t u                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3qos_gl_slowbw_control_n_register;

#define MSR_MCA_CTL                                                  0xC0002000
typedef union {
  struct {
    uint64_t enable                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_ctl_register;

#define MSR_MCA_STATUS                                               0xC0002001
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t implementation_specific3                                : 11;
    uint64_t poison                                                  : 1;
    uint64_t deferred                                                : 1;
    uint64_t implementation_specific2                                : 8;
    uint64_t syndv                                                   : 1;
    uint64_t physaddrv                                               : 1;
    uint64_t tcc                                                     : 1;
    uint64_t implementation_specific                                 : 1;
    uint64_t pcc                                                     : 1;
    uint64_t addrv                                                   : 1;
    uint64_t miscv                                                   : 1;
    uint64_t en                                                      : 1;
    uint64_t uc                                                      : 1;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_status_register;

#define MSR_MCA_ADDR                                                 0xC0002002
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_addr_register;

#define MSR_MCA_MISC0                                                0xC0002003
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_misc0_register;

#define MSR_MCA_CONFIG                                               0xC0002004
typedef union {
  struct {
    uint64_t mcax                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t deferred_logging_supported                              : 1;
    uint64_t reserved_2                                              : 2;
    uint64_t deferred_int_type_supported                             : 1;
    uint64_t fatal_mask_supported                                    : 1;
    uint64_t de_stat_err_code_supported                              : 1;
    uint64_t lsb_in_stat_supported                                   : 1;
    uint64_t fru_text_in_mca                                         : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t phys_addr_v_supported                                   : 1;
    uint64_t reserved_4                                              : 20;
    uint64_t mcax_en                                                 : 1;
    uint64_t reserved_5                                              : 1;
    uint64_t log_deferred_en                                         : 1;
    uint64_t reserved_6                                              : 2;
    uint64_t deferred_int_type                                       : 2;
    uint64_t reserved_7                                              : 1;
    uint64_t int_en                                                  : 1;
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
      };
      uint32_t flags;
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
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_config_register;

#define MSR_MCA_IPID                                                 0xC0002005
typedef union {
  struct {
    uint64_t instance_id                                             : 32;
    uint64_t hwid                                                    : 12;
    uint64_t instance_id_hi                                          : 4;
    uint64_t mca_type                                                : 16;
  };

  struct {
    union {
      struct {
        uint32_t instance_id                                         : 32;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t hwid                                                : 12;
        uint32_t instance_id_hi                                      : 4;
        uint32_t mca_type                                            : 16;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_ipid_register;

#define MSR_MCA_SYND                                                 0xC0002006
typedef union {
  struct {
    uint64_t syndrome                                                : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_synd_register;

#define MSR_MCA_DESTAT                                               0xC0002008
typedef union {
  struct {
    uint64_t mca_error_code                                          : 16;
    uint64_t extended_error_code                                     : 16;
    uint64_t model_dependent_lo                                      : 12;
    uint64_t deferred                                                : 1;
    uint64_t model_dependent_mid                                     : 8;
    uint64_t synd_v                                                  : 1;
    uint64_t phys_addr_v                                             : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t model_dependent_hi                                      : 2;
    uint64_t addr_v                                                  : 1;
    uint64_t model_dependent                                         : 3;
    uint64_t overflow                                                : 1;
    uint64_t valid                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t mca_error_code                                      : 16;
        uint32_t extended_error_code                                 : 16;
      };
      uint32_t flags;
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
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_destat_register;

#define MSR_MCA_DEADDR                                               0xC0002009
typedef union {
  struct {
    uint64_t addr                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_deaddr_register;

#define MSR_MCA_MISC1                                                0xC000200A
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_misc1_register;

#define MSR_MCA_MISC2                                                0xC000200B
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_misc2_register;

#define MSR_MCA_MISC3                                                0xC000200C
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_misc3_register;

#define MSR_MCA_MISC4                                                0xC000200D
typedef union {
  struct {
    uint64_t misc                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_misc4_register;

#define MSR_MCA_SYND1                                                0xC000200E
typedef union {
  struct {
    uint64_t syndrome                                                : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_synd1_register;

#define MSR_MCA_SYND2                                                0xC000200F
typedef union {
  struct {
    uint64_t syndrome                                                : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_mca_synd2_register;

#define MSR_PERFEVTSEL0                                              0xC0010000
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel0_register;

#define MSR_PERFEVTSEL1                                              0xC0010001
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel1_register;

#define MSR_PERFEVTSEL2                                              0xC0010002
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel2_register;

#define MSR_PERFEVTSEL3                                              0xC0010003
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel3_register;

#define MSR_PERFCTR0                                                 0xC0010004
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr0_register;

#define MSR_PERFCTR1                                                 0xC0010005
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr1_register;

#define MSR_PERFCTR2                                                 0xC0010006
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr2_register;

#define MSR_PERFCTR3                                                 0xC0010007
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr3_register;

#define MSR_SYSCFG                                                   0xC0010010
typedef union {
  struct {
    uint64_t reserved_1                                              : 18;
    uint64_t mfde                                                    : 1;
    uint64_t mfdm                                                    : 1;
    uint64_t mvdm                                                    : 1;
    uint64_t tom2                                                    : 1;
    uint64_t fwb                                                     : 1;
    uint64_t meme                                                    : 1;
    uint64_t snpe                                                    : 1;
    uint64_t vmple                                                   : 1;
    uint64_t hmke                                                    : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_syscfg_register;

#define MSR_HWCR                                                     0xC0010015
typedef union {
  struct {
    uint64_t smm_lock                                                : 1;
    uint64_t reserved_1                                              : 24;
    uint64_t cpb_dis                                                 : 1;
    uint64_t reserved_2                                              : 4;
    uint64_t ir_perf_en                                              : 1;
    uint64_t reserved_3                                              : 2;
    uint64_t smm_pg_cfg_lock                                         : 1;
    uint64_t downgrade_fp512to_fp256                                 : 1;
    uint64_t cpuid_user_dis                                          : 1;
    uint64_t reserved_4                                              : 4;
    uint64_t report_same_fp_width                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t smm_lock                                            : 1;
        uint32_t reserved_1                                          : 24;
        uint32_t cpb_dis                                             : 1;
        uint32_t reserved_2                                          : 4;
        uint32_t ir_perf_en                                          : 1;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 1;
        uint32_t smm_pg_cfg_lock                                     : 1;
        uint32_t downgrade_fp512to_fp256                             : 1;
        uint32_t cpuid_user_dis                                      : 1;
        uint32_t reserved_2                                          : 4;
        uint32_t report_same_fp_width                                : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_hwcr_register;

#define MSR_IORRBASE0                                                0xC0010016
typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t wr                                                      : 1;
    uint64_t rd                                                      : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 3;
        uint32_t wr                                                  : 1;
        uint32_t rd                                                  : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_iorrbase0_register;

#define MSR_IORRMASK0                                                0xC0010017
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_iorrmask0_register;

#define MSR_IORRBASE1                                                0xC0010018
typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t wr                                                      : 1;
    uint64_t rd                                                      : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t phys_base                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 3;
        uint32_t wr                                                  : 1;
        uint32_t rd                                                  : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_iorrbase1_register;

#define MSR_IORRMASK1                                                0xC0010019
typedef union {
  struct {
    uint64_t reserved_1                                              : 11;
    uint64_t v                                                       : 1;
    uint64_t phys_mask                                               : 40;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 11;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_iorrmask1_register;

#define MSR_TOP_MEM                                                  0xC001001A
typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t tom                                                     : 29;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_top_mem_register;

#define MSR_TOP_MEM2                                                 0xC001001D
typedef union {
  struct {
    uint64_t reserved_1                                              : 23;
    uint64_t tom                                                     : 29;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_top_mem2_register;

#define MSR_PROCESSOR_NAME_STRING                                    0xC0010030
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_processor_name_string_register;

#define MSR_PROCESSOR_NAME_STRING_C0010031                           0xC0010031
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_processor_name_string_c0010031_register;

#define MSR_PROCESSOR_NAME_STRING_C0010032                           0xC0010032
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_processor_name_string_c0010032_register;

#define MSR_PROCESSOR_NAME_STRING_C0010033                           0xC0010033
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_processor_name_string_c0010033_register;

#define MSR_PROCESSOR_NAME_STRING_C0010034                           0xC0010034
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_processor_name_string_c0010034_register;

#define MSR_PROCESSOR_NAME_STRING_C0010035                           0xC0010035
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_processor_name_string_c0010035_register;

#define MSR_SMI_TRIGGER_IO_CYCLE                                     0xC0010056
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_smi_trigger_io_cycle_register;

#define MSR_P_STATE_CURRENT_LIMIT                                    0xC0010061
typedef union {
  struct {
    uint64_t cur_pstate_limit                                        : 4;
    uint64_t pstate_max_val                                          : 4;
  };

  struct {
    union {
      struct {
        uint32_t cur_pstate_limit                                    : 4;
        uint32_t pstate_max_val                                      : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_p_state_current_limit_register;

#define MSR_P_STATE_CONTROL                                          0xC0010062
typedef union {
  struct {
    uint64_t pstate_cmd                                              : 4;
  };

  struct {
    union {
      struct {
        uint32_t pstate_cmd                                          : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_p_state_control_register;

#define MSR_P_STATE_STATUS                                           0xC0010063
typedef union {
  struct {
    uint64_t cur_pstate                                              : 4;
  };

  struct {
    union {
      struct {
        uint32_t cur_pstate                                          : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_p_state_status_register;

#define MSR_CPU_WATCHDOG_TIMER                                       0xC0010074
typedef union {
  struct {
    uint64_t en                                                      : 1;
    uint64_t tb                                                      : 2;
    uint64_t cs                                                      : 4;
  };

  struct {
    union {
      struct {
        uint32_t en                                                  : 1;
        uint32_t tb                                                  : 2;
        uint32_t cs                                                  : 4;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cpu_watchdog_timer_register;

#define MSR_SMBASE                                                   0xC0010111
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_smbase_register;

#define MSR_SMM_ADDR                                                 0xC0010112
typedef union {
  struct {
    uint64_t reserved_1                                              : 17;
    uint64_t base                                                    : 35;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_smm_addr_register;

#define MSR_SMM_MASK                                                 0xC0010113
typedef union {
  struct {
    uint64_t ae                                                      : 1;
    uint64_t te                                                      : 1;
    uint64_t reserved_1                                              : 15;
    uint64_t mask                                                    : 35;
  };

  struct {
    union {
      struct {
        uint32_t ae                                                  : 1;
        uint32_t te                                                  : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_smm_mask_register;

#define MSR_VM_CR                                                    0xC0010114
typedef union {
  struct {
    uint64_t dpd                                                     : 1;
    uint64_t r_init                                                  : 1;
    uint64_t dis_a20m                                                : 1;
    uint64_t lock                                                    : 1;
    uint64_t svmdis                                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t dpd                                                 : 1;
        uint32_t r_init                                              : 1;
        uint32_t dis_a20m                                            : 1;
        uint32_t lock                                                : 1;
        uint32_t svmdis                                              : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_vm_cr_register;

#define MSR_IGNNE                                                    0xC0010115
typedef union {
  struct {
    uint64_t ignne                                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t ignne                                               : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ignne_register;

#define MSR_SMM_CTL                                                  0xC0010116
typedef union {
  struct {
    uint64_t dismiss                                                 : 1;
    uint64_t enter                                                   : 1;
    uint64_t smi_cycle                                               : 1;
    uint64_t exit                                                    : 1;
    uint64_t rsm_cycle                                               : 1;
  };

  struct {
    union {
      struct {
        uint32_t dismiss                                             : 1;
        uint32_t enter                                               : 1;
        uint32_t smi_cycle                                           : 1;
        uint32_t exit                                                : 1;
        uint32_t rsm_cycle                                           : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_smm_ctl_register;

#define MSR_VM_HSAVE_PA                                              0xC0010117
typedef union {
  struct {
    uint64_t reserved_1                                              : 12;
    uint64_t hsave_pa                                                : 40;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_vm_hsave_pa_register;

#define MSR_SVM_KEY                                                  0xC0010118
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_svm_key_register;

#define MSR_SMM_KEY                                                  0xC0010119
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_smm_key_register;

#define MSR_LOCAL_SMI_STATUS                                         0xC001011A
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_local_smi_status_register;

#define MSR_DOORBELL_REGISTER                                        0xC001011B
typedef union {
  struct {
    uint64_t physical_apicid                                         : 32;
  };

  struct {
    union {
      struct {
        uint32_t physical_apicid                                     : 32;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_doorbell_register_register;

#define MSR_VMPAGE_FLUSH                                             0xC001011E
typedef union {
  struct {
    uint64_t asid                                                    : 12;
    uint64_t virtual_address                                         : 52;
  };

  struct {
    union {
      struct {
        uint32_t asid                                                : 12;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_vmpage_flush_register;

#define MSR_VIRT_SPEC_CTRL                                           0xC001011F
typedef union {
  struct {
    uint64_t reserved_1                                              : 2;
    uint64_t ssbd                                                    : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 2;
        uint32_t ssbd                                                : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_virt_spec_ctrl_register;

#define MSR_GHCB                                                     0xC0010130
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ghcb_register;

#define MSR_SEV_STATUS                                               0xC0010131
typedef union {
  struct {
    uint64_t sev_enabled                                             : 1;
    uint64_t sev_es_enabled                                          : 1;
    uint64_t snp_active                                              : 1;
    uint64_t v_tom_active                                            : 1;
    uint64_t reflect_vc_active                                       : 1;
    uint64_t restricted_injection_active                             : 1;
    uint64_t alternate_injection_active                              : 1;
    uint64_t debug_virtualization_active                             : 1;
    uint64_t prevent_host_ibs_active                                 : 1;
    uint64_t snpbtb_isolation_active                                 : 1;
    uint64_t vmpl_sss_active                                         : 1;
    uint64_t secure_tsc_active                                       : 1;
    uint64_t vmgexit_parameter_active                                : 1;
    uint64_t pmc_virtualization_active                               : 1;
    uint64_t ibs_virtualization_active                               : 1;
    uint64_t guest_intercept_ctl_active                              : 1;
    uint64_t vmsa_reg_prot_active                                    : 1;
    uint64_t smt_protection_active                                   : 1;
    uint64_t secure_avic_active                                      : 1;
    uint64_t enh_smt_protection_active                               : 1;
    uint64_t reserved_1                                              : 3;
    uint64_t ibpb_on_entry_active                                    : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_sev_status_register;

#define MSR_RMP_BASE                                                 0xC0010132
typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_rmp_base_register;

#define MSR_RMP_END                                                  0xC0010133
typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_rmp_end_register;

#define MSR_GUEST_TSC_FREQ                                           0xC0010134
typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_guest_tsc_freq_register;

#define MSR_VIRTUAL_TOM                                              0xC0010135
typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_virtual_tom_register;

#define MSR_SEGMENTED_RMP_CFG                                        0xC0010136
typedef union {
  struct {
    uint64_t seg_rmp_en                                              : 1;
    uint64_t reserved_1                                              : 7;
    uint64_t rmp_seg_size                                            : 6;
  };

  struct {
    union {
      struct {
        uint32_t seg_rmp_en                                          : 1;
        uint32_t reserved_1                                          : 7;
        uint32_t rmp_seg_size                                        : 6;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_segmented_rmp_cfg_register;

#define MSR_IDLE_WAKEUP_ICR                                          0xC0010137
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_idle_wakeup_icr_register;

#define MSR_SECURE_AVIC_CTRL                                         0xC0010138
typedef union {
  struct {
    uint64_t secure_avic_en                                          : 1;
    uint64_t allowed_nmi                                             : 1;
    uint64_t reserved_1                                              : 10;
    uint64_t guest_apic_backing_page_ptr                             : 40;
  };

  struct {
    union {
      struct {
        uint32_t secure_avic_en                                      : 1;
        uint32_t allowed_nmi                                         : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_secure_avic_ctrl_register;

#define MSR_RMPOPT_BASE                                              0xC0010139
typedef union {
  struct {
    uint64_t rmpopt_en                                               : 1;
    uint64_t rmpopt_table_size                                       : 22;
    uint64_t reserved_1                                              : 7;
    uint64_t rmpopt_base_addr                                        : 22;
  };

  struct {
    union {
      struct {
        uint32_t rmpopt_en                                           : 1;
        uint32_t rmpopt_table_size                                   : 22;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_rmpopt_base_register;

#define MSR_VCPU_ID                                                  0xC001013A
typedef union {
  struct {
    uint64_t address                                                 : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_vcpu_id_register;

#define MSR_OSVW_ID_LENGTH                                           0xC0010140
typedef union {
  struct {
    uint64_t osvw_id_length                                          : 16;
  };

  struct {
    union {
      struct {
        uint32_t osvw_id_length                                      : 16;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_osvw_id_length_register;

#define MSR_OSVW_STATUS                                              0xC0010141
typedef union {
  struct {
    uint64_t osvw_e                                                  : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_osvw_status_register;

#define MSR_PERFEVTSEL0_C0010200                                     0xC0010200
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel0_c0010200_register;

#define MSR_PERFCTR0_C0010201                                        0xC0010201
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr0_c0010201_register;

#define MSR_PERFEVTSEL1_C0010202                                     0xC0010202
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel1_c0010202_register;

#define MSR_PERFCTR1_C0010203                                        0xC0010203
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr1_c0010203_register;

#define MSR_PERFEVTSEL2_C0010204                                     0xC0010204
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel2_c0010204_register;

#define MSR_PERFCTR2_C0010205                                        0xC0010205
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr2_c0010205_register;

#define MSR_PERFEVTSEL3_C0010206                                     0xC0010206
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel3_c0010206_register;

#define MSR_PERFCTR3_C0010207                                        0xC0010207
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr3_c0010207_register;

#define MSR_PERFEVTSEL4                                              0xC0010208
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel4_register;

#define MSR_PERFCTR4                                                 0xC0010209
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr4_register;

#define MSR_PERFEVTSEL5                                              0xC001020A
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t usr                                                     : 1;
    uint64_t os                                                      : 1;
    uint64_t edge                                                    : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t inv                                                     : 1;
    uint64_t cnt_mask                                                : 8;
    uint64_t event_select_11_8                                       : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t hg_only                                                 : 2;
    uint64_t reserved_4                                              : 1;
    uint64_t prec_ret                                                : 1;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
        uint32_t reserved_1                                          : 4;
        uint32_t hg_only                                             : 2;
        uint32_t reserved_2                                          : 1;
        uint32_t prec_ret                                            : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfevtsel5_register;

#define MSR_PERFCTR5                                                 0xC001020B
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_perfctr5_register;

#define MSR_L2I_PERFEVTSEL0                                          0xC0010230
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfevtsel0_register;

#define MSR_L2I_PERFCTR0                                             0xC0010231
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfctr0_register;

#define MSR_L2I_PERFEVTSEL1                                          0xC0010232
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfevtsel1_register;

#define MSR_L2I_PERFCTR1                                             0xC0010233
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfctr1_register;

#define MSR_L2I_PERFEVTSEL2                                          0xC0010234
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfevtsel2_register;

#define MSR_L2I_PERFCTR2                                             0xC0010235
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfctr2_register;

#define MSR_L2I_PERFEVTSEL3                                          0xC0010236
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfevtsel3_register;

#define MSR_L2I_PERFCTR3                                             0xC0010237
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l2i_perfctr3_register;

#define MSR_NB_PERFEVTSELI_I_0_15                                    0xC0010240
typedef union {
  struct {
    uint64_t event_select_7_0                                        : 8;
    uint64_t unit_mask                                               : 8;
    uint64_t reserved_1                                              : 4;
    uint64_t int_                                                    : 1;
    uint64_t reserved_2                                              : 1;
    uint64_t en                                                      : 1;
    uint64_t reserved_3                                              : 9;
    uint64_t event_select_11_8                                       : 4;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t event_select_11_8                                   : 4;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_nb_perfevtseli_i_0_15_register;

#define MSR_NB_PERFCTRI_I_0_15                                       0xC0010241
typedef union {
  struct {
    uint64_t count                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_nb_perfctri_i_0_15_register;

#define MSR_CPPC_CAPABILITY_1                                        0xC00102B0
typedef union {
  struct {
    uint64_t lowest_perf                                             : 8;
    uint64_t low_non_lin_perf                                        : 8;
    uint64_t nominal_perf                                            : 8;
    uint64_t highest_perf                                            : 8;
    uint64_t floor_perf_cnt                                          : 8;
  };

  struct {
    union {
      struct {
        uint32_t lowest_perf                                         : 8;
        uint32_t low_non_lin_perf                                    : 8;
        uint32_t nominal_perf                                        : 8;
        uint32_t highest_perf                                        : 8;
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t floor_perf_cnt                                      : 8;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cppc_capability_1_register;

#define MSR_CPPC_ENABLE                                              0xC00102B1
typedef union {
  struct {
    uint64_t cppc_en                                                 : 1;
  };

  struct {
    union {
      struct {
        uint32_t cppc_en                                             : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cppc_enable_register;

#define MSR_CPPC_CAPABILITY_2                                        0xC00102B2
typedef union {
  struct {
    uint64_t max_perf                                                : 8;
  };

  struct {
    union {
      struct {
        uint32_t max_perf                                            : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cppc_capability_2_register;

#define MSR_CPPC_REQUEST                                             0xC00102B3
typedef union {
  struct {
    uint64_t max_perf                                                : 8;
    uint64_t min_perf                                                : 8;
    uint64_t des_perf                                                : 8;
    uint64_t energy_perf_pref                                        : 8;
  };

  struct {
    union {
      struct {
        uint32_t max_perf                                            : 8;
        uint32_t min_perf                                            : 8;
        uint32_t des_perf                                            : 8;
        uint32_t energy_perf_pref                                    : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cppc_request_register;

#define MSR_CPPC_STATUS                                              0xC00102B4
typedef union {
  struct {
    uint64_t reserved_1                                              : 1;
    uint64_t min_ex                                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 1;
        uint32_t min_ex                                              : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cppc_status_register;

#define MSR_CPPC_REQUEST_2                                           0xC00102B5
typedef union {
  struct {
    uint64_t floor_perf                                              : 8;
  };

  struct {
    union {
      struct {
        uint32_t floor_perf                                          : 8;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_cppc_request_2_register;

#define MSR_LASTBRANCHSTACKFROMIP                                    0xC0010300
typedef union {
  struct {
    uint64_t branch_from_ip                                          : 57;
    uint64_t reserved_1                                              : 6;
    uint64_t m                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 31;
        uint32_t m                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastbranchstackfromip_register;

#define MSR_LASTBRANCHSTACKTOIP                                      0xC0010301
typedef union {
  struct {
    uint64_t branch_to_ip                                            : 57;
    uint64_t reserved_1                                              : 5;
    uint64_t spec                                                    : 1;
    uint64_t v                                                       : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 30;
        uint32_t spec                                                : 1;
        uint32_t v                                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_lastbranchstacktoip_register;

#define MSR_IBSMEMCTL                                                0xC0010380
typedef union {
  struct {
    uint64_t ibs_mem_max_cnt_19_4                                    : 16;
    uint64_t ibs_mem_l3miss_only                                     : 1;
    uint64_t ibs_mem_en                                              : 1;
    uint64_t ibs_mem_val                                             : 1;
    uint64_t ibs_mem_cnt_ctl                                         : 1;
    uint64_t ibs_mem_max_cnt_26_20                                   : 7;
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_cur_cnt_26_0                                    : 27;
    uint64_t ibs_mem_lat_thrsh                                       : 4;
    uint64_t ibs_mem_lat_flt_en                                      : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t ibs_mem_cur_cnt_26_0                                : 27;
        uint32_t ibs_mem_lat_thrsh                                   : 4;
        uint32_t ibs_mem_lat_flt_en                                  : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemctl_register;

#define MSR_IBSMEMCTL2                                               0xC0010381
typedef union {
  struct {
    uint64_t ibs_mem_dis                                             : 1;
    uint64_t ibs_mem_excl_rip63eq0                                   : 1;
    uint64_t ibs_mem_excl_rip63eq1                                   : 1;
    uint64_t ibs_mem_strm_st_filter                                  : 1;
  };

  struct {
    union {
      struct {
        uint32_t ibs_mem_dis                                         : 1;
        uint32_t ibs_mem_excl_rip63eq0                               : 1;
        uint32_t ibs_mem_excl_rip63eq1                               : 1;
        uint32_t ibs_mem_strm_st_filter                              : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemctl2_register;

#define MSR_IBSMEMDATA2                                              0xC0010382
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemdata2_register;

#define MSR_IBSMEMDATA3                                              0xC0010383
typedef union {
  struct {
    uint64_t ibs_mem_ld_op                                           : 1;
    uint64_t ibs_mem_st_op                                           : 1;
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_mem_dc_miss                                         : 1;
    uint64_t ibs_mem_mis_acc                                         : 1;
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_mem_wc_mem_acc                                      : 1;
    uint64_t ibs_mem_uc_mem_acc                                      : 1;
    uint64_t ibs_mem_locked_op                                       : 1;
    uint64_t ibs_mem_miss_no_mab_alloc                               : 1;
    uint64_t ibs_mem_dc_lin_addr_valid                               : 1;
    uint64_t ibs_mem_dc_phy_addr_valid                               : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_mem_l2miss                                          : 1;
    uint64_t ibs_mem_sw_pf                                           : 1;
    uint64_t ibs_mem_width                                           : 4;
    uint64_t ibs_mem_dc_miss_open_reqs_5_0                           : 6;
    uint64_t ibs_mem_dc_miss_lat_15_0                                : 16;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t ibs_mem_dc_miss_lat_15_0                            : 16;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemdata3_register;

#define MSR_IBSMEMLINAD                                              0xC0010384
typedef union {
  struct {
    uint64_t ibs_mem_lin_ad                                          : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemlinad_register;

#define MSR_IBSMEMPHYSAD                                             0xC0010385
typedef union {
  struct {
    uint64_t ibs_mem_phys_ad                                         : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemphysad_register;

#define MSR_IBSMEMRIP                                                0xC0010386
typedef union {
  struct {
    uint64_t ibs_mem_rip                                             : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsmemrip_register;

#define MSR_IBSBUFFERBASE                                            0xC0010390
typedef union {
  struct {
    uint64_t ibs_buffer_en                                           : 1;
    uint64_t tsc_record_en                                           : 1;
    uint64_t reserved_1                                              : 10;
    uint64_t ibs_buffer_lin_addr                                     : 52;
  };

  struct {
    union {
      struct {
        uint32_t ibs_buffer_en                                       : 1;
        uint32_t tsc_record_en                                       : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsbufferbase_register;

#define MSR_IBSBUFFERSIZE                                            0xC0010391
typedef union {
  struct {
    uint64_t reserved_1                                              : 3;
    uint64_t ibs_buffer_size                                         : 17;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 3;
        uint32_t ibs_buffer_size                                     : 17;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsbuffersize_register;

#define MSR_IBSBUFFERTAIL                                            0xC0010392
typedef union {
  struct {
    uint64_t ibs_buffer_full                                         : 1;
    uint64_t ibs_buffer_fail                                         : 1;
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_buffer_tail                                         : 17;
  };

  struct {
    union {
      struct {
        uint32_t ibs_buffer_full                                     : 1;
        uint32_t ibs_buffer_fail                                     : 1;
        uint32_t reserved_1                                          : 1;
        uint32_t ibs_buffer_tail                                     : 17;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsbuffertail_register;

#define MSR_DR1_ADDR_MASK                                            0xC0011019
typedef union {
  struct {
    uint64_t mask                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_dr1_addr_mask_register;

#define MSR_DR2_ADDR_MASK                                            0xC001101A
typedef union {
  struct {
    uint64_t mask                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_dr2_addr_mask_register;

#define MSR_DR3_ADDR_MASK                                            0xC001101B
typedef union {
  struct {
    uint64_t mask                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_dr3_addr_mask_register;

#define MSR_DR0_ADDR_MASK                                            0xC0011027
typedef union {
  struct {
    uint64_t mask                                                    : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_dr0_addr_mask_register;

#define MSR_IBSFETCHCTL                                              0xC0011030
typedef union {
  struct {
    uint64_t ibs_fetch_max_cnt                                       : 16;
    uint64_t ibs_fetch_cnt                                           : 16;
    uint64_t ibs_fetch_lat                                           : 16;
    uint64_t ibs_fetch_en                                            : 1;
    uint64_t ibs_fetch_val                                           : 1;
    uint64_t ibs_fetch_comp                                          : 1;
    uint64_t ibs_ic_miss                                             : 1;
    uint64_t ibs_phy_addr_valid                                      : 1;
    uint64_t ibs_l1tlb_pg_sz                                         : 2;
    uint64_t ibs_l1tlb_miss                                          : 1;
    uint64_t ibs_fetch_l2tlb_miss                                    : 1;
    uint64_t ibs_rand_en                                             : 1;
    uint64_t ibs_fetch_l2miss                                        : 1;
    uint64_t ibs_l3miss_only                                         : 1;
    uint64_t ibs_fetch_oc_miss                                       : 1;
    uint64_t ibs_fetch_l3miss                                        : 1;
  };

  struct {
    union {
      struct {
        uint32_t ibs_fetch_max_cnt                                   : 16;
        uint32_t ibs_fetch_cnt                                       : 16;
      };
      uint32_t flags;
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
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsfetchctl_register;

#define MSR_IBSFETCHLINAD                                            0xC0011031
typedef union {
  struct {
    uint64_t ibs_fetch_lin_ad                                        : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsfetchlinad_register;

#define MSR_IBSFETCHPHYSAD                                           0xC0011032
typedef union {
  struct {
    uint64_t ibs_fetch_phys_ad                                       : 52;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsfetchphysad_register;

#define MSR_IBSOPCTL                                                 0xC0011033
typedef union {
  struct {
    uint64_t ibs_op_max_cnt_19_4                                     : 16;
    uint64_t ibs_op_l3miss_only                                      : 1;
    uint64_t ibs_op_en                                               : 1;
    uint64_t ibs_op_val                                              : 1;
    uint64_t ibs_op_cnt_ctl                                          : 1;
    uint64_t ibs_op_max_cnt_26_20                                    : 7;
    uint64_t reserved_1                                              : 5;
    uint64_t ibs_op_cur_cnt_26_0                                     : 27;
    uint64_t ibs_op_lat_thrsh_3_0                                    : 4;
    uint64_t ibs_op_lat_flt_en                                       : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t ibs_op_cur_cnt_26_0                                 : 27;
        uint32_t ibs_op_lat_thrsh_3_0                                : 4;
        uint32_t ibs_op_lat_flt_en                                   : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsopctl_register;

#define MSR_IBSOPRIP                                                 0xC0011034
typedef union {
  struct {
    uint64_t ibs_op_rip                                              : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsoprip_register;

#define MSR_IBSOPDATA1                                               0xC0011035
typedef union {
  struct {
    uint64_t reserved_1                                              : 34;
    uint64_t ibs_op_return                                           : 1;
    uint64_t ibs_op_brn_taken                                        : 1;
    uint64_t ibs_op_brn_misp                                         : 1;
    uint64_t ibs_op_brn_ret                                          : 1;
    uint64_t ibs_rip_invalid                                         : 1;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t reserved_1                                          : 2;
        uint32_t ibs_op_return                                       : 1;
        uint32_t ibs_op_brn_taken                                    : 1;
        uint32_t ibs_op_brn_misp                                     : 1;
        uint32_t ibs_op_brn_ret                                      : 1;
        uint32_t ibs_rip_invalid                                     : 1;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsopdata1_register;

#define MSR_IBSOPDATA2                                               0xC0011036
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsopdata2_register;

#define MSR_IBSOPDATA3                                               0xC0011037
typedef union {
  struct {
    uint64_t ibs_ld_op                                               : 1;
    uint64_t ibs_st_op                                               : 1;
    uint64_t ibs_dc_l1tlb_miss                                       : 1;
    uint64_t ibs_dc_l2tlb_miss                                       : 1;
    uint64_t ibs_dc_page_size_1_0                                    : 2;
    uint64_t reserved_1                                              : 1;
    uint64_t ibs_dc_miss                                             : 1;
    uint64_t ibs_dc_mis_acc                                          : 1;
    uint64_t reserved_2                                              : 4;
    uint64_t ibs_dc_wc_mem_acc                                       : 1;
    uint64_t ibs_dc_uc_mem_acc                                       : 1;
    uint64_t ibs_dc_locked_op                                        : 1;
    uint64_t ibs_dc_miss_no_mab_alloc                                : 1;
    uint64_t ibs_dc_lin_addr_valid                                   : 1;
    uint64_t ibs_dc_phy_addr_valid                                   : 1;
    uint64_t reserved_3                                              : 1;
    uint64_t ibs_dc_l2miss                                           : 1;
    uint64_t ibs_dc_sw_pf                                            : 1;
    uint64_t ibs_dc_mem_width_3_0                                    : 4;
    uint64_t ibs_dc_miss_open_mem_reqs_5_0                           : 6;
    uint64_t ibs_dc_miss_lat_15_0                                    : 16;
    uint64_t ibs_dc_tlb_refill_lat_15_0                              : 16;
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
      uint32_t flags;
    } low;
    union {
      struct {
        uint32_t ibs_dc_miss_lat_15_0                                : 16;
        uint32_t ibs_dc_tlb_refill_lat_15_0                          : 16;
      };
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsopdata3_register;

#define MSR_IBSDCLINAD                                               0xC0011038
typedef union {
  struct {
    uint64_t ibs_dc_lin_ad                                           : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsdclinad_register;

#define MSR_IBSDCPHYSAD                                              0xC0011039
typedef union {
  struct {
    uint64_t ibs_dc_phys_ad                                          : 52;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsdcphysad_register;

#define MSR_IBSCTL                                                   0xC001103A
typedef union {
  struct {
    uint64_t ibs_ext_lvt_offset                                      : 4;
    uint64_t reserved_1                                              : 4;
    uint64_t ibs_ext_lvt_offset_val                                  : 1;
    uint64_t reserved_2                                              : 7;
    uint64_t ibs_mem_ext_lvt_offset                                  : 4;
    uint64_t reserved_3                                              : 4;
    uint64_t ibs_mem_ext_lvt_offset_val                              : 1;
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
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsctl_register;

#define MSR_IBSBRTARGET                                              0xC001103B
typedef union {
  struct {
    uint64_t ibs_br_target                                           : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsbrtarget_register;

#define MSR_IBSFETCHEXTDCTL                                          0xC001103C
typedef union {
  struct {
    uint64_t ibs_fetch_itlb_refill_lat                               : 16;
  };

  struct {
    union {
      struct {
        uint32_t ibs_fetch_itlb_refill_lat                           : 16;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsfetchextdctl_register;

#define MSR_IBSOPCTL2                                                0xC001103E
typedef union {
  struct {
    uint64_t ibs_op_dis                                              : 1;
    uint64_t ibs_op_excl_rip63eq0                                    : 1;
    uint64_t ibs_op_excl_rip63eq1                                    : 1;
    uint64_t ibs_op_strm_st_filter                                   : 1;
  };

  struct {
    union {
      struct {
        uint32_t ibs_op_dis                                          : 1;
        uint32_t ibs_op_excl_rip63eq0                                : 1;
        uint32_t ibs_op_excl_rip63eq1                                : 1;
        uint32_t ibs_op_strm_st_filter                               : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsopctl2_register;

#define MSR_IBSFETCHCTL2                                             0xC001103F
typedef union {
  struct {
    uint64_t ibs_fetch_dis                                           : 1;
    uint64_t ibs_fetch_lat_filter                                    : 4;
    uint64_t ibs_fetch_excl_addr63eq1                                : 1;
    uint64_t ibs_fetch_excl_addr63eq0                                : 1;
  };

  struct {
    union {
      struct {
        uint32_t ibs_fetch_dis                                       : 1;
        uint32_t ibs_fetch_lat_filter                                : 4;
        uint32_t ibs_fetch_excl_addr63eq1                            : 1;
        uint32_t ibs_fetch_excl_addr63eq0                            : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ibsfetchctl2_register;

#define MSR_L3RANGERESERVEBASEADDR                                   0xC0011095
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3rangereservebaseaddr_register;

#define MSR_L3RANGERESERVEMAXADDR                                    0xC0011096
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3rangereservemaxaddr_register;

#define MSR_L3RANGERESERVEWAYMASK                                    0xC001109A
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_l3rangereservewaymask_register;

#define MSR_TSC_ADJUST                                               0x0000003B
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_tsc_adjust_register;

#define MSR_BP_CFG                                                   0xC001102E
typedef union {
  struct {
    uint64_t reserved_1                                              : 4;
    uint64_t bp_spec_reduce                                          : 1;
  };

  struct {
    union {
      struct {
        uint32_t reserved_1                                          : 4;
        uint32_t bp_spec_reduce                                      : 1;
      };
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_bp_cfg_register;

#define MSR_PTSC                                                     0xC0010280
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_ptsc_register;

#define MSR_SVSM_COMM_PAGE                                           0xC001F000
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_svsm_comm_page_register;

#define MSR_VIRT_RMPUPDATE                                           0xC001F001
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_virt_rmpupdate_register;

#define MSR_VIRT_PSMASH                                              0xC001F002
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
} msr_virt_psmash_register;

#define MSR_VIRT_RMPREAD                                             0xC001F003
typedef union {
  struct {
    uint64_t value                                                   : 64;
  };

  struct {
    union {
      uint32_t flags;
    } low;
    union {
      uint32_t flags;
    } high;
  };

  uint64_t flags;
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

