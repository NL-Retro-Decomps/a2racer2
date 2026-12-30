// sprite.cpp: pictures in memory (C:\work\winlib\Sprite.cpp).
// COMPILED BY: vc50sp1
#include <io.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40ddf0
void *lock_surface_pitch(void *surface, long *pitch);
// FUNCTION: MENU 0x40df10
void unlock_surface(void *surface, void *data);
// FUNCTION: MENU 0x40df80
void *create_surface(int width, int height);
// FUNCTION: MENU 0x4185a0
unsigned long palette_color(unsigned long colour, int bits);
// FUNCTION: MENU 0x418750
void put_color(unsigned long colour, int bits, void *to);
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long result);
extern void *(__stdcall *global_alloc)(int flags, int size);

struct Track {
    void *data;              // +0x00
    void *surface;           // +0x04
    long pitch;              // +0x08
    int height;              // +0x0c
    int f10, f14;
    int kind;                // +0x18
    int f1c;
};
extern Track *track_data;
extern int tracks_ready2;
extern int tracks_ready;
extern int track_count;
extern int image_memory;
extern int f_4eff84;
extern int f_4eff8c;
extern int f_4eacbc;
extern unsigned long f_4eac14;
extern unsigned long key_colour;

#define SPRITE "C:\\work\\winlib\\Sprite.cpp"

// FUNCTION: MENU 0x4141c0
int alloc_mem_images(int n, int kind)
{
    if (n <= 0)
        return 2000;
    track_count = n;
    track_data = (Track *)global_alloc(0x40, n * sizeof(Track));
    if (!track_data)
        return 2000;
    switch (kind) {
    case 2:
    case 4:
        break;
    default:
        fatal_error(" %s(%d) : alloc_mem_images : unkown alloc type %d\n", SPRITE, 226, kind);
    }
    for (int i = 0; i < track_count; i++) {
        track_data[i].data = 0;
        track_data[i].kind = kind;
        track_data[i].f1c = 0;
    }
    tracks_ready2 = 1;
    return 0;
}

struct ColorKey {
    unsigned long low, high;
};
struct ImageSurface;
struct ImageSurfaceMethods {
    void *slots[29];
    long (__stdcall *SetColorKey)(ImageSurface *self, unsigned long flags, ColorKey *key); // +0x74
};
struct ImageSurface {
    ImageSurfaceMethods *lpVtbl;
};

// FUNCTION: MENU 0x414270
int alloc_mem_image(int i)
{
    int width, height;
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", SPRITE, 278, i);
    if (track_data[i].pitch <= 0)
        fatal_error(" %s(%d) : illegal mem_xsize ( %d ) = %d\n", SPRITE, 282, i, track_data[i].pitch);
    if (track_data[i].height <= 0)
        fatal_error(" %s(%d) : illegal mem_ysize ( %d ) = %d\n", SPRITE, 285, i, track_data[i].height);
    height = track_data[i].height;
    width = track_data[i].pitch;
    int size = width * height;
    switch (track_data[i].kind) {
    case 4: {
        if (size <= 0)
            fatal_error(" %s(%d) : error illegal mem image size %d (%d,%d)\n", SPRITE, 295, size, width, height);
        void *data = global_alloc(0x40, size);
        Track *track = &track_data[i];
        track->data = data;
        if (!track_data[i].data)
            return 2000;
        track_data[i].f1c = 1;
        return 0;
    }
    case 2: {
        if (f_4eff84) {
            track_data[i].surface = create_surface(width, height);
            if (!f_4eff8c)
                return 2000;
        } else {
            track_data[i].surface = create_surface(width, height);
            if (!track_data[i].surface)
                return 2000;
        }
        ColorKey key;
        switch (f_4eacbc) {
        default:
            key.low = key.high = palette_color(key_colour, 8);
            break;
        case 4:
            key.low = key.high = palette_color(f_4eac14, 24);
            break;
        case 0:
            key.low = key.high = key_colour;
            break;
        }
        ImageSurface *surface = (ImageSurface *)track_data[i].surface;
        long result = surface->lpVtbl->SetColorKey(surface, 8, &key);
        if (result)
            fatal_error(" %s(%d) : failed to set color key(%s)\n", SPRITE, 333, dd_error(result));
        break;
    }
    default:
        fatal_error(" %s(%d) : illegal alloc type %d for mem image #%d\n", SPRITE, 338, track_data[i].kind, i);
        return 0;
    }
    track_data[i].f1c = 1;
    return 0;
}

