#include <algorithm>
#include <map>
#include "test_common.hpp"
extern "C" {
void advance_time(uint32_t ms);
#include "keymap_introspection.h"
}

using testing::_;
enum Position { Thumb, R, S, N, D, A, E, I, H, L, C, O, Esc, Outer, T, Space, Tab, Oe, G, M };

class Winm : public TestFixture {
  protected:
    void SetUp() override { advance_time(500); }

    KeymapKey key(Position pos) {
        for (uint8_t l = 0; l < keymap_layer_count(); ++l) {
            add_key(KeymapKey(l, pos % 10, pos / 10, keycode_at_keymap_location_raw(l, pos / 10, pos % 10)));
        }
        return KeymapKey(0, pos % 10, pos / 10, keycode_at_keymap_location_raw(0, pos / 10, pos % 10));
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

// Outer-left Shift. Every key that goes down is logged; Shift makes it upper case.
class OuterShift : public Winm {
  protected:
    TestDriver        driver;
    std::string       typed;
    report_keyboard_t last = {};
    KeymapKey         shift = key(Outer), l = key(L), o = key(O), r = key(R), d = key(D), t = key(T);

    OuterShift() {
        EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([this](report_keyboard_t &rep) {
            for (uint8_t code : rep.keys) {
                if (code == KC_NO || std::find(std::begin(last.keys), std::end(last.keys), code) != std::end(last.keys)) continue;
                typed += char((rep.mods & MOD_BIT(KC_LSFT) ? 'A' : 'a') + code - KC_A);
            }
            last = rep;
        });
    }
    void tap(KeymapKey &k, unsigned hold = 40) {
        tap_key(k, hold);
        idle_for(60);
    }
    void expect_typed(const char *s) {
        tap(o);
        idle_for(300);
        EXPECT_EQ(typed, s);
        EXPECT_EQ(get_mods() | get_oneshot_mods(), 0);
    }
    void chord_th() {
        r.press();
        idle_for(5);
        d.press();
        idle_for(40);
        r.release();
        d.release();
    }
};
TEST_F(OuterShift, TapShiftsOneKey) { tap(shift); tap(l); expect_typed("Lo"); }
TEST_F(OuterShift, SecondTapCancels) { tap(shift); tap(shift); tap(l); expect_typed("lo"); }
TEST_F(OuterShift, LongHoldAloneDoesNothing) { tap(shift, 250); tap(l); expect_typed("lo"); }
TEST_F(OuterShift, HeldIsInstant) {
    shift.press();
    idle_for(2);
    EXPECT_EQ(last.mods, MOD_BIT(KC_LSFT));
    shift.release();
    idle_for(2);
    clear_oneshot_mods();
    expect_typed("o");
}
TEST_F(OuterShift, QuickHoldShiftsOnlyWhileHeld) {
    shift.press();
    idle_for(10);
    tap_key(l, 20);
    idle_for(10);
    tap_key(l, 20);
    idle_for(10);
    shift.release();
    idle_for(20);
    tap(l);
    expect_typed("LLlo");
}
TEST_F(OuterShift, RollShiftsOnlyFirstKey) {
    for (auto *k : {&l, &t, &r}) { // plain, layer-tap, combo candidate
        shift.press();
        idle_for(20);
        k->press();
        idle_for(10);
        shift.release();
        idle_for(30);
        k->release();
        idle_for(60);
        tap(o);
    }
    expect_typed("LoToRoo");
}
TEST_F(OuterShift, TapThenDigraph) { tap(shift); chord_th(); idle_for(60); expect_typed("Tho"); }
TEST_F(OuterShift, HeldDigraphDoesNotArm) {
    shift.press();
    idle_for(10);
    chord_th();
    idle_for(10);
    shift.release();
    idle_for(60);
    expect_typed("THo");
}
TEST_F(OuterShift, StacksWithSuper) {
    auto thumb = key(Thumb);
    thumb.press();
    idle_for(20);
    tap_key(d, 40);
    thumb.release();
    idle_for(20);
    tap(shift);
    l.press();
    idle_for(60); // L can start a combo, so it is reported after the combo term.
    EXPECT_EQ(last.mods, MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI));
    l.release();
    idle_for(60);
    expect_typed("Lo");
}

// Stacking two WINM one-shots must not depend on press order, release order or
// whether the taps overlap. Sweep every ordered pair on the real reports.
enum Gesture { Sequential, Roll, Nested, SameScan, ThumbFirst };
static const char *const gesture_names[] = {"Sequential", "Roll", "Nested", "SameScan", "ThumbFirst"};

struct Mod {
    Position    pos;
    uint8_t     bit;
    const char *name;
};
static const Mod mods[] = {
    {R, MOD_BIT(KC_LALT), "R"}, {S, MOD_BIT(KC_LCTL), "S"}, {N, MOD_BIT(KC_LSFT), "N"}, {D, MOD_BIT(KC_LGUI), "D"},
    {A, MOD_BIT(KC_LGUI), "A"}, {E, MOD_BIT(KC_LSFT), "E"}, {I, MOD_BIT(KC_LCTL), "I"}, {H, MOD_BIT(KC_LALT), "H"},
};

using StackParam = std::tuple<int, int, int, unsigned>; // first, second, gesture, thumb lead
class Stack : public Winm, public testing::WithParamInterface<StackParam> {};

TEST_P(Stack, BothModifiersReachOneKey) {
    const Mod &a = mods[std::get<0>(GetParam())], &b = mods[std::get<1>(GetParam())];
    const int  gesture = std::get<2>(GetParam());
    if (a.bit == b.bit) return; // Same modifier on both hands; nothing to stack.

    TestDriver                     driver;
    std::vector<report_keyboard_t> reports;
    EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([&](report_keyboard_t &r) { reports.push_back(r); });
    auto thumb = key(Thumb), x = key(a.pos), y = key(b.pos), l = key(L), o = key(O);

    thumb.press();
    idle_for(std::get<3>(GetParam()));
    switch (gesture) {
        case Sequential: // x down, x up, y down, y up
            tap_key(x, 40);
            idle_for(30);
            tap_key(y, 40);
            break;
        case Roll: // x down, y down, x up, y up
            x.press();
            idle_for(15);
            y.press();
            idle_for(40);
            x.release();
            idle_for(15);
            y.release();
            break;
        case Nested: // x down, y down, y up, x up
            x.press();
            idle_for(15);
            y.press();
            idle_for(40);
            y.release();
            idle_for(15);
            x.release();
            break;
        case SameScan:
            x.press();
            y.press();
            idle_for(50);
            x.release();
            y.release();
            break;
        case ThumbFirst: // x down, y down, thumb up, x up, y up
            x.press();
            idle_for(15);
            y.press();
            idle_for(30);
            thumb.release();
            idle_for(15);
            x.release();
            idle_for(15);
            y.release();
            break;
    }
    idle_for(30);
    if (gesture != ThumbFirst) thumb.release();
    idle_for(60);

    for (auto &r : reports) {
        for (uint8_t code : r.keys) EXPECT_EQ(code, KC_NO) << "arming the modifiers typed a key";
    }
    reports.clear();
    tap_key(l, 30);
    idle_for(60);
    tap_key(o, 30);
    idle_for(60);

    int seen_l = 0, seen_o = 0;
    for (auto &r : reports) {
        for (uint8_t code : r.keys) {
            if (code == KC_L) {
                ++seen_l;
                EXPECT_EQ(r.mods, a.bit | b.bit) << "wrong modifiers on L";
            }
            if (code == KC_O) {
                ++seen_o;
                EXPECT_EQ(r.mods, 0) << "modifiers leaked onto the next key";
            }
        }
    }
    EXPECT_EQ(seen_l, 1);
    EXPECT_EQ(seen_o, 1);
    EXPECT_EQ(get_mods() | get_oneshot_mods(), 0);
    clear_oneshot_mods();
    clear_mods();
}
TEST_F(Winm, FourModifiersAtOnce) {
    auto thumb = key(Thumb), r = key(R), s = key(S), n = key(N), d = key(D), l = key(L);
    for (unsigned lead : {10u, 60u, 220u}) {
        SCOPED_TRACE(lead);
        TestDriver driver;
        EXPECT_ANY_REPORT(driver).Times(testing::AnyNumber());
        thumb.press();
        idle_for(lead);
        for (auto *k : {&r, &s, &n, &d}) { k->press(); idle_for(8); }
        idle_for(30);
        for (auto *k : {&d, &n, &s, &r}) { k->release(); idle_for(8); }
        thumb.release();
        idle_for(60);
        VERIFY_AND_CLEAR(driver);
        EXPECT_REPORT(driver, (KC_LALT, KC_LCTL, KC_LSFT, KC_LGUI, KC_L));
        EXPECT_EMPTY_REPORT(driver).Times(testing::AnyNumber());
        tap_key(l, 30);
        idle_for(500);
        VERIFY_AND_CLEAR(driver);
    }
}
// Combos must still work on BASE, including right after a WINM thumb tap, which must not send Esc.
TEST_F(Winm, BaseCombosSurvive) {
    TestDriver driver;
    auto thumb = key(Thumb), r = key(R), d = key(D);
    testing::InSequence seq;
    tap_key(thumb, 40);
    idle_for(20);
    EXPECT_REPORT(driver, (KC_T));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_H));
    EXPECT_EMPTY_REPORT(driver);
    r.press();
    idle_for(5);
    d.press();
    idle_for(60);
    r.release();
    d.release();
    idle_for(60);
}
TEST_F(Winm, RightThumbSendsEsc) {
    TestDriver driver;
    auto esc = key(Esc);
    testing::InSequence seq;
    EXPECT_REPORT(driver, (KC_ESC));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(esc, 40);
    idle_for(60);
}
INSTANTIATE_TEST_SUITE_P(Pairs, Stack, testing::Combine(testing::Range(0, 8), testing::Range(0, 8), testing::Range(0, 5), testing::Values(10u, 60u, 220u)), [](const testing::TestParamInfo<StackParam> &i) {
    return std::string(mods[std::get<0>(i.param)].name) + mods[std::get<1>(i.param)].name + "_" + gesture_names[std::get<2>(i.param)] + "_Lead" + std::to_string(std::get<3>(i.param));
});

