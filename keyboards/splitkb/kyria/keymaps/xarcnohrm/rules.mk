# Make the shared features/layer_lock.c visible to QMK's SRC lookup.
XARCDEV_PATH := $(dir $(lastword $(MAKEFILE_LIST)))../xarcdev
VPATH += $(XARCDEV_PATH)
include $(XARCDEV_PATH)/rules.mk
