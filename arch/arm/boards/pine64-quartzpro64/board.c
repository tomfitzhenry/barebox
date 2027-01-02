// SPDX-License-Identifier: GPL-2.0-only
#include <bootsource.h>
#include <common.h>
#include <deep-probe.h>
#include <init.h>
#include <mach/rockchip/bbu.h>

static int quartzpro64_probe(struct device *dev)
{
	enum bootsource bootsource = bootsource_get();
	int instance = bootsource_get_instance();
	int bbu_flags_emmc = 0;
	int bbu_flags_sd = 0;

	if (bootsource == BOOTSOURCE_MMC && instance == 1) {
		of_device_enable_path("/chosen/environment-sd");
		bbu_flags_sd |= BBU_HANDLER_FLAG_DEFAULT;
	} else {
		of_device_enable_path("/chosen/environment-emmc");
		bbu_flags_emmc |= BBU_HANDLER_FLAG_DEFAULT;
	}

	rockchip_bbu_mmc_register("emmc", bbu_flags_emmc, "/dev/mmc0");
	rockchip_bbu_mmc_register("sd", bbu_flags_sd, "/dev/mmc1");

	return 0;
}

static const struct of_device_id quartzpro64_of_match[] = {
	{ .compatible = "pine64,quartzpro64" },
	{ /* sentinel */ },
};

static struct driver quartzpro64_board_driver = {
	.name = "board-quartzpro64",
	.probe = quartzpro64_probe,
	.of_compatible = quartzpro64_of_match,
};
coredevice_platform_driver(quartzpro64_board_driver);

BAREBOX_DEEP_PROBE_ENABLE(quartzpro64_of_match);
