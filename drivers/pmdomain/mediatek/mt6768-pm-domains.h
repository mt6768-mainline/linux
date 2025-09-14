/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef __SOC_MEDIATEK_MT6768_PM_DOMAINS_H
#define __SOC_MEDIATEK_MT6768_PM_DOMAINS_H

#include <dt-bindings/power/mediatek,mt6768-power-controller.h>
#include <linux/soc/mediatek/infracfg.h>
#include "mtk-pm-domains.h"

/* Bus protection masks */
#define MT6768_TOP_AXI_PROT_EN_MD1_STEP1	BIT(7)
#define MT6768_TOP_AXI_PROT_EN_MD1_STEP2	(BIT(3) | BIT(4))
#define MT6768_TOP_AXI_PROT_EN_1_MD1_STEP2	BIT(6)

#define MT6768_TOP_AXI_PROT_EN_CONN_STEP1	BIT(13)
#define MT6768_TOP_AXI_PROT_EN_1_CONN_STEP1	BIT(18)
#define MT6768_TOP_AXI_PROT_EN_CONN_STEP2	(BIT(14) | BIT(16))

#define MT6768_TOP_AXI_PROT_EN_1_MM_STEP1	(BIT(19) | BIT(20) | BIT(30) | BIT(31))
#define MT6768_TOP_AXI_PROT_EN_1_MM_STEP2	(BIT(16) | BIT(17))
#define MT6768_TOP_AXI_PROT_EN_MM_STEP3		(BIT(10) | BIT(11))
#define MT6768_TOP_AXI_PROT_EN_MM_STEP4		(BIT(1) | BIT(2))

#define MT6768_TOP_AXI_PROT_EN_MFG_STEP1	BIT(25)
#define MT6768_TOP_AXI_PROT_EN_MFG_STEP2	(BIT(21) | BIT(22))

#define MT6768_TOP_AXI_PROT_EN_1_ISP_STEP1	BIT(20)
#define MT6768_SMI_COMMON_CLAMP_ISP		BIT(2)

#define MT6768_TOP_AXI_PROT_EN_1_CAM_STEP1	(BIT(19) | BIT(21))
#define MT6768_TOP_AXI_PROT_EN_CAM_STEP2	BIT(20)
#define MT6768_SMI_COMMON_CLAMP_CAM		BIT(3)

#define MT6768_TOP_AXI_PROT_EN_1_VENC_STEP1	BIT(31)
#define MT6768_SMI_COMMON_CLAMP_VENC		BIT(4)

#define MT6768_TOP_AXI_PROT_EN_1_VDEC_STEP1	BIT(30)
#define MT6768_SMI_COMMON_CLAMP_VDEC		BIT(1)

static enum scpsys_bus_prot_block scpsys_bus_prot_blocks_mt6768[] = {
	BUS_PROT_BLOCK_INFRA, BUS_PROT_BLOCK_SMI
};

