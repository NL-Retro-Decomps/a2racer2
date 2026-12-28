// bbox2d.cpp: helpers of the bounding boxes, seen from above (bbox.cpp in the game). The functions'
// names are ours.
// COMPILED WITH: /Ox /Ob2 /Gy
#include "bbox.h"

#pragma auto_inline(off)

// GLOBAL: SPEL 0x49b018
extern int angle_mask;
// GLOBAL: SPEL 0x4ea418
extern float *sin_table;
// GLOBAL: SPEL 0x4ea4b4
extern float *cos_table;
inline float sine(int angle)
{
    angle &= angle_mask;
    float f = sin_table[angle];
    return f;
}
inline float cosine(int angle)
{
    angle &= angle_mask;
    float f = cos_table[angle];
    return f;
}
// FUNCTION: SPEL 0x44b360
int smallest_of_4(const float *v);
// The screen, by the two methods used here.
struct ScreenSurface {
    virtual void __stdcall m00() = 0;
    virtual void __stdcall m04() = 0;
    virtual void __stdcall m08() = 0;
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0;
    virtual void __stdcall m1c() = 0;
    virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0;
    virtual void __stdcall m28() = 0;
    virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0;
    virtual void __stdcall m34() = 0;
    virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0;
    virtual void __stdcall m40() = 0;
    virtual long __stdcall GetDC(void **dc) = 0;     // +0x44
    virtual void __stdcall m48() = 0;
    virtual void __stdcall m4c() = 0;
    virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0;
    virtual void __stdcall m58() = 0;
    virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0;
    virtual void __stdcall m64() = 0;
    virtual long __stdcall ReleaseDC(void *dc) = 0;  // +0x68
};
// GLOBAL: SPEL 0x4eabdc
extern ScreenSurface *front_buffer;
// GLOBAL: SPEL 0x49e72c
extern int display_width;
// GLOBAL: SPEL 0x49e730
extern int display_height;
#define RGB(r, g, b) \
    ((unsigned long)(unsigned char)(r) | ((unsigned long)(unsigned char)(g) << 8) | ((unsigned long)(unsigned char)(b) << 16))
extern "C" {
__declspec(dllimport) void *__stdcall CreatePen(int style, int width, unsigned long colour);
__declspec(dllimport) void *__stdcall SelectObject(void *dc, void *object);
__declspec(dllimport) int __stdcall MoveToEx(void *dc, int x, int y, void *old);
__declspec(dllimport) int __stdcall LineTo(void *dc, int x, int y);
__declspec(dllimport) int __stdcall DeleteObject(void *object);
}

// FUNCTION: SPEL 0x44ae10
void rotate_point(D3DVECTOR *to, const D3DVECTOR *from, int angle)
{
    to->x = cosine(angle) * from->x - sine(angle) * from->z;
    to->y = 0.0f;
    float x = sine(angle) * from->x;
    float sum = x + cosine(angle) * from->z;
    to->z = sum;
}

// FUNCTION: SPEL 0x44ae80
void copy_corners(D3DVECTOR *to, const D3DVECTOR *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

// FUNCTION: SPEL 0x44aff0
void rotate_corners(D3DVECTOR *corners, int angle)
{
    D3DVECTOR t[4];
    for (int i = 0; i < 4; i++) {
        t[i].x = cosine(angle) * corners[i].x - sine(angle) * corners[i].z;
        t[i].z = cosine(angle) * corners[i].z + sine(angle) * corners[i].x;
        corners[i] = t[i];
    }
}

// Draws a side of a box on the screen, seen from above, when all of it is on it.
// FUNCTION: SPEL 0x44b0c0
void clip_edge(D3DVECTOR *a, D3DVECTOR *b, int red, int green, int blue)
{
    D3DVECTOR p, q;
    p.x = a->x - -320.0f;
    p.z = 240.0f - a->z;
    q.x = b->x - -320.0f;
    q.z = 240.0f - b->z;
    if (p.x < display_width && q.x < display_width && p.z < display_height && q.z < display_height
        && p.x >= 0.0f && q.x >= 0.0f && p.z >= 0.0f && q.z >= 0.0f) {
        void *pen = CreatePen(0, 0, RGB(red, green, blue));
        void *dc;
        if (front_buffer->GetDC(&dc) == 0) {
            SelectObject(dc, pen);
            MoveToEx(dc, (int)p.x, (int)p.z, 0);
            LineTo(dc, (int)q.x, (int)q.z);
            front_buffer->ReleaseDC(dc);
        }
        DeleteObject(pen);
    }
}

// FUNCTION: SPEL 0x44b260
void clip_edges(D3DVECTOR *corners, int red, int green, int blue)
{
    for (int i = 0; i < 4; i++) {
        int next = i + 1;
        if (next >= 4)
            next = 0;
        clip_edge(&corners[i], &corners[next], red, green, blue);
    }
}

// FUNCTION: SPEL 0x44b2b0
int clip_parameter(float p, float q, float *from, float *to)
{
    int visible = 1;
    if (p > 0.0f) {
        float r = q / p;
        if (r > *to)
            visible = 0;
        else if (r > *from)
            *from = r;
    } else if (p < 0.0f) {
        float r = q / p;
        if (r < *from)
            visible = 0;
        else if (r < *to)
            *to = r;
    } else if (q > 0.0f)
        visible = 0;
    return visible;
}

// FUNCTION: SPEL 0x44b390
int side_in_box(D3DVECTOR p, D3DVECTOR low, D3DVECTOR high)
{
    float d[4];
    d[3] = p.x - low.x;
    d[1] = high.x - p.x;
    d[0] = p.z - low.z;
    d[2] = high.z - p.z;
    if (d[3] > 0.0f && d[1] > 0.0f && d[0] > 0.0f && d[2] > 0.0f)
        return smallest_of_4(d);
    return -1;
}

// FUNCTION: SPEL 0x44b430
int point_in_box(D3DVECTOR p, D3DVECTOR low, D3DVECTOR high)
{
    if (p.x > low.x && p.x < high.x && p.z > low.z && p.z < high.z)
        return 1;
    return 0;
}
