#include "game.h"

extern char tiles_iso_pic, tiles_iso_pic_end;
extern char sprites_pic, sprites_pic_end;

static GameState state = STATE_TITLE;
static Actor sorae = { 2, 3, 100, 100, 0 };
static TileCell grid[MAP_H][MAP_W];
static HarmonicInterval selected_interval = INTERVAL_FIFTH;
static u8 turn_count = 0;

static void init_chapter_one(void) {
    u8 y, x;
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            grid[y][x].elevation = (u8)((x + y) % 3);
            grid[y][x].bell_pitch = 0;
            grid[y][x].resonance = 0;
            grid[y][x].flooded = (y >= 6) ? 1 : 0;
        }
    }
    grid[2][5].bell_pitch = 2; /* Fifth-lock reliquary bell */
    grid[4][4].bell_pitch = 1; /* Third-lock gate bell */
    sorae.x = 2;
    sorae.y = 3;
    sorae.hp = 100;
    turn_count = 0;
}

static void render_hud(void) {
    consoleDrawText(1, 1, "KINTSUKE  CH.1 TIDE-GATE");
    consoleDrawText(1, 2, "TURN:%02d  RES:%03d  HP:%03d",
                    turn_count,
                    grid[sorae.y][sorae.x].resonance,
                    sorae.hp);
    if (selected_interval == INTERVAL_THIRD) {
        consoleDrawText(1, 26, "[3RD]  5TH   8VE   A:STRIKE");
    } else if (selected_interval == INTERVAL_FIFTH) {
        consoleDrawText(1, 26, " 3RD  [5TH]  8VE   A:STRIKE");
    } else {
        consoleDrawText(1, 26, " 3RD   5TH  [8VE]  A:STRIKE");
    }
}

static void strike_resonance(void) {
    s8 dx, dy;
    u8 power = (selected_interval == INTERVAL_FIFTH) ? 45 : 30;
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            s16 nx = sorae.x + dx;
            s16 ny = sorae.y + dy;
            if (nx >= 0 && nx < MAP_W && ny >= 0 && ny < MAP_H) {
                u16 r = grid[ny][nx].resonance + power;
                grid[ny][nx].resonance = (r > 100) ? 100 : (u8)r;
            }
        }
    }
    turn_count++;
    if (grid[2][5].resonance >= 90 && grid[4][4].resonance >= 90) {
        state = STATE_VICTORY;
    }
}

static void update_sprites(void) {
    s16 screen_x = (sorae.x - sorae.y) * 16 + 112;
    s16 screen_y = (sorae.x + sorae.y) * 8 + 48;
    oamSet(0, screen_x, screen_y, 3, 0, 0, 0, 0);
    oamSetEx(0, OBJ_SMALL, OBJ_SHOW);
}

int main(void) {
    u16 pad;
    init_chapter_one();

    consoleInit();
    consoleSetTextMapPtr(0x6800);
    consoleSetTextGfxPtr(0x3000);
    consoleInitText(0, 2, &tiles_iso_pic);

    bgSetGfxPtr(1, 0x2000);
    bgSetMapPtr(1, 0x6000, SC_32x32);
    dmaCopyVram(&tiles_iso_pic, 0x2000, (&tiles_iso_pic_end - &tiles_iso_pic));
    dmaCopyCGram(WADA_BG_PAL_TIDE, 16, 32);

    oamInitGfxSet(&sprites_pic, (&sprites_pic_end - &sprites_pic), 0x4000, 0, OBJ_SIZE16_L32);
    dmaCopyCGram(WADA_OBJ_PAL_ACTORS, 128, 32);

    setMode(BG_MODE1, 0);
    bgSetDisable(2);
    setScreenOn();

    while (1) {
        pad = padsCurrent(0);
        if (state == STATE_TITLE) {
            consoleDrawText(6, 12, "KINTSUKE: BELL-KEEPER ARCHIPELAGO");
            consoleDrawText(8, 15, "PRESS START TO TUNE THE TIDE");
            if (pad & KEY_START) {
                consoleClear();
                state = STATE_PLAY;
            }
        } else if (state == STATE_PLAY) {
            if ((pad & KEY_UP) && sorae.y > 0) { sorae.y--; turn_count++; }
            if ((pad & KEY_DOWN) && sorae.y < MAP_H - 1) { sorae.y++; turn_count++; }
            if ((pad & KEY_LEFT) && sorae.x > 0) { sorae.x--; turn_count++; }
            if ((pad & KEY_RIGHT) && sorae.x < MAP_W - 1) { sorae.x++; turn_count++; }
            if (pad & KEY_L) {
                selected_interval = (HarmonicInterval)((selected_interval + 2) % 3);
            }
            if (pad & KEY_R) {
                selected_interval = (HarmonicInterval)((selected_interval + 1) % 3);
            }
            if (pad & KEY_A) {
                strike_resonance();
            }
            update_sprites();
            render_hud();
        } else {
            consoleDrawText(6, 13, "ALL RELIQUARY BELLS RESONATE.");
            consoleDrawText(7, 15, "ARCHIVE SEAL BROKEN. CHAPTER 2.");
        }
        WaitForVBlank();
    }
    return 0;
}