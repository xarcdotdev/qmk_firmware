XARC_WINM_ONESHOT ?= yes
include $(dir $(lastword $(MAKEFILE_LIST)))../../../../kyria/keymaps/xarcnohrm/rules.mk

# Sofle hardware, switched off in the Kyria's rules.
ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes
RGB_MATRIX_ENABLE = yes