// Thumb + two left home-row keys as one chord, then Space: every press order,
// every release order.
using ChordParam = std::tuple<int, int, int, int, unsigned>; // mods, press order, release order, gap
class Chord : public Winm, public testing::WithParamInterface<ChordParam> {};
static const int orders[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};

TEST_P(Chord, ThenSpace) {
    const Mod     &a = mods[std::get<0>(GetParam())], &b = mods[std::get<1>(GetParam())];
    const unsigned gap = std::get<4>(GetParam());
    if (a.pos >= b.pos) return; // The press orders already cover the mirror image.

    TestDriver                     driver;
    std::vector<report_keyboard_t> reports;
    EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([&](report_keyboard_t &r) { reports.push_back(r); });
    KeymapKey keys[] = {key(Thumb), key(a.pos), key(b.pos)};
    auto      space = key(Space), o = key(O);

    for (int i : orders[std::get<2>(GetParam())]) {
        keys[i].press();
        idle_for(gap);
    }
    idle_for(40);
    for (int i : orders[std::get<3>(GetParam())]) {
        keys[i].release();
        idle_for(gap);
    }
    idle_for(50);
    for (auto &r : reports) {
        for (uint8_t code : r.keys) EXPECT_EQ(code, KC_NO) << "the chord typed a key";
    }
    EXPECT_EQ(layer_state, 0) << "WINM is stuck on";
    reports.clear();
    tap_key(space, 60);
    idle_for(80);
    tap_key(o, 40);
    idle_for(80);

    std::string typed;
    for (auto &r : reports) {
        for (uint8_t code : r.keys) {
            if (code == KC_SPC) {
                typed += ' ';
                EXPECT_EQ(r.mods, a.bit | b.bit) << "wrong modifiers on Space";
            }
            if (code == KC_O) {
                typed += 'o';
                EXPECT_EQ(r.mods, 0) << "modifiers leaked onto the next key";
            }
        }
    }
    EXPECT_EQ(typed, " o");
    EXPECT_EQ(get_mods() | get_oneshot_mods(), 0);
    clear_oneshot_mods();
    clear_mods();
    layer_clear();
}
INSTANTIATE_TEST_SUITE_P(Left, Chord, testing::Combine(testing::Range(0, 4), testing::Range(0, 4), testing::Range(0, 6), testing::Range(0, 6), testing::Values(1u, 8u, 15u)), [](const testing::TestParamInfo<ChordParam> &i) {
    return std::string(mods[std::get<0>(i.param)].name) + mods[std::get<1>(i.param)].name + "_Press" + std::to_string(std::get<2>(i.param)) + "_Release" + std::to_string(std::get<3>(i.param)) + "_Gap" + std::to_string(std::get<4>(i.param));
});

