# Everything else is in users/xarc/rules.mk.
CONVERT_TO = liatris
ENCODER_ENABLE = no

ifeq ($(KYRIA_LEFT_R3_REPAIR),yes)
  OPT_DEFS += -DKYRIA_LEFT_R3_REPAIR
endif
