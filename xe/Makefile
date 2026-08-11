# $FreeBSD$
.include "../kconfig.mk"

SRCDIR=	${.CURDIR:H}/drivers/gpu/drm/xe
I915_SRCDIR= ${.CURDIR:H}/drivers/gpu/drm/i915

.PATH:	${SRCDIR} \
	${SRCDIR}/display \
	${SRCDIR}/generated \
	${I915_SRCDIR} \
	${I915_SRCDIR}/display \
	${I915_SRCDIR}/soc

KMOD=	xe

EXPORT_SYMS=	YES

all:	xe_wa_oob.c \
	xe_device_wa_oob.c

xe_gen_wa_oob:	${SRCDIR}/xe_gen_wa_oob.c
	cc -o xe_gen_wa_oob \
		-include stdlib.h \
		-Dprogram_invocation_short_name=getprogname\(\) \
		${SRCDIR}/xe_gen_wa_oob.c

xe_wa_oob.c:	xe_wa_oob.h

xe_wa_oob.h:	xe_wa_oob.rules	xe_gen_wa_oob
	mkdir -p ${SRCDIR}/generated
	./xe_gen_wa_oob ${SRCDIR}/xe_wa_oob.rules ${SRCDIR}/generated/xe_wa_oob.c ${SRCDIR}/generated/xe_wa_oob.h

xe_device_wa_oob.c:	xe_device_wa_oob.h

xe_device_wa_oob.h:	xe_device_wa_oob.rules xe_gen_wa_oob
	mkdir -p ${SRCDIR}/generated
	./xe_gen_wa_oob ${SRCDIR}/xe_device_wa_oob.rules ${SRCDIR}/generated/xe_device_wa_oob.c ${SRCDIR}/generated/xe_device_wa_oob.h

# xe
SRCS=	xe_amc.c \
	xe_bb.c \
	xe_bo.c \
	xe_bo_evict.c \
	xe_dep_scheduler.c \
	xe_devcoredump.c \
	xe_device.c \
	xe_device_sysfs.c \
	xe_dma_buf.c \
	xe_drm_client.c \
	xe_drm_ras.c \
	xe_eu_stall.c \
	xe_exec.c \
	xe_exec_queue.c \
	xe_execlist.c \
	xe_force_wake.c \
	xe_ggtt.c \
	xe_gpu_scheduler.c \
	xe_gsc.c \
	xe_gsc_proxy.c \
	xe_gsc_submit.c \
	xe_gt.c \
	xe_gt_ccs_mode.c \
	xe_gt_clock.c \
	xe_gt_freq.c \
	xe_gt_idle.c \
	xe_gt_mcr.c \
	xe_gt_sriov_vf.c \
	xe_gt_stats.c \
	xe_gt_sysfs.c \
	xe_gt_throttle.c \
	xe_gt_topology.c \
	xe_guc.c \
	xe_guc_ads.c \
	xe_guc_buf.c \
	xe_guc_capture.c \
	xe_guc_ct.c \
	xe_guc_db_mgr.c \
	xe_guc_engine_activity.c \
	xe_guc_hwconfig.c \
	xe_guc_id_mgr.c \
	xe_guc_klv_helpers.c \
	xe_guc_log.c \
	xe_guc_pagefault.c \
	xe_guc_pc.c \
	xe_guc_rc.c \
	xe_guc_relay.c \
	xe_guc_submit.c \
	xe_guc_tlb_inval.c \
	xe_heci_gsc.c \
	xe_huc.c \
	xe_hw_engine.c \
	xe_hw_engine_group.c \
	xe_hw_engine_class_sysfs.c \
	xe_hw_error.c \
	xe_hw_fence.c \
	xe_irq.c \
	xe_late_bind_fw.c \
	xe_lrc.c \
	xe_memirq.c \
	xe_mem_pool.c \
	xe_migrate.c \
	xe_mmio.c \
	xe_mmio_gem.c \
	xe_mocs.c \
	xe_module.c \
	xe_nvm.c \
	xe_oa.c \
	xe_observation.c \
	xe_pagefault.c \
	xe_page_reclaim.c \
	xe_pat.c \
	xe_pci.c \
	xe_pci_error.c \
	xe_pci_rebar.c \
	xe_pcode.c \
	xe_pm.c \
	xe_preempt_fence.c \
	xe_pt.c \
	xe_pxp.c \
	xe_pxp_submit.c \
	xe_psmi.c \
	xe_query.c \
	xe_range_fence.c \
	xe_ras.c \
	xe_reg_sr.c \
	xe_reg_whitelist.c \
	xe_ring_ops.c \
	xe_rtp.c \
	xe_sa.c \
	xe_sched_job.c \
	xe_shrinker.c \
	xe_soc_remapper.c \
	xe_sriov.c \
	xe_sriov_vf.c \
	xe_sriov_vf_ccs.c \
	xe_step.c \
	xe_stolen.c \
	xe_survivability_mode.c \
	xe_sync.c \
	xe_sysctrl.c \
	xe_sysctrl_event.c \
	xe_sysctrl_mailbox.c \
	xe_tile.c \
	xe_tile_sriov_vf.c \
	xe_tile_sysfs.c \
	xe_tlb_inval.c \
	xe_tlb_inval_job.c \
	xe_ttm_stolen_mgr.c \
	xe_ttm_sys_mgr.c \
	xe_ttm_vram_mgr.c \
	xe_tuning.c \
	xe_uc.c \
	xe_uc_fw.c \
	xe_validation.c \
	xe_vm.c \
	xe_vm_madvise.c \
	xe_vram.c \
	xe_vram_freq.c \
	xe_vsec.c \
	xe_wa.c \
	xe_wait_user_fence.c \
	xe_wopcm.c

