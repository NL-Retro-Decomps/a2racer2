// pal.cpp: the palette's entries (C:\work\winlib\Pal.cpp).
#include "com.h"

#pragma auto_inline(off)

struct IDirectDrawPalette_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual long __stdcall GetEntries(unsigned long flags, int from, int count, void *entries) = 0; // +0x10
    virtual void __stdcall m14() = 0;
    virtual long __stdcall SetEntries(unsigned long flags, int from, int count, void *entries) = 0; // +0x18
};
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long result);
extern IDirectDrawPalette_ *palette;
extern int palette_ready;
extern int no_palette;
extern unsigned char (*palette_entries)[4];
extern int display_bits;

struct PaletteDraw_ : IUnknown_ {
    virtual void __stdcall m0c() = 0;
    virtual void __stdcall m10() = 0;
    virtual long __stdcall CreatePalette(unsigned long flags, void *entries, IDirectDrawPalette_ **palette, void *outer) = 0; // +0x14
};
extern PaletteDraw_ *display_draw;

struct PaletteSurface_ : IUnknown_ {
    virtual void __stdcall m0c() = 0; virtual void __stdcall m10() = 0; virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0; virtual void __stdcall m1c() = 0; virtual void __stdcall m20() = 0;
    virtual void __stdcall m24() = 0; virtual void __stdcall m28() = 0; virtual void __stdcall m2c() = 0;
    virtual void __stdcall m30() = 0; virtual void __stdcall m34() = 0; virtual void __stdcall m38() = 0;
    virtual void __stdcall m3c() = 0; virtual void __stdcall m40() = 0; virtual void __stdcall m44() = 0;
    virtual void __stdcall m48() = 0; virtual void __stdcall m4c() = 0; virtual void __stdcall m50() = 0;
    virtual void __stdcall m54() = 0; virtual void __stdcall m58() = 0; virtual void __stdcall m5c() = 0;
    virtual void __stdcall m60() = 0; virtual void __stdcall m64() = 0; virtual void __stdcall m68() = 0;
    virtual void __stdcall m6c() = 0; virtual void __stdcall m70() = 0; virtual void __stdcall m74() = 0;
    virtual void __stdcall m78() = 0;
    virtual long __stdcall SetPalette(IDirectDrawPalette_ *palette) = 0;         // +0x7c
};
extern PaletteSurface_ *back_buffer;
extern PaletteSurface_ *front_buffer;
extern PaletteSurface_ *third_surface;
// FUNCTION: MENU 0x40df60
void restore_surface(PaletteSurface_ *surface);
extern "C" __declspec(dllimport) void *__stdcall LocalAlloc(unsigned int flags, unsigned int size);

void attach_palette(int focus);

// FUNCTION: MENU 0x418a70
int init_palette()
{
    if (!palette_ready) {
        palette_entries = (unsigned char (*)[4])LocalAlloc(0x40, 1024);
        if (!palette_entries)
            fatal_error(" %s(%d) : error not enough memory to allocate a palette\n", "C:\\work\\winlib\\Pal.cpp", 37);
        if (display_bits > 8) {
            trace(" %s(%d) : 16 bit screen mode -> ignore palette\n", "C:\\work\\winlib\\Pal.cpp", 42);
            no_palette = 1;
            return 0;
        }
        long result = display_draw->CreatePalette(0x44, palette_entries, &palette, 0);
        if (result)
            fatal_error(" %s(%d) : could not create a palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 49, dd_error(result));
        palette_ready = 1;
        attach_palette(0);
        attach_palette(1);
        attach_palette(2);
    }
    return 0;
}

// FUNCTION: MENU 0x418b40
void attach_palette(int focus)
{
    long result;
    if (no_palette)
        return;
    if (!palette_ready)
        fatal_error(" %s(%d) : palette was not initialized\n", "C:\\work\\winlib\\Pal.cpp", 91);
    switch (focus) {
    case 0:
        restore_surface(back_buffer);
        result = back_buffer->SetPalette(palette);
        if (result)
            fatal_error(" %s(%d) : could not set the palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 101, dd_error(result));
        break;
    case 1:
        restore_surface(front_buffer);
        result = front_buffer->SetPalette(palette);
        if (result)
            fatal_error(" %s(%d) : could not set the palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 110, dd_error(result));
        break;
    case 2:
        restore_surface(third_surface);
        result = third_surface->SetPalette(palette);
        if (result)
            fatal_error(" %s(%d) : could not set the palette (%s)\n", "C:\\work\\winlib\\Pal.cpp", 119, dd_error(result));
        break;
    default:
        fatal_error(" %s(%d) : unknown focus defined\n", "C:\\work\\winlib\\Pal.cpp", 123);
    }
}

// FUNCTION: MENU 0x418c60
int set_palette(void *entries, int from, int count)
{
    if (no_palette)
        return 0;
    if (!palette_ready)
        fatal_error(" %s(%d) : palette was not initialized\n", "C:\\work\\winlib\\Pal.cpp", 151);
    if (from < 0)
        fatal_error(" %s(%d) : illegal palette base entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 155, from);
    if (from + count < 0 || from + count > 256)
        fatal_error(" %s(%d) : trying to reference an illegal palette entry (%d)\n", "C:\\work\\winlib\\Pal.cpp", 158, from + count);
    long result = palette->SetEntries(0, from, count, entries);
    if (result)
        fatal_error(" %s(%d) : could set entries (%s)\n", "C:\\work\\winlib\\Pal.cpp", 162, dd_error(result));
    return 0;
}
