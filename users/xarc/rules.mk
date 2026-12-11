# Shared by all my keyboards. QMK reads this after the keymap's own rules.mk, so anything
# set here wins: settings that differ per keyboard (CONVERT_TO, encoders, LEDs) go there.

# =============================================================================
# Build Options
# =============================================================================
XARC_WINM_ONESHOT ?= yes
ifeq ($(XARC_WINM_ONESHOT),yes)
  OPT_DEFS += -DXARC_WINM_ONESHOT
endif
ifeq ($(XARC_SHIFT_TAP),yes)
  OPT_DEFS += -DXARC_SHIFT_TAP
endif

EXTRAFLAGS += -flto
LTO_ENABLE = yes

# =============================================================================
# Core Features - Enabled
# =============================================================================
CAPS_WORD_ENABLE = yes
COMBO_ENABLE = yes
DEFERRED_EXEC_ENABLE = yes
EXTRAKEY_ENABLE = yes       # Audio control and System control
KEY_LOCK_ENABLE = yes
MOUSEKEY_ENABLE = yes       # Mouse keys
TAP_DANCE_ENABLE = yes

# =============================================================================
# Core Features - Disabled
# =============================================================================
BLUETOOTH_ENABLE = no
COMMAND_ENABLE = no
CONSOLE_ENABLE = no
DYNAMIC_MACRO_ENABLE = no
LEADER_ENABLE = yes

# =============================================================================
# Display & Lighting - Disabled
# =============================================================================
LED_UPDATE_USER_ENABLE = no
OLED_ENABLE = no
RGBLIGHT_ENABLE = no        # RGB underglow
WPM_ENABLE = no

# =============================================================================
# Custom Features
# =============================================================================
SRC += features/layer_lock.c
