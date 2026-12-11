# Everything else is in users/xarc/rules.mk.
CONVERT_TO = liatris
ENCODER_ENABLE = no

ifeq ($(KYRIA_LEFT_R3_REPAIR),yes)
  OPT_DEFS += -DKYRIA_LEFT_R3_REPAIR
  # Name the file after the half, so it can't be mistaken for the normal build.
  ifeq ($(findstring _LEFT,$(TARGET)),)
    override TARGET := $(TARGET)_LEFT_R3_GP12
  endif
endif
