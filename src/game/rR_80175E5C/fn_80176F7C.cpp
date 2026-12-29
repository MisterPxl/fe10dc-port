#include "game/names.h"
/* Signed number printing. */
#include "game/rR_80175E5C/types.h"
extern "C" {
f32 gfxGetQuadCorner1Y();
int textWidthEscaped(const char*, int, f32);
void gfxSetQuadPos(f32, f32);
void gfxAppendText(const char*);

void textDrawNumberAligned(int x, int y, int align, int sign, int v) {
    char b[0x20];
    int p = 0;
    int n = 0;
    if (sign != 0) {
        if (v < 0) {
            b[0] = '-';
            v -= v * 2;
        } else {
            b[0] = '+';
        }
        p = 1;
    } else if (v < 0) {
        b[0] = '-';
        b[1] = '-';
        b[2] = 0;
        goto draw;
    }
    {
        char* q = b + p;
        do {
            n++;
            *q++ = v % 10 + '0';
            v /= 10;
        } while (v != 0);
    }
    for (int i = 0; i < n >> 1; i++) {
        char t = b[p + i];
        b[p + i] = b[p + n - 1 - i];
        b[p + n - 1 - i] = t;
    }
    b[p + n] = 0;
draw:
    int w = textWidthEscaped(b, -1, gfxGetQuadCorner1Y());
    switch (align) {
    case 0:
        x -= w;
        break;
    case 2:
        x -= w / 2;
        break;
    case 1:
        break;
    }
    gfxSetQuadPos(x, y);
    gfxAppendText(b);
}

int widescreenFlagGet();

void numberDrawDigits(int x, int y, int align, const Color* col, int u, int v, int w, int h, int adv, int n) {
    f32 fx = x;
    f32 fy = y;
    f32 fw = w;
    f32 fa = adv;
    if (widescreenFlagGet() != 0) {
        fw *= 0.7638191f;
        fa *= 0.7638191f;
    }
    int digits = 1;
    for (int k = n / 10; k > 0; k /= 10) digits++;
    f32 off;
    switch (align) {
    case 0:
        off = -fa;
        break;
    case 1:
        off = fa * digits;
        break;
    case 2:
        off = fa * digits / 2.0f - fa;
        break;
    }
    if (n == 0) {
        gfxDrawBegin(1);
        gfxSetQuadRect(fx + off, fy, fw, h);
        gfxSetQuadUvRect(u, v, w, h);
        drawStateQuadFinish(0);
        gfxSetColourPacked(*col);
        gfxDrawEnd();
    } else {
        while (n != 0) {
            gfxDrawBegin(1);
            gfxSetQuadRect(fx + off, fy, fw, h);
            gfxSetQuadUvRect(u + w * (n % 10), v, w, h);
            drawStateQuadFinish(0);
            gfxSetColourPacked(*col);
            gfxDrawEnd();
            off -= fa;
            n /= 10;
        }
    }
}
}