# xe/display
SRCS+=	xe_display.c \
	xe_display_bo.c \
	xe_display_pcode.c \
	xe_display_rpm.c \
	xe_display_wa.c \
	xe_dsb_buffer.c \
	xe_fb_pin.c \
	xe_frontbuffer.c \
	xe_hdcp_gsc.c \
	xe_initial_plane.c \
	xe_panic.c \
	xe_tdf.c

# GPL-2.0
SRCS+=	xe_pt_walk.c

.if !empty(KCONFIG:MCONFIGFS_FS)
SRCS+=	xe_configfs.c
.endif

.if !empty(KCONFIG:MHWMON)
SRCS+=  xe_hwmon.c
.endif

.if !empty(KCONFIG:MGPUSVM)
SRCS+=	xe_svm.c \
	xe_userptr.c
.endif

.if !empty(KCONFIG:MPCI_IOV)
SRCS+=	xe_gt_sriov_pf.c \
	xe_gt_sriov_pf_config.c \
	xe_gt_sriov_pf_control.c \
	xe_gt_sriov_pf_migration.c \
	xe_gt_sriov_pf_monitor.c \
	xe_gt_sriov_pf_policy.c \
	xe_gt_sriov_pf_service.c \
	xe_lmtt.c \
	xe_lmtt_2l.c \
	xe_lmtt_ml.c \
	xe_mert.c \
	xe_pci_sriov.c \
	xe_sriov_packet.c \
	xe_sriov_pf.c \
	xe_sriov_pf_control.c \
	xe_sriov_pf_migration.c \
	xe_sriov_pf_provision.c \
	xe_sriov_pf_service.c \
	xe_sriov_pf_sysfs.c \
	xe_tile_sriov_pf_debugfs.c

.if !empty(KCONFIG:MXE_VFIO_PCI)
SRCS+=	xe_sriov_vfio.c
.endif

.if !empty(KCONFIG:MDEBUG_FS)
SRCS+=	xe_gt_sriov_pf_debugfs.c \
	xe_sriov_pf_debugfs.c
.endif

.endif

.if !empty(KCONFIG:MDEBUG_FS)
SRCS+=	xe_debugfs.c \
	xe_gt_debugfs.c \
	xe_gt_sriov_vf_debugfs.c \
	xe_gsc_debugfs.c \
	xe_guc_debugfs.c \
	xe_huc_debugfs.c \
	xe_pxp_debugfs.c \
	xe_tile_debugfs.c \
	xe_uc_debugfs.c
.endif

