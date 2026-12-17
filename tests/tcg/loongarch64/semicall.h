/* SPDX-License-Identifier: GPL-2.0-or-later */

static inline uintptr_t __semi_call(uintptr_t op, uintptr_t arg)
{
    register uintptr_t a0 asm("$a0") = op;
    register uintptr_t a1 asm("$a1") = arg;

    asm volatile("dbcl 0xab" : "+r" (a0) : "r" (a1) : "memory");
    return a0;
}
