// DolRecomp output
// cpu: gekko

#ifndef RECOMP_GENERATED_H
#define RECOMP_GENERATED_H

#define DOLRECOMP_CPU_GEKKO 1
#define DOLRECOMP_CPU_NAME "gekko"

#include <string.h>
#include <math.h>
#ifndef DOLRECOMP_CPU_HEADER
#define DOLRECOMP_CPU_HEADER "cpu/cpu.h"
#endif
#include DOLRECOMP_CPU_HEADER

#ifndef DOLRECOMP_C_LOOP_CYCLE_BUDGET
#define DOLRECOMP_C_LOOP_CYCLE_BUDGET 256
#endif

/* Cross-chunk calls turn guest recursion into host recursion, and a
   chunk frame is not small. Without a ceiling a deep guest call chain
   overflows the host stack, which is a crash rather than a slow
   emulator. Past the limit the call site falls back to returning to
   the chassis, which is always correct -- ctx->pc already names the
   target, so the chassis simply dispatches it as it did before.
   The counter is plain static, not atomic: the chassis runs the module
   on one CPU thread. */
#ifndef DOLRECOMP_C_MAX_CALL_DEPTH
#define DOLRECOMP_C_MAX_CALL_DEPTH 24
#endif
extern unsigned dolrecomp_call_depth;
static inline int dolrecomp_call_enter(void) {
    if (dolrecomp_call_depth >= (unsigned)DOLRECOMP_C_MAX_CALL_DEPTH)
        return 0;
    dolrecomp_call_depth++;
    return 1;
}
static inline void dolrecomp_call_leave(void) {
    if (dolrecomp_call_depth)
        dolrecomp_call_depth--;
}

static inline u32 dolrecomp_rotl32(u32 value, u32 sh) {
    sh &= 31u;
    return sh ? ((value << sh) | (value >> (32u - sh))) : value;
}

static inline f64 dolrecomp_f32_from_bits(u32 bits) {
    u64 x = bits;
    u64 exp = (x >> 23) & 0xFFu;
    u64 frac = x & 0x007FFFFFu;
    u64 result;
    if (exp > 0 && exp < 255) {
        u64 y = !(exp >> 7);
        u64 z = (y << 61) | (y << 60) | (y << 59);
        result = ((x & 0xC0000000u) << 32) | z |
                 ((x & 0x3FFFFFFFu) << 29);
    } else if (exp == 0 && frac != 0) {
        exp = 1023 - 126;
        do {
            frac <<= 1;
            exp -= 1;
        } while ((frac & 0x00800000u) == 0);
        result = ((x & 0x80000000u) << 32) | (exp << 52) |
                 ((frac & 0x007FFFFFu) << 29);
    } else {
        u64 y = exp >> 7;
        u64 z = (y << 61) | (y << 60) | (y << 59);
        result = ((x & 0xC0000000u) << 32) | z |
                 ((x & 0x3FFFFFFFu) << 29);
    }
    f64 value;
    memcpy(&value, &result, sizeof(value));
    return value;
}

static inline u32 dolrecomp_f32_to_bits(f64 value) {
    u64 bits;
    memcpy(&bits, &value, sizeof(bits));
    u32 exp = (u32)((bits >> 52) & 0x7FFu);
    if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0) {
        return (u32)(((bits >> 32) & 0xC0000000u) |
                     ((bits >> 29) & 0x3FFFFFFFu));
    }
    if (exp >= 874) {
        u32 result =
            (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));
        result >>= 905 - exp;
        result |= (u32)((bits >> 32) & 0x80000000u);
        return result;
    }
    return (u32)(((bits >> 32) & 0xC0000000u) |
                 ((bits >> 29) & 0x3FFFFFFFu));
}

