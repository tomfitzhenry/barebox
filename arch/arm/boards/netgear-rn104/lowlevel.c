// SPDX-License-Identifier: GPL-2.0-only

/*
 * Copyright (C) 2014  Uwe Kleine-Koenig <uwe@kleine-koenig.org>
 */

#include <common.h>
#include <asm/barebox-arm.h>
#include <mach/mvebu/barebox-arm-head.h>
#include <mach/mvebu/lowlevel.h>

extern char __dtb_armada_370_rn102_bb_start[];
extern char __dtb_armada_370_rn104_bb_start[];

static void __noreturn rn10x_entry(void *fdt)
{
	arm_cpu_lowlevel_init();

	armada_370_xp_barebox_entry(fdt + get_runtime_offset());
}

ENTRY_FUNCTION_MVEBU(start_netgear_rn102, r0, r1, r2)
{
	rn10x_entry(__dtb_armada_370_rn102_bb_start);
}

ENTRY_FUNCTION_MVEBU(start_netgear_rn104, r0, r1, r2)
{
	rn10x_entry(__dtb_armada_370_rn104_bb_start);
}