void crt_free(void *p);
struct IUnknown_ {
    virtual long __stdcall QueryInterface(void *iid, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// FUNCTION: MENU 0x414480
int free_mem_image(int i)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", SPRITE, 346, i);
    switch (track_data[i].kind) {
    case 2:
        if (track_data[i].f1c) {
            track_data[i].f1c = 0;
            ((IUnknown_ *)track_data[i].surface)->Release();
        }
        break;
    case 4:
        if (track_data[i].f1c) {
            track_data[i].f1c = 0;
            crt_free(track_data[i].data);
        }
        break;
    default:
        fatal_error(" %s(%d) : illegal alloc type %d for mem image #%d\n", SPRITE, 363, track_data[i].kind, i);
    }
    return 0;
}

// FUNCTION: MENU 0x414540
int lock_mem_image(int i, long *pitch)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", SPRITE, 404, i);
    if (track_data[i].kind == 2) {
        track_data[i].data = lock_surface_pitch(track_data[i].surface, pitch);
        return 0;
    }
    *pitch = track_data[i].pitch;
    return 0;
}

// FUNCTION: MENU 0x4145b0
int unlock_mem_image(int i)
{
    if (i < 0 || i >= track_count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", SPRITE, 427, i);
    if (track_data[i].kind == 2)
        unlock_surface(track_data[i].surface, track_data[i].data);
    return 0;
}

// FUNCTION: MENU 0x414600
int load_images(const char *name, const char *index_name, const int *list)
{
    int x, y, i, image;
    long pitch, offset;
    unsigned char *row;
    short n;
    if (tracks_ready) {
        FILE *file = fopen(name, "rb");
        if (!file)
            return 1000;
        FILE *index = fopen(index_name, "rb");
        if (!index) {
            fclose(file);
            return 1000;
        }
        image_memory = 0;
        for (i = 0; list[i] >= 0; i++) {
            fseek(index, list[i] * 4 - 2, SEEK_SET);
            if (ferror(index))
                fatal_error("%s(%d) : index file seek error (probably wrong index %d)", SPRITE, 479, list[image]);
            fread(&offset, 1, 4, index);
            if (ferror(index)) {
                fclose(file);
                return 1001;
            }
            fseek(file, offset, SEEK_SET);
            if (ferror(file)) {
                fclose(file);
                return 1001;
            }
            image = list[i];
            fread(&track_data[image].pitch, 1, 2, file);
            fread(&track_data[image].height, 1, 2, file);
            fread(&n, 1, 2, file);
            track_data[image].f10 = n;
            fread(&n, 1, 2, file);
            track_data[image].f14 = n;
            image_memory += track_data[image].height * track_data[image].pitch;
            alloc_mem_image(image);
            lock_mem_image(image, &pitch);
            row = (unsigned char *)track_data[image].data;
            switch (f_4eacbc) {
            case 4:
                trace("converting from 24 to 16 bits\n");
                for (y = 0; y < track_data[image].height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < track_data[image].pitch; x++) {
                        unsigned char r, g, b;
                        fread(&r, 1, 1, file);
                        fread(&g, 1, 1, file);
                        fread(&b, 1, 1, file);
                        *to++ = palette_color((unsigned long)r | ((g | (unsigned long)b << 8) << 8), 24);
                    }
                    row += pitch;
                }
                break;
            case 1:
                trace("converting to 16 bits\n");
                for (y = 0; y < track_data[image].height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < track_data[image].pitch; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        *to++ = palette_color(c, 8);
                    }
                    row += pitch;
                }
                break;
            case 2:
                trace("converting to 24 bits\n");
                for (y = 0; y < track_data[image].height; y++) {
                    unsigned char *to = row;
                    for (x = 0; x < track_data[image].pitch; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        put_color(c, 8, to);
                        to += 3;
                    }
                    row += pitch;
                }
                break;
            case 0:
                trace("pf none\n");
                for (y = 0; y < track_data[image].height; y++) {
                    fread(row, 1, track_data[image].pitch, file);
                    row += pitch;
                }
                break;
            }
            unlock_mem_image(image);
        }
        fclose(index);
        fclose(file);
    }
    return 0;
}