// Ordinary typing is untouched: digraphs still fire, and a letter that was already
// released before the thumb stays a letter.
TEST_F(OuterShift, ChStillTypesCh) {
    auto n = key(N);
    d.press();
    idle_for(5);
    n.press();
    idle_for(40);
    d.release();
    n.release();
    idle_for(60);
    expect_typed("cho");
}
TEST_F(OuterShift, ReleasedLetterThenThumbTypesLetter) {
    auto thumb = key(Thumb);
    tap_key(d, 15);
    idle_for(2);
    tap_key(thumb, 30);
    idle_for(30);
    expect_typed("do");
}
class Four : public Winm, public testing::WithParamInterface<bool> {};
TEST_P(Four, EveryReleaseOrder) {
    auto        thumb = key(Thumb), r = key(R), s = key(S), n = key(N), d = key(D), l = key(L);
    std::vector<KeymapKey *> order = {&r, &s, &n, &d, &thumb};
    if (GetParam()) std::rotate(order.begin(), order.end() - 1, order.end()); // Thumb first.
    std::vector<int>         release = {0, 1, 2, 3, 4};
    do { // Every release order; this fills QMK's eight-slot tap-hold buffer.
        TestDriver driver;
        EXPECT_ANY_REPORT(driver).Times(testing::AnyNumber());
        for (auto *k : order) { k->press(); idle_for(5); }
        idle_for(40);
        for (int i : release) { order[i]->release(); idle_for(5); }
        idle_for(60);
        EXPECT_EQ(layer_state, 0) << "WINM is stuck on";
        VERIFY_AND_CLEAR(driver);
        EXPECT_REPORT(driver, (KC_LALT, KC_LCTL, KC_LSFT, KC_LGUI, KC_L));
        EXPECT_EMPTY_REPORT(driver).Times(testing::AnyNumber());
        tap_key(l, 30);
        idle_for(500);
        VERIFY_AND_CLEAR(driver);
    } while (std::next_permutation(release.begin(), release.end()));
}
INSTANTIATE_TEST_SUITE_P(Thumb, Four, testing::Bool());

