// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 * Copyright (c) 2025-2026 Roman Vivchar <rva333@protonmail.com>
 */

#include <linux/clk-provider.h>
#include <linux/platform_device.h>

#include "clk-mtk.h"
#include "clk-gate.h"

#include <dt-bindings/clock/mediatek,mt6768-imgsys.h>

static const struct mtk_gate_regs img_cg_regs = {
	.set_ofs = 0x4,
	.clr_ofs = 0x8,
	.sta_ofs = 0x0,
};

#define GATE_IMG(_id, _name, _parent, _shift)			\
	GATE_MTK(_id, _name, _parent, &img_cg_regs, _shift,	\
		&mtk_clk_gate_ops_setclr)

static const struct mtk_gate img_clks[] = {
	GATE_IMG(CLK_IMG_LARB2, "img_larb2", "mm_sel", 0),
	GATE_IMG(CLK_IMG_DIP, "img_dip", "mm_sel", 2),
	GATE_IMG(CLK_IMG_FDVT, "img_fdvt", "mm_sel", 3),
	GATE_IMG(CLK_IMG_DPE, "img_dpe", "mm_sel", 4),
	GATE_IMG(CLK_IMG_RSC, "img_rsc", "mm_sel", 5),
};

static const struct mtk_clk_desc img_desc = {
	.clks = img_clks,
	.num_clks = ARRAY_SIZE(img_clks),
};

static const struct of_device_id of_match_clk_mt6768_img[] = {
	{ .compatible = "mediatek,mt6768-imgsys", .data = &img_desc },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, of_match_clk_mt6768_img);

static struct platform_driver clk_mt6768_img_drv = {
	.probe = mtk_clk_simple_probe,
	.remove = mtk_clk_simple_remove,
	.driver = {
		.name = "clk-mt6768-img",
		.of_match_table = of_match_clk_mt6768_img,
	},
};
module_platform_driver(clk_mt6768_img_drv);

MODULE_DESCRIPTION("MediaTek MT6768 imgsys clocks driver");
MODULE_LICENSE("GPL");