// FUNCTION: MENU 0x414a90
int each_listed(const int *list)
{
    if (!tracks_ready)
        return 0;
    for (; *list >= 0; list++)
        free_mem_image(*list);
    return 0;
}

// FUNCTION: MENU 0x414ac0
int each_track()
{
    if (!tracks_ready)
        return 0;
    for (int i = 0; i < track_count; i++)
        free_mem_image(i);
    return 0;
}

// FUNCTION: MENU 0x414af0
int init_mem_images(const char *name, int flags)
{
    int x, y, i;
    long pitch;
    unsigned char *row;
    short count, width, height, from_x, from_y;
    FILE *file = fopen(name, "rb");
    if (!file)
        return 1000;
    rewind(file);
    fread(&count, 1, 2, file);
    track_count = count + 1;
    trace("%s maxmemimages = %d\n", name, track_count);
    int load;
    if ((flags & 1) == 1)
        load = 1;
    else
        load = 0;
    int kind = flags - load;
    if (alloc_mem_images(track_count, kind))
        return 2000;
    if (load) {
        tracks_ready = 1;
        trace("%s allocating images\n", name);
        for (i = 0; i < track_count; i++) {
            trace("%s allocating image %d\n", name, i);
            fread(&width, 1, 2, file);
            fread(&height, 1, 2, file);
            fread(&from_x, 1, 2, file);
            fread(&from_y, 1, 2, file);
            track_data[i].pitch = width;
            track_data[i].height = height;
            track_data[i].f10 = from_x;
            track_data[i].f14 = from_y;
            alloc_mem_image(i);
            lock_mem_image(i, &pitch);
            row = (unsigned char *)track_data[i].data;
            switch (f_4eacbc) {
            case 4:
                trace("converting from 24 to 16 bits\n");
                for (y = 0; y < track_data[i].height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < track_data[i].pitch; x++) {
                        unsigned char r, g, b;
                        fread(&r, 1, 1, file);
                        fread(&g, 1, 1, file);
                        fread(&b, 1, 1, file);
                        *to++ = palette_color((unsigned long)r | ((g | (unsigned long)b << 8) << 8), 24);
                    }
                    row += pitch;
                }
                break;
            case 1:
                for (y = 0; y < height; y++) {
                    unsigned short *to = (unsigned short *)row;
                    for (x = 0; x < width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        *to++ = palette_color(c, 8);
                    }
                    row += pitch;
                }
                break;
            case 2:
                for (y = 0; y < height; y++) {
                    unsigned char *to = row;
                    for (x = 0; x < width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        put_color(c, 8, to);
                        to += 3;
                    }
                    row += pitch;
                }
                break;
            case 0:
                for (y = 0; y < height; y++) {
                    fread(row, 1, width, file);
                    row += pitch;
                }
                break;
            }
            unlock_mem_image(i);
            if (ferror(file)) {
                tracks_ready = 0;
                fclose(file);
                return 1001;
            }
        }
        trace("%s allocating images done\n", name);
    } else if (tracks_ready2) {
        for (i = 0; i < track_count; i++) {
            track_data[i].data = 0;
            track_data[i].f1c = 0;
            track_data[i].kind = kind;
        }
    }
    fclose(file);
    tracks_ready = 1;
    return 0;
}