.if !empty(KCONFIG:MCONFIG_I2C)
SRCS+=	xe_i2c.c
.endif

# i915
SRCS+=	intel_freebsd.c

# i915/display
SRCS+=	icl_dsi.c \
	intel_acpi.c \
	intel_alpm.c \
	intel_atomic.c \
	intel_audio.c \
	intel_backlight.c \
	intel_bios.c \
	intel_bo.c \
	intel_bw.c \
	intel_casf.c \
	intel_cdclk.c \
	intel_cmtg.c \
	intel_color.c \
	intel_colorop.c \
	intel_color_pipeline.c \
	intel_combo_phy.c \
	intel_connector.c \
	intel_crtc.c \
	intel_crtc_state_dump.c \
	intel_cursor.c \
	intel_cx0_phy.c \
	intel_dbuf_bw.c \
	intel_ddi.c \
	intel_ddi_buf_trans.c \
	intel_de.c \
	intel_display.c \
	intel_display_conversion.c \
	intel_display_debugfs.c \
	intel_display_debugfs_params.c \
	intel_display_device.c \
	intel_display_driver.c \
	intel_display_irq.c \
	intel_display_params.c \
	intel_display_power.c \
	intel_display_power_map.c \
	intel_display_power_well.c \
	intel_display_reset.c \
	intel_display_rpm.c \
	intel_display_rps.c \
	intel_display_utils.c \
	intel_display_wa.c \
	intel_dkl_phy.c \
	intel_dmc.c \
	intel_dmc_wl.c \
	intel_dp.c \
	intel_dp_aux.c \
	intel_dp_aux_backlight.c \
	intel_dp_hdcp.c \
	intel_dp_link_caps.c \
	intel_dp_link_training.c \
	intel_dp_mst.c \
	intel_dp_test.c \
	intel_dpll.c \
	intel_dpll_mgr.c \
	intel_dpt.c \
	intel_dram.c \
	intel_drrs.c \
	intel_dsb.c \
	intel_dsi.c \
	intel_dsi_dcs_backlight.c \
	intel_dsi_vbt.c \
	intel_encoder.c \
	intel_fb.c \
	intel_fbc.c \
	intel_fbdev.c \
	intel_fdi.c \
	intel_fifo_underrun.c \
	intel_flipq.c \
	intel_frontbuffer.c \
	intel_global_state.c \
	intel_gmbus.c \
	intel_hdcp.c \
	intel_hdcp_gsc_message.c \
	intel_hdmi.c \
	intel_hotplug.c \
	intel_hotplug_irq.c \
	intel_hti.c \
	intel_initial_plane.c \
	intel_link_bw.c \
	intel_lspcon.c \
	intel_lt_phy.c \
	intel_mchbar.c \
	intel_modeset_lock.c \
	intel_modeset_setup.c \
	intel_modeset_verify.c \
	intel_opregion.c \
	intel_overlay.c \
	intel_plane.c \
	intel_panel.c \
	intel_parent.c \
	intel_pfit.c \
	intel_pipe_crc.c \
	intel_pmdemand.c \
	intel_pps.c \
	intel_psr.c \
	intel_qp_tables.c \
	intel_quirks.c \
	intel_snps_hdmi_pll.c \
	intel_snps_phy.c \
	intel_tc.c \
	intel_vblank.c \
	intel_vdsc.c \
	intel_vga.c \
	intel_vrr.c \
	intel_wm.c \
	skl_prefill.c \
	skl_scaler.c \
	skl_universal_plane.c \
	skl_watermark.c \
	vlv_sideband.c

# i915/soc
SRCS+=	intel_pch.c \
	intel_rom.c

SRCS    +=                      \
	${LINUXKPI_GENSRCS}	\
        opt_acpi.h              \
        opt_drm.h               \
        opt_syscons.h           \
        acpi_if.h               \
        bus_if.h                \
        fb_if.h                 \
        device_if.h             \
        pci_if.h                \
        pci_iov_if.h            \
        vnode_if.h

CLEANFILES+= ${KMOD}.ko.full ${KMOD}.ko.debug

.include <bsd.kmod.mk>

# These Makefiles are included after <bsd.kmod.mk> because they expand
# variables defined by it.
.include "../linuxkpi_version.mk"
.include "../compiler_flags.mk"

