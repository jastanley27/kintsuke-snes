#ifndef KINTSUKE_GAME_H
#define KINTSUKE_GAME_H

#include <snes.h>

#define MAP_W 8
#define MAP_H 8
#define TILE_W 16
#define TILE_H 16

typedef enum {
    STATE_TITLE = 0,
    STATE_PLAY,
    STATE_VICTORY
} GameState;

typedef enum {
    INTERVAL_THIRD = 0,
    INTERVAL_FIFTH = 1,
    INTERVAL_OCTAVE = 2
} HarmonicInterval;

typedef struct {
    s16 x;
    s16 y;
    u8 hp;
    u8 max_hp;
    u8 facing;
} Actor;

typedef struct {
    u8 elevation;
    u8 bell_pitch;     /* 0 = none, 1..3 = harmonic lock target */
    u8 resonance;      /* 0..100 */
    u8 flooded;
} TileCell;

extern const u16 WADA_BG_PAL_TITLE[16];
extern const u16 WADA_BG_PAL_TIDE[16];
extern const u16 WADA_OBJ_PAL_ACTORS[16];
extern const u16 WADA_OBJ_PAL_CHOIR[16];

#endif