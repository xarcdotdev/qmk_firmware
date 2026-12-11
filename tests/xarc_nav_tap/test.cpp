#include <algorithm>
#include "test_common.hpp"
extern "C" {
void advance_time(uint32_t ms);
#include "keymap_introspection.h"
#include "caps_word.h"
}
using testing::_;

#ifndef NAV_KEYS // tests/xarc_sofle_nav_tap runs this file with its own
#    define NAV_KEYS e = key(0, 0), o = key(0, 1), d = key(1, 3), n = key(1, 4), s = key(1, 5), r = key(1, 6), space = key(3, 1), winm = key(3, 2)
#endif

class Nav : public TestFixture {
  protected:
    TestDriver        driver;
    std::string       log; // Every modifier change and key, e.g. "S+ S+v S- "
    report_keyboard_t last = {};

    void SetUp() override {
        advance_time(500);
        EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([this](report_keyboard_t &r) {
            std::string m;
            if (r.mods & MOD_BIT(KC_LCTL)) m += 'C';
            if (r.mods & MOD_BIT(KC_LSFT)) m += 'S';
            if (r.mods & MOD_BIT(KC_LALT)) m += 'A';
            if (r.mods & MOD_BIT(KC_LGUI)) m += 'G';
            if (!m.empty()) m += '-';
            bool key = false;
            for (uint8_t code : r.keys) {
                if (code == KC_NO || std::find(std::begin(last.keys), std::end(last.keys), code) != std::end(last.keys)) continue;
                log += m + (code == KC_SPC ? '_' : code == KC_DOWN ? 'v' : code == KC_PGUP ? '^' : char('a' + code - KC_A)) + ' ';
                key = true;
            }
            if (!key && (r.mods & ~last.mods)) bare = true;
            last = r;
        });
    }
    bool      bare = false; // A modifier went down on its own.
    KeymapKey key(int row, int col) {
        for (uint8_t l = 0; l < keymap_layer_count(); ++l) add_key(KeymapKey(l, col, row, keycode_at_keymap_location_raw(l, row, col)));
        return KeymapKey(0, col, row, keycode_at_keymap_location_raw(0, row, col));
    }
    KeymapKey NAV_KEYS;

    void down(KeymapKey &k, unsigned ms) { k.press(); idle_for(ms); }
    void up(KeymapKey &k, unsigned ms) { k.release(); idle_for(ms); }
    void expect(const char *want) {
        idle_for(300);
        EXPECT_EQ(log, want);
        EXPECT_EQ(get_mods() | get_weak_mods() | get_oneshot_mods(), 0);
        EXPECT_EQ(layer_state, 0);
        log.clear();
        bare = false;
    }
};

TEST_F(Nav, QuickTapTypesBothInOrder) {
    std::pair<KeymapKey *, const char *> letters[] = {{&r, "r"}, {&s, "s"}, {&n, "n"}, {&d, "d"}};
    for (auto &[k, name] : letters) {
        for (unsigned gap : {1u, 15u, 30u, 45u}) {
            for (unsigned hold : {5u, 30u, 70u, 110u}) {
                for (bool space_first : {true, false}) {
                    for (bool space_up_first : {true, false}) {
                        SCOPED_TRACE(testing::Message() << name << " gap " << gap << " hold " << hold << " space first " << space_first << " space up first " << space_up_first);
                        down(space_first ? space : *k, gap);
                        down(space_first ? *k : space, hold);
                        up(space_up_first ? space : *k, 25);
                        up(space_up_first ? *k : space, 40);
                        tap_key(o, 40);
                        idle_for(60);
                        EXPECT_FALSE(bare) << "stray modifier tap";
                        std::string want = space_first ? std::string("_ ") + name + " o " : std::string(name) + " _ o ";
                        expect(want.c_str());
                    }
                }
            }
        }
    }
}
TEST_F(Nav, HeldThenArrow) {
    for (unsigned wait : {30u, 80u, 250u}) { // Pressing the arrow early must work too.
        down(space, 10);
        down(n, wait);
        tap_key(e, 30);
        idle_for(20);
        tap_key(e, 30);
        idle_for(20);
        up(n, 20);
        tap_key(e, 30); // N is up, Space still held: plain arrow.
        idle_for(20);
        up(space, 60);
        expect("S-v S-v v ");
    }
}
TEST_F(Nav, TwoModifiers) {
    down(s, 10);
    down(n, 10);
    down(space, 120);
    tap_key(e, 30);
    idle_for(20);
    up(space, 10);
    up(s, 10);
    up(n, 10);
    expect("CS-v ");
}
TEST_F(Nav, TwoModifiersTappedTypeAll) {
    down(space, 20);
    down(s, 20);
    down(n, 40);
    up(space, 10);
    up(s, 10);
    up(n, 10);
    expect("_ s n ");
}
TEST_F(Nav, LetterReleasedBeforeArrow) {
    down(space, 10);
    down(n, 100);
    up(n, 20);
    tap_key(e, 30);
    up(space, 60);
    expect("v ");
}
TEST_F(Nav, HoldRegistersModifierForTheMouse) {
    down(space, 10);
    down(s, 180);
    EXPECT_EQ(get_mods(), 0);
    idle_for(30);
    EXPECT_EQ(get_mods(), MOD_BIT(KC_LCTL));
    up(s, 10);
    up(space, 10);
    expect(""); // Held: types nothing.
}
TEST_F(Nav, WordAfterSpace) { // " no" with Space up before O goes down.
    down(space, 30);
    down(n, 60);
    up(space, 20);
    down(o, 20);
    up(n, 40);
    up(o, 60);
    expect("_ n o ");
}
TEST_F(Nav, TwiceInARow) {
    for (int i = 0; i < 2; ++i) {
        down(space, 20);
        down(d, 60);
        up(space, 10);
        up(d, 60);
    }
    expect("_ d _ d ");
}
TEST_F(Nav, CapsWordEndsAtSpace) {
    caps_word_on();
    down(n, 20); // Pressed before Space, so still inside the caps word.
    down(space, 50);
    up(n, 10);
    up(space, 60);
    tap_key(o, 40);
    idle_for(60);
    EXPECT_FALSE(is_caps_word_on());
    expect("S-n _ o ");
}
TEST_F(Nav, ModifierThumbChordThenSpace) {
    down(n, 5);
    down(d, 5);
    down(winm, 60);
    up(winm, 10);
    up(n, 10);
    up(d, 30);
    tap_key(space, 60);
    idle_for(60);
    tap_key(o, 40);
    idle_for(60);
    expect("SG-_ o ");
}
