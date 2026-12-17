/*
 * Target-specific parts of semihosting/arm-compat-semi.c.
 *
 * Copyright (c) 2024 Jiaxun Yang <jiaxun.yang@flygoat.com>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "qemu/osdep.h"
#include "cpu.h"
#include "internals.h"
#include "semihosting/common-semi.h"

static bool loongarch_semi_is_64bit(const CPUState *cs)
{
    return !is_va32(&LOONGARCH_CPU(cs)->env);
}

static uint64_t semi_gpr(const CPUState *cs, unsigned reg)
{
    const CPULoongArchState *env = cpu_env(cs);
    uint64_t val = env->gpr[reg];

    /* VA32 memory accesses use the low 32 bits of a GPR. */
    return loongarch_semi_is_64bit(cs) ? val : (uint32_t)val;
}

static uint64_t loongarch_semi_arg(const CPUState *cs, int argno)
{
    return semi_gpr(cs, 4 + argno);
}

static void loongarch_semi_set_ret(CPUState *cs, uint64_t ret)
{
    CPULoongArchState *env = cpu_env(cs);

    /* Match the sign extension of a guest word result in TCG. */
    env->gpr[4] = is_va32(env) ? (uint64_t)(int32_t)ret : ret;
}

static void loongarch_semi_set_err(CPUState *cs, int err)
{
}

static uint64_t loongarch_semi_stack_bottom(const CPUState *cs)
{
    return semi_gpr(cs, 3);
}

static bool loongarch_semi_has_synccache(const CPUState *cs)
{
    return true;
}

const SemihostingCPUOps loongarch_semihosting_ops = {
    .arg = loongarch_semi_arg,
    .set_ret = loongarch_semi_set_ret,
    .set_err = loongarch_semi_set_err,
    .is_64bit = loongarch_semi_is_64bit,
    .sys_exit_is_extended = loongarch_semi_is_64bit,
    .stack_bottom = loongarch_semi_stack_bottom,
    .has_synccache = loongarch_semi_has_synccache,
};
