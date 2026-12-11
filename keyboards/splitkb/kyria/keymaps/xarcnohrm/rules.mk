# Make the shared features/layer_lock.c visible to QMK's SRC lookup.
XARCDEV_PATH := $(dir $(lastword $(MAKEFILE_LIST)))../xarcdev
VPATH += $(XARCDEV_PATH)
include $(XARCDEV_PATH)/rules.mk

ifeq ($(XARC_WINM_ONESHOT),yes)
    OPT_DEFS += -DXARC_WINM_ONESHOT
endif
ifeq ($(XARC_SHIFT_TAP),yes)
    OPT_DEFS += -DXARC_SHIFT_TAP
endif
