#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
extern "C" {
extern void mapCellColourDraw(int, int, GXColor, void*);
extern void mapBlobDraw(int, int, void*, GXColor, void*);
void mapSplatColourAt(GXColor col, void* p, f32 x, f32 y) {
/*P*/
    f32 fx;
    f32 fy;
    int ix;
    int iy;
/*E*/
    ix = x;
    iy = y;
    fx = x - (int)x;
    fy = y - (int)y;
    mapCellColourDraw(ix, iy, col, p);
    if (fx < 0.3f) {
        mapCellColourDraw(ix - 1, iy, col, p);
        if (fy < 0.3f) mapCellColourDraw(ix - 1, iy - 1, col, p);
        if (fy > 0.7f) mapCellColourDraw(ix - 1, iy + 1, col, p);
    }
    if (fx > 0.7f) {
        mapCellColourDraw(ix + 1, iy, col, p);
        if (fy < 0.3f) mapCellColourDraw(ix + 1, iy - 1, col, p);
        if (fy > 0.7f) mapCellColourDraw(ix + 1, iy + 1, col, p);
    }
    if (fy < 0.3f) mapCellColourDraw(ix, iy - 1, col, p);
    if (fy > 0.7f) mapCellColourDraw(ix, iy + 1, col, p);
}
void mapSplatColourAtAlt(void* a, GXColor col, void* p, f32 x, f32 y) {
/*P*/
    f32 fx;
    f32 fy;
    int ix;
    int iy;
/*E*/
    ix = x;
    iy = y;
    fx = x - (int)x;
    fy = y - (int)y;
    mapBlobDraw(ix, iy, a, col, p);
    if (fx < 0.45f) {
        mapBlobDraw(ix - 1, iy, a, col, p);
        if (fy < 0.45f) mapBlobDraw(ix - 1, iy - 1, a, col, p);
        if (fy > 0.55f) mapBlobDraw(ix - 1, iy + 1, a, col, p);
    }
    if (fx > 0.55f) {
        mapBlobDraw(ix + 1, iy, a, col, p);
        if (fy < 0.45f) mapBlobDraw(ix + 1, iy - 1, a, col, p);
        if (fy > 0.55f) mapBlobDraw(ix + 1, iy + 1, a, col, p);
    }
    if (fy < 0.45f) mapBlobDraw(ix, iy - 1, a, col, p);
    if (fy > 0.55f) mapBlobDraw(ix, iy + 1, a, col, p);
}
}