// Home row + Tab thumb, in any press order within the 40 ms default combo term.
using TabParam = std::tuple<int, unsigned>; // which chord, gap
class TabChord : public Winm, public testing::WithParamInterface<TabParam> {};

TEST_P(TabChord, AnyPressOrder) {
    const std::vector<std::vector<Position>> chords = {{R}, {S}, {N}, {D}, {S, N}};
    const uint8_t                            want[] = {MOD_BIT(KC_LALT), MOD_BIT(KC_LCTL), MOD_BIT(KC_LSFT), MOD_BIT(KC_LGUI), MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT)};
    const int                                chord  = std::get<0>(GetParam());
    std::vector<Position>                    order  = chords[chord];
    order.push_back(Tab);
    std::sort(order.begin(), order.end());
    std::vector<std::pair<uint8_t, uint8_t>> typed; // mods, key
    uint8_t                                  last = 0;
    TestDriver                               driver;
    EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([&](report_keyboard_t &r) {
        uint8_t code = 0;
        for (uint8_t k : r.keys) code = k ? k : code;
        if (code && code != last) typed.push_back({r.mods, code});
        last = code;
    });
    std::map<Position, KeymapKey> keys;
    for (Position p : order) keys.emplace(p, key(p));
    do {
        typed.clear();
        for (Position p : order) {
            keys.at(p).press();
            idle_for(std::get<1>(GetParam()));
        }
        idle_for(30);
        for (Position p : order) {
            keys.at(p).release();
            idle_for(5);
        }
        idle_for(400);
        ASSERT_EQ(typed.size(), 1u);
        EXPECT_EQ(typed[0].second, KC_TAB);
        EXPECT_EQ(typed[0].first, want[chord]);
        EXPECT_EQ(get_mods() | get_oneshot_mods(), 0);
        EXPECT_EQ(layer_state, 0);
    } while (std::next_permutation(order.begin(), order.end()));
}
INSTANTIATE_TEST_SUITE_P(Combos, TabChord, testing::Combine(testing::Range(0, 5), testing::Values(1u, 20u, 35u)));