static inline f64 dolrecomp_f64_from_bits(u64 bits) {
    f64 value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static inline u64 dolrecomp_f64_to_bits(f64 value) {
    u64 bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline f64 dolrecomp_ps_from_bits(u32 bits) {
    return dolrecomp_f32_from_bits(bits);
}

static inline u32 dolrecomp_ps_to_bits(f64 value) {
    return dolrecomp_f32_to_bits(value);
}


// Function entry points
void func_80003100(CPUState* ctx);
void func_800056C0(CPUState* ctx);
void func_800096C0(CPUState* ctx);
void func_8000D6C0(CPUState* ctx);
void func_800116C0(CPUState* ctx);
void func_800156C0(CPUState* ctx);
void func_800196C0(CPUState* ctx);
void func_8001D6C0(CPUState* ctx);
void func_800216C0(CPUState* ctx);
void func_800256C0(CPUState* ctx);
void func_800296C0(CPUState* ctx);
void func_8002D6C0(CPUState* ctx);
void func_800316C0(CPUState* ctx);
void func_800356C0(CPUState* ctx);
void func_800396C0(CPUState* ctx);
void func_8003D6C0(CPUState* ctx);
void func_800416C0(CPUState* ctx);
void func_800456C0(CPUState* ctx);
void func_800496C0(CPUState* ctx);
void func_8004D6C0(CPUState* ctx);
void func_800516C0(CPUState* ctx);
void func_800556C0(CPUState* ctx);
void func_800596C0(CPUState* ctx);
void func_8005D6C0(CPUState* ctx);
void func_800616C0(CPUState* ctx);
void func_800656C0(CPUState* ctx);
void func_800696C0(CPUState* ctx);
void func_8006D6C0(CPUState* ctx);
void func_800716C0(CPUState* ctx);
void func_800756C0(CPUState* ctx);
void func_800796C0(CPUState* ctx);
void func_8007D6C0(CPUState* ctx);
void func_800816C0(CPUState* ctx);
void func_800856C0(CPUState* ctx);
void func_800896C0(CPUState* ctx);
void func_8008D6C0(CPUState* ctx);
void func_800916C0(CPUState* ctx);
void func_800956C0(CPUState* ctx);
void func_800996C0(CPUState* ctx);
void func_8009D6C0(CPUState* ctx);
void func_800A16C0(CPUState* ctx);
void func_800A56C0(CPUState* ctx);
void func_800A96C0(CPUState* ctx);
void func_800AD6C0(CPUState* ctx);
void func_800B16C0(CPUState* ctx);
void func_800B56C0(CPUState* ctx);
void func_800B96C0(CPUState* ctx);
void func_800BD6C0(CPUState* ctx);
void func_800C16C0(CPUState* ctx);
void func_800C56C0(CPUState* ctx);
void func_800C96C0(CPUState* ctx);
void func_800CD6C0(CPUState* ctx);
void func_800D16C0(CPUState* ctx);
void func_800D56C0(CPUState* ctx);
void func_800D96C0(CPUState* ctx);
void func_800DD6C0(CPUState* ctx);
void func_800E16C0(CPUState* ctx);
void func_800E56C0(CPUState* ctx);
void func_800E96C0(CPUState* ctx);
void func_800ED6C0(CPUState* ctx);
void func_800F16C0(CPUState* ctx);
void func_800F56C0(CPUState* ctx);
void func_800F96C0(CPUState* ctx);
void func_800FD6C0(CPUState* ctx);
void func_801016C0(CPUState* ctx);
void func_801056C0(CPUState* ctx);
void func_801096C0(CPUState* ctx);
void func_8010D6C0(CPUState* ctx);
void func_801116C0(CPUState* ctx);
void func_801156C0(CPUState* ctx);
void func_801196C0(CPUState* ctx);
void func_8011D6C0(CPUState* ctx);
void func_801216C0(CPUState* ctx);
void func_801256C0(CPUState* ctx);
void func_801296C0(CPUState* ctx);
void func_8012D6C0(CPUState* ctx);
void func_801316C0(CPUState* ctx);
void func_801356C0(CPUState* ctx);
void func_801396C0(CPUState* ctx);
void func_8013D6C0(CPUState* ctx);
void func_801416C0(CPUState* ctx);
void func_801456C0(CPUState* ctx);
void func_801496C0(CPUState* ctx);
void func_8014D6C0(CPUState* ctx);
void func_801516C0(CPUState* ctx);
void func_801556C0(CPUState* ctx);
void func_801596C0(CPUState* ctx);
void func_8015D6C0(CPUState* ctx);
void func_801616C0(CPUState* ctx);
void func_801656C0(CPUState* ctx);
void func_801696C0(CPUState* ctx);
void func_8016D6C0(CPUState* ctx);
void func_801716C0(CPUState* ctx);
void func_801756C0(CPUState* ctx);
void func_801796C0(CPUState* ctx);
void func_8017D6C0(CPUState* ctx);
void func_801816C0(CPUState* ctx);
void func_801856C0(CPUState* ctx);
void func_801896C0(CPUState* ctx);
void func_8018D6C0(CPUState* ctx);
void func_801916C0(CPUState* ctx);
void func_801956C0(CPUState* ctx);
void func_801996C0(CPUState* ctx);
void func_8019D6C0(CPUState* ctx);
void func_801A16C0(CPUState* ctx);
void func_801A56C0(CPUState* ctx);
void func_801A96C0(CPUState* ctx);
void func_801AD6C0(CPUState* ctx);
void func_801B16C0(CPUState* ctx);
void func_801B56C0(CPUState* ctx);
void func_801B96C0(CPUState* ctx);
void func_801BD6C0(CPUState* ctx);
void func_801C16C0(CPUState* ctx);
void func_801C56C0(CPUState* ctx);
void func_801C96C0(CPUState* ctx);
void func_801CD6C0(CPUState* ctx);
void func_801D16C0(CPUState* ctx);
void func_801D56C0(CPUState* ctx);
void func_801D96C0(CPUState* ctx);
void func_801DD6C0(CPUState* ctx);
void func_801E16C0(CPUState* ctx);
void func_801E56C0(CPUState* ctx);
void func_801E96C0(CPUState* ctx);
void func_801ED6C0(CPUState* ctx);
void func_801F16C0(CPUState* ctx);
void func_801F56C0(CPUState* ctx);
void func_801F96C0(CPUState* ctx);
void func_801FD6C0(CPUState* ctx);
void func_802016C0(CPUState* ctx);
void func_802056C0(CPUState* ctx);
void func_802096C0(CPUState* ctx);
void func_8020D6C0(CPUState* ctx);
void func_802116C0(CPUState* ctx);
void func_802156C0(CPUState* ctx);
void func_802196C0(CPUState* ctx);
void func_8021D6C0(CPUState* ctx);
void func_802216C0(CPUState* ctx);
void func_802256C0(CPUState* ctx);
void func_802296C0(CPUState* ctx);
void func_8022D6C0(CPUState* ctx);
void func_802316C0(CPUState* ctx);
void func_802356C0(CPUState* ctx);
void func_802396C0(CPUState* ctx);
void func_8023D6C0(CPUState* ctx);
void func_802416C0(CPUState* ctx);
void func_802456C0(CPUState* ctx);
void func_802496C0(CPUState* ctx);
void func_8024D6C0(CPUState* ctx);
void func_802516C0(CPUState* ctx);
void func_802556C0(CPUState* ctx);
void func_802596C0(CPUState* ctx);
void func_8025D6C0(CPUState* ctx);
void func_802616C0(CPUState* ctx);
void func_802656C0(CPUState* ctx);
void func_802696C0(CPUState* ctx);
void func_8026D6C0(CPUState* ctx);
void func_802716C0(CPUState* ctx);
void func_802756C0(CPUState* ctx);
void func_802796C0(CPUState* ctx);
void func_8027D6C0(CPUState* ctx);
void func_802816C0(CPUState* ctx);
void func_802856C0(CPUState* ctx);
void func_802896C0(CPUState* ctx);
void func_8028D6C0(CPUState* ctx);
void func_802916C0(CPUState* ctx);
void func_802956C0(CPUState* ctx);
void func_802996C0(CPUState* ctx);
void func_8029D6C0(CPUState* ctx);
void func_802A16C0(CPUState* ctx);
void func_802A56C0(CPUState* ctx);
void func_802A96C0(CPUState* ctx);
void func_802AD6C0(CPUState* ctx);
void func_802B16C0(CPUState* ctx);
void func_802B56C0(CPUState* ctx);
void func_802B96C0(CPUState* ctx);
void func_802BD6C0(CPUState* ctx);
void func_802C16C0(CPUState* ctx);
void func_802C56C0(CPUState* ctx);
void func_802C96C0(CPUState* ctx);
void func_802CD6C0(CPUState* ctx);
void func_802D16C0(CPUState* ctx);
void func_802D56C0(CPUState* ctx);

#define DOLRECOMP_ENTRY_POINT 0x80003154u

typedef void (*DolRecompFunction)(CPUState* ctx);

#if defined(__GNUC__) || defined(__clang__)
#define DOLRECOMP_UNUSED __attribute__((unused))
#else
#define DOLRECOMP_UNUSED
#endif

#if defined(DOLRECOMP_ENABLE_REPLACEMENTS)
int dolrecomp_dispatch_replacement(CPUState* ctx, u32 address);
#else
static inline int dolrecomp_dispatch_replacement(CPUState* ctx, u32 address) {
    (void)ctx;
    (void)address;
    return 0;
}
#endif

static inline DolRecompFunction dolrecomp_find_original(u32 address) {
    if (address >= 0x80003100u && address < 0x80005600u && ((address - 0x80003100u) & 3u) == 0u) return func_80003100;
    {
        u32 offset = address - 0x800056C0u;
        if (offset < 0x002D2E60u && (offset & 3u) == 0u) {
            static const DolRecompFunction chunk_functions[] = {
                func_800056C0,
                func_800096C0,
                func_8000D6C0,
                func_800116C0,
                func_800156C0,
                func_800196C0,
                func_8001D6C0,
                func_800216C0,
                func_800256C0,
                func_800296C0,
                func_8002D6C0,
                func_800316C0,
                func_800356C0,
                func_800396C0,
                func_8003D6C0,
                func_800416C0,
                func_800456C0,
                func_800496C0,
                func_8004D6C0,
                func_800516C0,
                func_800556C0,
                func_800596C0,
                func_8005D6C0,
                func_800616C0,
                func_800656C0,
                func_800696C0,
                func_8006D6C0,
                func_800716C0,
                func_800756C0,
                func_800796C0,
                func_8007D6C0,
                func_800816C0,
                func_800856C0,
                func_800896C0,
                func_8008D6C0,
                func_800916C0,
                func_800956C0,
                func_800996C0,
                func_8009D6C0,
                func_800A16C0,
                func_800A56C0,
                func_800A96C0,
                func_800AD6C0,
                func_800B16C0,
                func_800B56C0,
                func_800B96C0,
                func_800BD6C0,
                func_800C16C0,
                func_800C56C0,
                func_800C96C0,
                func_800CD6C0,
                func_800D16C0,
                func_800D56C0,
                func_800D96C0,
                func_800DD6C0,
                func_800E16C0,
                func_800E56C0,
                func_800E96C0,
                func_800ED6C0,
                func_800F16C0,
                func_800F56C0,
                func_800F96C0,
                func_800FD6C0,
                func_801016C0,
                func_801056C0,
                func_801096C0,
                func_8010D6C0,
                func_801116C0,
                func_801156C0,
                func_801196C0,
                func_8011D6C0,
                func_801216C0,
                func_801256C0,
                func_801296C0,
                func_8012D6C0,
                func_801316C0,
                func_801356C0,
                func_801396C0,
                func_8013D6C0,
                func_801416C0,
                func_801456C0,
                func_801496C0,
                func_8014D6C0,
                func_801516C0,
                func_801556C0,
                func_801596C0,
                func_8015D6C0,
                func_801616C0,
                func_801656C0,
                func_801696C0,
                func_8016D6C0,
                func_801716C0,
                func_801756C0,
                func_801796C0,
                func_8017D6C0,
                func_801816C0,
                func_801856C0,
                func_801896C0,
                func_8018D6C0,
                func_801916C0,
                func_801956C0,
                func_801996C0,
                func_8019D6C0,
                func_801A16C0,
                func_801A56C0,
                func_801A96C0,
                func_801AD6C0,
                func_801B16C0,
                func_801B56C0,
                func_801B96C0,
                func_801BD6C0,
                func_801C16C0,
                func_801C56C0,
                func_801C96C0,
                func_801CD6C0,
                func_801D16C0,
                func_801D56C0,
                func_801D96C0,
                func_801DD6C0,
                func_801E16C0,
                func_801E56C0,
                func_801E96C0,
                func_801ED6C0,
                func_801F16C0,
                func_801F56C0,
                func_801F96C0,
                func_801FD6C0,
                func_802016C0,
                func_802056C0,
                func_802096C0,
                func_8020D6C0,
                func_802116C0,
                func_802156C0,
                func_802196C0,
                func_8021D6C0,
                func_802216C0,
                func_802256C0,
                func_802296C0,
                func_8022D6C0,
                func_802316C0,
                func_802356C0,
                func_802396C0,
                func_8023D6C0,
                func_802416C0,
                func_802456C0,
                func_802496C0,
                func_8024D6C0,
                func_802516C0,
                func_802556C0,
                func_802596C0,
                func_8025D6C0,
                func_802616C0,
                func_802656C0,
                func_802696C0,
                func_8026D6C0,
                func_802716C0,
                func_802756C0,
                func_802796C0,
                func_8027D6C0,
                func_802816C0,
                func_802856C0,
                func_802896C0,
                func_8028D6C0,
                func_802916C0,
                func_802956C0,
                func_802996C0,
                func_8029D6C0,
                func_802A16C0,
                func_802A56C0,
                func_802A96C0,
                func_802AD6C0,
                func_802B16C0,
                func_802B56C0,
                func_802B96C0,
                func_802BD6C0,
                func_802C16C0,
                func_802C56C0,
                func_802C96C0,
                func_802CD6C0,
                func_802D16C0,
                func_802D56C0,
            };
            return chunk_functions[offset / 0x00004000u];
        }
    }
    return NULL;
}

static inline int dolrecomp_call_original(CPUState* ctx, u32 address) {
    DolRecompFunction fn = dolrecomp_find_original(address);
    if (!fn) return 0;
    ctx->pc = address;
    fn(ctx);
    return 1;
}

static inline bool dolrecomp_physical_pc_alias(CPUState* ctx, u32 address, u32* alias_out) {
    if (address < ctx->ram_size) {
        *alias_out = address | GC_RAM_BASE;
        return *alias_out != address;
    }
    return false;
}

static inline int dolrecomp_call(CPUState* ctx, u32 address) {
    u32 alias;
    ctx->pc = address;
    if (dolrecomp_dispatch_replacement(ctx, address)) return 1;
    if (ctx->host_call && ppc_host_call(ctx, address)) return 1;
    if (dolrecomp_call_original(ctx, address)) return 1;
    if (dolrecomp_physical_pc_alias(ctx, address, &alias)) {
        ctx->pc = alias;
        if (dolrecomp_dispatch_replacement(ctx, alias)) return 1;
        if (ctx->host_call && ppc_host_call(ctx, alias)) return 1;
        if (dolrecomp_call_original(ctx, alias)) return 1;
    }
    return 0;
}

static inline DOLRECOMP_UNUSED int dolrecomp_run_blocks(CPUState* ctx, u32 max_blocks) {
    u32 blocks = 0;
    while (max_blocks == 0u || blocks < max_blocks) {
        if (!dolrecomp_call(ctx, ctx->pc)) return 0;
        if (ctx->exception) return 0;
        blocks++;
    }
    return 1;
}

#undef DOLRECOMP_UNUSED

#endif /* RECOMP_GENERATED_H */

// end
