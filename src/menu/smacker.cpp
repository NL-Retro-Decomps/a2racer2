// smacker.cpp: Smacker video playback (C:\work\winlib\Smacker.cpp).
// COMPILED BY: vc50sp1
#include <ddraw.h>
#include "com.h"

#pragma auto_inline(off)

struct Smack {
    unsigned long version;       // +0x00
    unsigned long width;         // +0x04
    unsigned long height;        // +0x08
    unsigned long frames;        // +0x0c
    char pad10[0x58];
    unsigned long new_palette;   // +0x68
    unsigned char palette[772];  // +0x6c
    unsigned long frame_num;     // +0x370
};

struct SurfaceC;
struct SurfaceMethods {
    void *slots[5];
    long (__stdcall *Blt)(SurfaceC *self, void *to, SurfaceC *from, void *part, unsigned long flags, void *effects); // +0x14
};
struct SurfaceC {
    SurfaceMethods *lpVtbl;
};
struct Rect {
    long left, top, right, bottom;
};

extern "C" __declspec(dllimport) unsigned char __stdcall SmackSoundUseDirectSound(void *ds);
extern "C" __declspec(dllimport) void __stdcall SmackColorRemap(Smack *s, void *pal, unsigned long count, unsigned long flags);
extern "C" __declspec(dllimport) void __stdcall SmackNextFrame(Smack *s);
extern "C" __declspec(dllimport) unsigned long __stdcall SmackWait(Smack *s);
extern "C" __declspec(dllimport) void __stdcall SmackToBuffer(Smack *s, unsigned long left, unsigned long top, unsigned long pitch, unsigned long destheight, void *buf, unsigned long flags);
extern "C" __declspec(dllimport) unsigned long __stdcall SmackDoFrame(Smack *s);
extern "C" __declspec(dllimport) void __stdcall SmackClose(Smack *s);
extern "C" __declspec(dllimport) Smack *__stdcall SmackOpen(const char *name, unsigned long flags, long extrabufs);

void set_palette(unsigned char *entries, int from, int count);
void *lock_surface(SurfaceC *surface);
void unlock_surface(SurfaceC *surface, void *data);
void restore_surface(SurfaceC *surface);
const char *dd_error(long result);
void flip();
int is_key_down(int key);

struct SmackerKey {
    int key;
    int type;
};

// GLOBAL: MENU 0x445518
extern SmackerKey smacker_keys[20];
// GLOBAL: MENU 0x4455b8
extern Smack *smack_handle;
// GLOBAL: MENU 0x4455bc
extern int smacker_ready;
// GLOBAL: MENU 0x4455c0
extern int smacker_paused;
// GLOBAL: MENU 0x4455c4
extern int smacker_playing;
// GLOBAL: MENU 0x4455c8
extern int smacker_frame_count;
// GLOBAL: MENU 0x44f648
extern unsigned char *palette_entries;
// GLOBAL: MENU 0x43ff54
extern SurfaceC *third_surface;
// GLOBAL: MENU 0x43ff70
extern SurfaceC *front_buffer;
// GLOBAL: MENU 0x436b4c
extern unsigned long display_width;
// GLOBAL: MENU 0x436b50
extern unsigned long display_height;

#define SMACKER_FILE "C:\\work\\winlib\\Smacker.cpp"

void clear_smacker_keys();
void set_smacker_key(int type, int key);
void check_smacker_keys();

// FUNCTION: MENU 0x416ab0
int init_smacker(void *ds)
{
    if (smacker_ready)
        return 0;
    if (ds) {
        if (!SmackSoundUseDirectSound(ds))
            fatal_error(" %s(%d) : failed to set directsound for smacker", SMACKER_FILE, 60);
    } else {
        if (!SmackSoundUseDirectSound(0))
            fatal_error(" %s(%d) : failed to set directsound for smacker", SMACKER_FILE, 65);
    }
    clear_smacker_keys();
    set_smacker_key(1, 0x1b);
    set_smacker_key(1, 0x0d);
    set_smacker_key(1, 0x20);
    set_smacker_key(1, 0x01);
    smacker_ready = 1;
    return 0;
}

// FUNCTION: MENU 0x416b40
void update_smacker_palette(int remap)
{
    if (!remap) {
        for (int i = 0; i < 256; i++) {
            palette_entries[i * 4] = smack_handle->palette[i * 3] << 2;
            palette_entries[i * 4 + 1] = smack_handle->palette[i * 3 + 1] << 2;
            palette_entries[i * 4 + 2] = smack_handle->palette[i * 3 + 2] << 2;
        }
        set_palette(palette_entries, 0, 256);
    } else {
        SmackColorRemap(smack_handle, palette_entries, 256, 3);
    }
}