// Home-row letters that are already typed when the WINM thumb lands are taken back
// and become one-shots. `screen` is what a text field would show.
class LateThumb : public Winm {
  protected:
    TestDriver        driver;
    std::string       screen;
    uint8_t           o_mods = 0xFF; // Modifiers on the last O.
    report_keyboard_t last = {};
    KeymapKey         thumb = key(Thumb), l = key(L), o = key(O);

    LateThumb() {
        EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([this](report_keyboard_t &rep) {
            for (uint8_t code : rep.keys) {
                if (code == KC_NO || std::find(std::begin(last.keys), std::end(last.keys), code) != std::end(last.keys)) continue;
                if (code == KC_BSPC) {
                    EXPECT_EQ(rep.mods, 0) << "Ctrl+Backspace would delete a word";
                    if (!screen.empty()) screen.pop_back();
                    continue;
                }
                if (code == KC_O) o_mods = rep.mods;
                screen += char('a' + code - KC_A);
            }
            last = rep;
        });
        tap_key(l, 30); // Something an extra Backspace would damage.
        idle_for(100);
    }
    void finish(uint8_t mods, const char *text) {
        idle_for(60);
        EXPECT_EQ(layer_state, 0) << "WINM is stuck on";
        tap_key(o, 30);
        idle_for(60);
        EXPECT_EQ(o_mods, mods);
        EXPECT_EQ(screen, text);
        tap_key(o, 30);
        idle_for(60);
        EXPECT_EQ(o_mods, 0) << "modifiers leaked onto the next key";
        EXPECT_EQ(get_mods() | get_oneshot_mods(), 0);
        clear_oneshot_mods();
        clear_mods();
        layer_clear();
    }
};
using LateParam = std::tuple<int, unsigned, bool>; // mod, gap, thumb released first
class LateThumbOne : public LateThumb, public testing::WithParamInterface<LateParam> {};
TEST_P(LateThumbOne, ArmsTheModifier) {
    const Mod &m = mods[std::get<0>(GetParam())];
    auto       k = key(m.pos);
    k.press();
    idle_for(std::get<1>(GetParam()));
    thumb.press();
    idle_for(40);
    auto &first = std::get<2>(GetParam()) ? thumb : k, &second = std::get<2>(GetParam()) ? k : thumb;
    first.release();
    idle_for(10);
    second.release();
    finish(m.bit, "lo");
}
INSTANTIATE_TEST_SUITE_P(AllMods, LateThumbOne, testing::Combine(testing::Range(0, 8), testing::Values(1u, 8u, 15u, 25u, 38u), testing::Bool()), [](const testing::TestParamInfo<LateParam> &i) {
    return std::string(mods[std::get<0>(i.param)].name) + "_Gap" + std::to_string(std::get<1>(i.param)) + (std::get<2>(i.param) ? "_ThumbUpFirst" : "_LetterUpFirst");
});

using LatePairParam = std::tuple<int, int, unsigned>; // first, second, gap
class LateThumbTwo : public LateThumb, public testing::WithParamInterface<LatePairParam> {};
TEST_P(LateThumbTwo, ArmsBoth) {
    const Mod &a = mods[std::get<0>(GetParam())], &b = mods[std::get<1>(GetParam())];
    if (a.bit == b.bit) return;
    auto x = key(a.pos), y = key(b.pos);
    for (auto *k : {&x, &y}) {
        k->press();
        idle_for(std::get<2>(GetParam()));
    }
    thumb.press();
    idle_for(40);
    for (auto *k : {&x, &thumb, &y}) {
        k->release();
        idle_for(10);
    }
    finish(a.bit | b.bit, "lo");
}
INSTANTIATE_TEST_SUITE_P(Pairs, LateThumbTwo, testing::Combine(testing::Range(0, 8), testing::Range(0, 8), testing::Values(1u, 8u, 15u)));

