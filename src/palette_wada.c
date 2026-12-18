#include "game.h"

/* BGR555 helper: (B << 10) | (G << 5) | R, each 0..31 */
#define RGB5(r, g, b) ((u16)(((b) << 10) | ((g) << 5) | (r)))

/* Lacquer Vermilion, Sumi Indigo, Aged Parchment */
const u16 WADA_BG_PAL_TITLE[16] = {
    RGB5(3, 4, 9),   RGB5(26, 23, 18), RGB5(22, 6, 4),   RGB5(6, 8, 15),
    RGB5(14, 13, 10), RGB5(29, 27, 22), RGB5(16, 4, 3),   RGB5(2, 3, 6),
    RGB5(19, 17, 13), RGB5(11, 10, 8),  RGB5(24, 10, 6),  RGB5(8, 12, 20),
    RGB5(28, 25, 20), RGB5(5, 6, 11),   RGB5(18, 7, 5),   RGB5(30, 29, 25)
};

/* Celadon Mist, Slate Basalt, Persimmon Buoy */
const u16 WADA_BG_PAL_TIDE[16] = {
    RGB5(6, 9, 12),   RGB5(16, 22, 19), RGB5(8, 10, 13),   RGB5(28, 13, 4),
    RGB5(12, 17, 15), RGB5(5, 7, 9),    RGB5(22, 26, 23),  RGB5(30, 18, 8),
    RGB5(10, 14, 13), RGB5(4, 5, 7),    RGB5(20, 11, 5),   RGB5(25, 29, 26),
    RGB5(7, 11, 10),  RGB5(3, 4, 6),    RGB5(31, 22, 12),  RGB5(14, 19, 17)
};

/* Verdigris Patina, Ochre Brass, Raw Umber */
const u16 WADA_OBJ_PAL_ACTORS[16] = {
    RGB5(0, 0, 0),    RGB5(7, 18, 16),  RGB5(24, 19, 6),   RGB5(12, 8, 5),
    RGB5(4, 12, 11),  RGB5(29, 24, 10), RGB5(8, 5, 3),     RGB5(18, 25, 22),
    RGB5(21, 16, 5),  RGB5(15, 10, 6),  RGB5(30, 28, 22),  RGB5(2, 5, 5),
    RGB5(10, 19, 17), RGB5(26, 21, 8),  RGB5(6, 4, 2),     RGB5(31, 30, 27)
};

/* Aubergine Plum, Tarnished Silver, Cinnabar */
const u16 WADA_OBJ_PAL_CHOIR[16] = {
    RGB5(0, 0, 0),    RGB5(11, 5, 14),  RGB5(21, 22, 24),  RGB5(27, 7, 5),
    RGB5(7, 3, 9),    RGB5(15, 16, 18), RGB5(20, 4, 3),    RGB5(25, 26, 28),
    RGB5(13, 6, 16),  RGB5(9, 10, 12),  RGB5(30, 12, 8),   RGB5(4, 2, 5),
    RGB5(17, 8, 19),  RGB5(23, 24, 26), RGB5(16, 3, 2),    RGB5(31, 31, 31)
};