CFLAGS+= -I${.CURDIR:H}/linuxkpi/bsd/include
CFLAGS+= -I${SYSDIR}/compat/linuxkpi/common/include
CFLAGS+= -I${SYSDIR}/compat/linuxkpi/dummy/include

CFLAGS+= -I${.CURDIR:H}/include
CFLAGS+= -I${.CURDIR:H}/include/drm
CFLAGS+= -I${.CURDIR:H}/include/uapi
CFLAGS+= -I${SRCDIR:H:H}
CFLAGS+= -I${SRCDIR}
CFLAGS+= -I${SRCDIR}/display
CFLAGS+= -I${SRCDIR}/compat-i915-headers
CFLAGS+= -I${.CURDIR:H}/drivers/gpu/drm/i915
CFLAGS+= -I${.CURDIR:H}/drivers/gpu/drm/i915/display

CFLAGS+= '-DKBUILD_MODNAME="${KMOD}"'
CFLAGS+= '-DLINUXKPI_PARAM_PREFIX=xe_' -DDRM_SYSCTL_PARAM_PREFIX=_${KMOD}
CFLAGS+= ${KCONFIG:C/(.*)/-DCONFIG_\1/}
CFLAGS+= -DXE

.if defined(WITH_GSC_PROXY)
CFLAGS+= -DCONFIG_INTEL_MEI_GSC_PROXY
.endif

# Re-instate -Wno-cast-qual for all files
# Reason: More or less all files need it due to use of test_bit() macro
# error: cast from 'const unsigned long *' to 'volatile unsigned long *'
CWARNFLAGS += -Wno-pointer-arith -Wno-cast-qual -Wno-format

CWARNFLAGS.xe_dsb_buffer.c=		-Wno-uninitialized
CWARNFLAGS.xe_fb_pin.c=			-Wno-uninitialized
CWARNFLAGS.xe_ggtt.c=			-Wno-uninitialized
CWARNFLAGS.xe_gt_sriov_pf_config.c=	-Wno-integer-overflow
CWARNFLAGS.xe_gt_topology.c=		-Wno-incompatible-pointer-types-discards-qualifiers
CWARNFLAGS.xe_guc.c=			-Wno-uninitialized
CWARNFLAGS.xe_oa.c=			-Wno-uninitialized
CWARNFLAGS.xe_pci.c=			-Wno-initializer-overrides
CWARNFLAGS.xe_pt.c=			-Wno-unused-but-set-variable
CWARNFLAGS.xe_query.c=			-Wno-incompatible-function-pointer-types
CWARNFLAGS.xe_reg_whitelist.c=		-Wno-unused-but-set-variable
CWARNFLAGS.xe_sched_job.c=		-Wno-unused-variable
CWARNFLAGS.xe_shrinker.c=		-Wno-unused-variable
CWARNFLAGS.xe_step.c=			-Wno-initializer-overrides
CWARNFLAGS.xe_survivability_mode.c=	-Wno-unused-but-set-variable
CWARNFLAGS.xe_ttm_vram_mgr.c=		-Wno-integer-overflow
CWARNFLAGS.xe_vm.c=			-Wno-unused-but-set-variable
CWARNFLAGS.xe_wa.c=			-Wno-initializer-overrides
CWARNFLAGS.intel_display_device.c=	-Wno-initializer-overrides -Wno-incompatible-pointer-types-discards-qualifiers
CWARNFLAGS.intel_dp.c=          -Wno-unused-variable -Wno-sometimes-uninitialized -Wno-constant-logical-operand -Wno-incompatible-function-pointer-types
CWARNFLAGS.intel_display_rpm.c=		-Wno-incompatible-pointer-types
CWARNFLAGS.intel_dpll_mgr.c=		-Wno-compare-distinct-pointer-types
CWARNFLAGS.intel_fbc.c=			-Wno-uninitialized
CWARNFLAGS.intel_fbdev.c=		-Wno-initializer-overrides
CWARNFLAGS.intel_hdmi.c=		-Wno-unused-variable
CWARNFLAGS.skl_scaler.c=		-Wno-uninitialized
