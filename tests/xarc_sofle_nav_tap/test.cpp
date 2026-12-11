// The Kyria's Space chord tests at the Sofle's real matrix positions.
#include "../../keyboards/splitkb/kyria/keymaps/xarcnohrm/keycodes.h"
#define NAV_KEYS e = key(7, 2), o = key(8, 2), d = key(2, 1), n = key(2, 2), s = key(2, 3), r = key(2, 4), space = key(4, 2), winm = key(4, 3)
#include "../xarc_nav_tap/test.cpp"

// Outer key of the first letter row: BASE -> QWERTY -> GAME. Back out through GAME_2.
TEST_F(Nav, GameLayerIsReachable) {
    KeymapKey corner = key(1, 5), game2 = key(4, 1);
    tap_key(corner, 30);
    EXPECT_EQ(get_highest_layer(layer_state), QWERTY);
    tap_key(corner, 30);
    EXPECT_EQ(get_highest_layer(layer_state), GAME);
    down(game2, 250);
    EXPECT_EQ(get_highest_layer(layer_state), GAME_2);
    tap_key(corner, 30);
    up(game2, 30);
    EXPECT_EQ(get_highest_layer(layer_state), BASE);
}

// R + D is "th" when typing. In GAME they are just keys, sent without a combo delay.
TEST_F(Nav, NoCombosWhileGaming) {
    KeymapKey corner = key(1, 5), game2 = key(4, 1), game_r = key(1, 0), game_f = key(2, 0), game_c = key(3, 1);
    auto chord = [&](KeymapKey &a, KeymapKey &b) {
        down(a, 5);
        down(b, 5);
        std::string sent = log; // Before either key comes up.
        up(a, 5);
        up(b, 100);
        log.clear();
        return sent;
    };
    tap_key(corner, 30);
    tap_key(corner, 30);
    ASSERT_EQ(get_highest_layer(layer_state), GAME);
    EXPECT_EQ(chord(game_r, d), "r d ");
    EXPECT_EQ(chord(game_f, game_c), "f c ");

    down(game2, 250);
    log.clear();
    EXPECT_EQ(chord(n, d), "l o "); // GAME_2 letters; on BASE these two keys are "ch".
    tap_key(corner, 30);
    up(game2, 30);
    ASSERT_EQ(get_highest_layer(layer_state), BASE);
    tap_key(corner, 30); // QWERTY keeps its combos, like BASE.
    EXPECT_TRUE(is_combo_enabled());
    tap_key(key(3, 5), 30);
    log.clear();
    down(r, 5);
    down(d, 30);
    up(r, 5);
    up(d, 100);
    EXPECT_EQ(log, "t h ");
}