static const struct scpsys_domain_data scpsys_domain_data_mt6768[] = {
	[MT6768_POWER_DOMAIN_MD1] = {
		.name = "md1",
		.sta_mask = PWR_STATUS_MD1,
		.ctl_offs = 0x320,
		.ext_buck_iso_offs = 0x398,
		.ext_buck_iso_mask = BIT(0),
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = 0,
		.sram_pdn_ack_bits = 0,
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_MD1_STEP1,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_MD1_STEP2,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_MD1_STEP2,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
		},
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF | MTK_SCPD_EXT_BUCK_ISO,
	},
	[MT6768_POWER_DOMAIN_CONN] = {
		.name = "conn",
		.sta_mask = PWR_STATUS_CONN,
		.ctl_offs = 0x32c,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = 0,
		.sram_pdn_ack_bits = 0,
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_CONN_STEP1,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_CONN_STEP1,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_CONN_STEP2,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
		},
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_MM] = {
		.name = "mm",
		.sta_mask = BIT(5),
		.ctl_offs = 0x30c,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_MM_STEP1,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_MM_STEP2,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_MM_STEP3,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_MM_STEP4,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
		},
	},
	[MT6768_POWER_DOMAIN_ISP] = {
		.name = "isp",
		.sta_mask = BIT(6),
		.ctl_offs = 0x308,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_ISP_STEP1,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR(SMI, MT6768_SMI_COMMON_CLAMP_ISP,
				    MT8183_SMI_COMMON_CLAMP_EN_SET,
				    MT8183_SMI_COMMON_CLAMP_EN_CLR,
				    MT8183_SMI_COMMON_CLAMP_EN),
		},
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_CAM] = {
		.name = "cam",
		.sta_mask = BIT(7),
		.ctl_offs = 0x344,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = GENMASK(9, 8),
		.sram_pdn_ack_bits = GENMASK(13, 12),
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_CAM_STEP1,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_CAM_STEP2,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
			BUS_PROT_WR(SMI, MT6768_SMI_COMMON_CLAMP_CAM,
				    MT8183_SMI_COMMON_CLAMP_EN_SET,
				    MT8183_SMI_COMMON_CLAMP_EN_CLR,
				    MT8183_SMI_COMMON_CLAMP_EN),
		},
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_VDEC] = {
		.name = "vdec",
		.sta_mask = BIT(8),
		.ctl_offs = 0x370,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_VDEC_STEP1,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR(SMI, MT6768_SMI_COMMON_CLAMP_VDEC,
				    MT8183_SMI_COMMON_CLAMP_EN_SET,
				    MT8183_SMI_COMMON_CLAMP_EN_CLR,
				    MT8183_SMI_COMMON_CLAMP_EN),
		},
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_VENC] = {
		.name = "venc",
		.sta_mask = BIT(9),
		.ctl_offs = 0x304,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_1_VENC_STEP1,
					MT8183_TOP_AXI_PROT_EN_1_SET,
					MT8183_TOP_AXI_PROT_EN_1_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1_1),
			BUS_PROT_WR(SMI, MT6768_SMI_COMMON_CLAMP_VENC,
				    MT8183_SMI_COMMON_CLAMP_EN_SET,
				    MT8183_SMI_COMMON_CLAMP_EN_CLR,
				    MT8183_SMI_COMMON_CLAMP_EN),
		},
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_MFG] = {
		.name = "mfg",
		.sta_mask = BIT(11),
		.ctl_offs = 0x338,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.bp_cfg = {
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_MFG_STEP1,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
			BUS_PROT_WR_IGN(INFRA, MT6768_TOP_AXI_PROT_EN_MFG_STEP2,
					MT8183_TOP_AXI_PROT_EN_SET,
					MT8183_TOP_AXI_PROT_EN_CLR,
					MT8183_TOP_AXI_PROT_EN_STA1),
		},
		.caps = MTK_SCPD_DOMAIN_SUPPLY | MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_MFG_CORE0] = {
		.name = "mfg_core0",
		.sta_mask = BIT(12),
		.ctl_offs = 0x34c,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_MFG_CORE1] = {
		.name = "mfg_core1",
		.sta_mask = BIT(13),
		.ctl_offs = 0x310,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = BIT(8),
		.sram_pdn_ack_bits = BIT(12),
		.caps = MTK_SCPD_KEEP_DEFAULT_OFF,
	},
	[MT6768_POWER_DOMAIN_MFG_ASYNC] = {
		.name = "mfg_async",
		.sta_mask = BIT(14),
		.ctl_offs = 0x334,
		.pwr_sta_offs = 0x180,
		.pwr_sta2nd_offs = 0x184,
		.sram_pdn_bits = 0,
		.sram_pdn_ack_bits = 0,
		.caps = MTK_SCPD_DOMAIN_SUPPLY | MTK_SCPD_KEEP_DEFAULT_OFF,
	},
};

static const struct scpsys_soc_data mt6768_scpsys_data = {
	.domains_data = scpsys_domain_data_mt6768,
	.num_domains = ARRAY_SIZE(scpsys_domain_data_mt6768),
	.bus_prot_blocks = scpsys_bus_prot_blocks_mt6768,
	.num_bus_prot_blocks = ARRAY_SIZE(scpsys_bus_prot_blocks_mt6768),
};

#endif /* __SOC_MEDIATEK_MT6768_PM_DOMAINS_H */