TEST_F(LateThumb, HeldLetterBecomesHeldModifier) {
    auto e = key(E);
    e.press();
    idle_for(15);
    thumb.press();
    idle_for(250);
    EXPECT_EQ(get_mods(), MOD_BIT(KC_LSFT));
    thumb.release();
    idle_for(10);
    e.release();
    finish(0, "lo");
}
// Letters that must stay.
TEST_F(LateThumb, OutsideTheWindowStays) {
    auto e = key(E);
    e.press();
    idle_for(45);
    thumb.press();
    idle_for(40);
    e.release();
    thumb.release();
    finish(0, "leo");
}
TEST_F(LateThumb, ReleasedLetterStays) {
    auto e = key(E);
    tap_key(e, 15);
    idle_for(5);
    tap_key(thumb, 40);
    finish(0, "leo");
}
TEST_F(LateThumb, NewerKeyIsNotDeleted) {
    auto e = key(E);
    e.press();
    idle_for(10);
    o.press();
    idle_for(10);
    thumb.press();
    idle_for(40);
    e.release();
    o.release();
    thumb.release();
    finish(0, "leoo");
}
TEST_F(LateThumb, ShortcutIsNotUndone) { // Ctrl+E: there is no letter to delete.
    auto e = key(E);
    for (bool oneshot : {false, true}) {
        oneshot ? set_oneshot_mods(MOD_BIT(KC_LCTL)) : register_mods(MOD_BIT(KC_LCTL));
        e.press();
        idle_for(10);
        if (!oneshot) unregister_mods(MOD_BIT(KC_LCTL));
        thumb.press();
        idle_for(40);
        e.release();
        thumb.release();
        idle_for(60);
    }
    finish(0, "leeo");
}

// Ö + A = Ä, in either order within the combo term.
class Umlaut : public LateThumb {
  protected:
    KeymapKey oe = key(Oe), a = key(A);
    // Logged as 'a' + code - KC_A.
    const std::string ae_text{char('a' + KC_QUOT - KC_A)}, oe_text{char('a' + KC_SCLN - KC_A)};

    void roll(KeymapKey &x, KeymapKey &y, unsigned gap) {
        screen.clear();
        x.press();
        idle_for(gap);
        y.press();
        idle_for(60);
        x.release();
        idle_for(10);
        y.release();
        idle_for(60);
    }
};
TEST_F(Umlaut, OeAndAMakeAe) {
    for (unsigned gap : {1u, 10u, 18u}) {
        roll(oe, a, gap);
        EXPECT_EQ(screen, ae_text) << gap;
        roll(a, oe, gap);
        EXPECT_EQ(screen, ae_text) << gap;
    }
}
TEST_F(Umlaut, SlowerStaysTwoLetters) {
    roll(oe, a, 25);
    EXPECT_EQ(screen, oe_text + "a");
    roll(a, oe, 25);
    EXPECT_EQ(screen, "a" + oe_text);
}
TEST_F(Umlaut, DoubleTapIsTwoOe) {
    screen.clear();
    for (int i = 0; i < 2; ++i) { tap_key(oe, 40); idle_for(40); }
    EXPECT_EQ(screen, oe_text + oe_text);
}
TEST_F(Umlaut, OneShotShiftGivesCapital) {
    set_oneshot_mods(MOD_BIT(KC_LSFT));
    uint8_t mods = 0;
    EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly([&](report_keyboard_t &r) {
        for (uint8_t code : r.keys) if (code == KC_QUOT) mods = r.mods;
    });
    roll(oe, a, 5);
    EXPECT_EQ(mods, MOD_BIT(KC_LSFT));
}
TEST_F(Umlaut, GAndMMakeEsc) {
    auto              g = key(G), m = key(M);
    const std::string esc{char('a' + KC_ESC - KC_A)};
    for (unsigned gap : {1u, 10u, 18u}) {
        roll(g, m, gap);
        EXPECT_EQ(screen, esc) << gap;
        roll(m, g, gap);
        EXPECT_EQ(screen, esc) << gap;
    }
    roll(g, m, 25);
    EXPECT_EQ(screen, "gm");
}
TEST_F(Winm, HIsImmediate) {
    TestDriver driver;
    auto       h = key(H);
    EXPECT_REPORT(driver, (KC_H));
    h.press();
    idle_for(2);
    VERIFY_AND_CLEAR(driver);
    EXPECT_EMPTY_REPORT(driver);
    h.release();
    idle_for(10);
}
TEST_F(Winm, LeftHomeRowWaitsAtMost40Ms) {
    TestDriver driver;
    for (Position pos : {R, S, N, D}) {
        auto k = key(pos);
        EXPECT_NO_REPORT(driver);
        k.press();
        idle_for(38);
        VERIFY_AND_CLEAR(driver);
        EXPECT_REPORT(driver, (k.code));
        idle_for(5);
        VERIFY_AND_CLEAR(driver);
        EXPECT_EMPTY_REPORT(driver);
        k.release();
        idle_for(60);
        VERIFY_AND_CLEAR(driver);
    }
}
