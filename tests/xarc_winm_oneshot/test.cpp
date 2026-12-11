#include "test_common.hpp"
extern "C" {
void advance_time(uint32_t ms);
#include "keymap_introspection.h"
}

using testing::_;
enum Position { Thumb, S, I, E, C, O };

class Winm : public TestFixture {
  protected:
    void SetUp() override { advance_time(500); }

    KeymapKey key(Position pos) {
        for (uint8_t l = 0; l < keymap_layer_count(); ++l) {
            add_key(KeymapKey(l, pos, 0, keycode_at_keymap_location_raw(l, 0, pos)));
        }
        return KeymapKey(0, pos, 0, keycode_at_keymap_location_raw(0, 0, pos));
    }

    void ctrl_once(Position pos) {
        TestDriver driver;
        auto thumb = key(Thumb), ctrl = key(pos), c = key(C), o = key(O);
        EXPECT_ANY_REPORT(driver).Times(testing::AnyNumber());
        thumb.press();
        idle_for(10); // No tapping-term wait before pressing the modifier.
        tap_key(ctrl, 20);
        thumb.release();
        idle_for(15);
        EXPECT_EQ(get_mods(), 0);
        EXPECT_EQ(get_oneshot_mods(), MOD_BIT(KC_LCTL));
        VERIFY_AND_CLEAR(driver);

        testing::InSequence seq;
        EXPECT_REPORT(driver, (KC_LCTL, KC_C));
        EXPECT_EMPTY_REPORT(driver);
        EXPECT_REPORT(driver, (KC_O));
        EXPECT_EMPTY_REPORT(driver);
        tap_key(c, 20);
        tap_key(o, 20);
        EXPECT_EQ(get_oneshot_mods(), 0);
        VERIFY_AND_CLEAR(driver);
    }
};
TEST_F(Winm, LeftCtrlC) { ctrl_once(S); }
TEST_F(Winm, RightCtrlC) { ctrl_once(I); }
TEST_F(Winm, OrdinaryHomeRowPressesAreImmediate) {
    TestDriver driver;
    auto e = key(E), i = key(I);
    for (auto *k : {&e, &i}) {
        EXPECT_REPORT(driver, (k->code));
        k->press();
        idle_for(10);
        VERIFY_AND_CLEAR(driver); // Report already sent with switch still down.
        EXPECT_EMPTY_REPORT(driver);
        k->release();
        idle_for(10);
        VERIFY_AND_CLEAR(driver);
    }
}
TEST_F(Winm, LongHoldStillActsAsCtrl) {
    TestDriver driver;
    auto thumb = key(Thumb), ctrl = key(I), o = key(O);
    EXPECT_ANY_REPORT(driver).Times(testing::AnyNumber());
    thumb.press();
    idle_for(10);
    ctrl.press();
    idle_for(250);
    thumb.release();
    idle_for(10);
    EXPECT_EQ(get_mods(), MOD_BIT(KC_LCTL));
    VERIFY_AND_CLEAR(driver);
    EXPECT_REPORT(driver, (KC_LCTL, KC_O));
    o.press();
    idle_for(15);
    VERIFY_AND_CLEAR(driver);
    EXPECT_ANY_REPORT(driver).Times(testing::AnyNumber());
    o.release();
    idle_for(15);
    ctrl.release();
    idle_for(15);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_oneshot_mods(), 0);
}