// FUNCTION: MENU 0x416be0
void next_smacker_frame()
{
    if (smack_handle->frame_num == smack_handle->frames - 1) {
        smacker_playing = 0;
        return;
    }
    SmackNextFrame(smack_handle);
    check_smacker_keys();
    int frame = smacker_frame_count;
    if (~frame & smacker_playing & 1) {
        while (SmackWait(smack_handle) && smacker_playing && !smacker_paused)
            check_smacker_keys();
    }
}

// FUNCTION: MENU 0x416c60
int play_smacker_loop(int x, int y, int w, int h, int remap)
{
    Rect src, dst;
    smacker_frame_count = 0;
    src.left = 0;
    src.top = 0;
    src.bottom = smack_handle->height;
    src.right = smack_handle->width;
    dst.left = x;
    dst.top = y;
    dst.bottom = h;
    dst.right = w;
    while (smacker_playing) {
        if (smack_handle->new_palette)
            update_smacker_palette(remap);
        void *buf = lock_surface(third_surface);
        SmackToBuffer(smack_handle, 0, 0, display_width, display_height, buf, 0);
        SmackDoFrame(smack_handle);
        unlock_surface(third_surface, buf);
        restore_surface(front_buffer);
        long result = front_buffer->lpVtbl->Blt(front_buffer, &dst, third_surface, &src, 0x1000000, 0);
        if (result)
            fatal_error(" %s(%d) : blitting error (%s).", SMACKER_FILE, 218, dd_error(result));
        next_smacker_frame();
        flip();
        smacker_frame_count++;
    }
    if (smacker_frame_count & 1)
        flip();
    return 0;
}

// FUNCTION: MENU 0x416dc0
void check_smacker_keys()
{
    for (int i = 0; i < 20; i++) {
        if (smacker_keys[i].key != -1 && is_key_down(smacker_keys[i].key)) {
            switch (smacker_keys[i].type) {
            case 1:
                smacker_playing = 0;
                return;
            case 2:
                smacker_paused = !smacker_paused;
                return;
            default:
                while (is_key_down(smacker_keys[i].key))
                    ;
                break;
            }
        }
    }
}

// FUNCTION: MENU 0x416e30
int play_smacker(const char *name, int x, int y, int w, int h, int unused, int remap)
{
    if (!smacker_ready)
        fatal_error(" %s(%d) : (playing_smacker) Smacker is not initialised", SMACKER_FILE, 274);
    smack_handle = SmackOpen(name, 0xfe000, -1);
    if (!smack_handle) {
        trace("failed to open smacker file(%s)\n", name);
        return 0;
    }
    if (w == -1)
        w = smack_handle->width;
    if (h == -1)
        h = smack_handle->height;
    if (x == -1)
        x = (int)(display_width - w) / 2;
    if (y == -1)
        y = (int)(display_height - h) / 2;
    if (x < 0 || y < 0 || w <= 0 || h <= 0)
        fatal_error(" %s(%d) : x or y is not on the screen (%d,%d) or illegal size (%d,%d).", SMACKER_FILE, 300, x, y, w, h);
    if ((unsigned long)(x + w) > display_width || (unsigned long)(y + h) > display_height)
        fatal_error(" %s(%d) : the smacker is bigger than the screen size (%d,%d,%d,%d).", SMACKER_FILE, 306, x, y, w, h);
    smacker_playing = 1;
    smacker_paused = 0;
    if ((unsigned long)w == smack_handle->width && (unsigned long)h == smack_handle->height)
        play_smacker_loop(x, y, w, h, remap);
    else
        play_smacker_loop(x, y, w, h, remap);
    trace("closing smacker\n");
    SmackClose(smack_handle);
    trace("closing smacker done\n");
    return 0;
}

// FUNCTION: MENU 0x416fa0
int find_free_smacker_key()
{
    for (int i = 0; i < 20; i++) {
        if (smacker_keys[i].key == -1)
            return i;
    }
    return -1;
}

// FUNCTION: MENU 0x416fc0
void clear_smacker_keys()
{
    for (int i = 0; i < 20; i++)
        smacker_keys[i].key = -1;
}

// FUNCTION: MENU 0x416fe0
void set_smacker_key(int type, int key)
{
    if (type <= 0 || type > 2) {
        fatal_error(" %s(%d) : (set_smacker_key) Unknow keytype (%d).", SMACKER_FILE, 375, type);
        return;
    }
    int i = find_free_smacker_key();
    if (i != -1) {
        smacker_keys[i].key = key;
        smacker_keys[i].type = type;
    } else {
        fatal_error(" %s(%d) : (set_smacker_key) No free key availible max. : %d.", SMACKER_FILE, 371, 20);
    }
}
