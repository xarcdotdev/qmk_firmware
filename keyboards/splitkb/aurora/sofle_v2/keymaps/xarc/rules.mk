# Everything else is in users/xarc/rules.mk.
CONVERT_TO = liatris
ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes
RGB_MATRIX_ENABLE = yes

ifeq ($(SOFLE_RIGHT_R1_R2_REPAIR),yes)
  OPT_DEFS += -DSOFLE_RIGHT_R1_R2_REPAIR
  # Name the file after the half, so it can't be mistaken for the normal build.
  ifeq ($(findstring _RIGHT,$(TARGET)),)
    override TARGET := $(TARGET)_RIGHT_R1_GP12_R2_GP13
  endif
endif
