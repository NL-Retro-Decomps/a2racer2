// sound.cpp: DirectSound buffers and playback (C:\work\winlib\Sound.cpp).
// COMPILED BY: vc50sp1
#include <string.h>
#include "com.h"

struct WaveFormat {
    unsigned short tag;      // +0x00
    unsigned short channels; // +0x02
    unsigned long rate;      // +0x04
    unsigned long bytes_a_second; // +0x08
    unsigned short block;    // +0x0c
    unsigned short bits;     // +0x0e
};
struct BufferDescription {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long bytes;     // +0x08
    unsigned long reserved;  // +0x0c
    WaveFormat *format;      // +0x10
};

struct SoundBuffer_;
struct SoundBufferMethods {
    long (__stdcall *QueryInterface)(SoundBuffer_ *self, const GUID_ &id, void **out); // +0x00
    unsigned long (__stdcall *AddRef)(SoundBuffer_ *self);
    unsigned long (__stdcall *Release)(SoundBuffer_ *self);                      // +0x08
    void *slots0c[3];
    long (__stdcall *GetVolume)(SoundBuffer_ *self, long *volume);               // +0x18
    void *slot1c;
    long (__stdcall *GetFrequency)(SoundBuffer_ *self, unsigned long *hz);       // +0x20
    long (__stdcall *GetStatus)(SoundBuffer_ *self, unsigned long *status);      // +0x24
    void *slot28;
    long (__stdcall *Lock)(SoundBuffer_ *self, unsigned long from, unsigned long bytes, void **p1, unsigned long *n1, void **p2, unsigned long *n2, unsigned long flags); // +0x2c
    long (__stdcall *Play)(SoundBuffer_ *self, unsigned long a, unsigned long b, unsigned long flags); // +0x30
    long (__stdcall *SetCurrentPosition)(SoundBuffer_ *self, unsigned long position); // +0x34
    long (__stdcall *SetFormat)(SoundBuffer_ *self, const WaveFormat *format);   // +0x38
    long (__stdcall *SetVolume)(SoundBuffer_ *self, long volume);                // +0x3c
    long (__stdcall *SetPan)(SoundBuffer_ *self, long pan);                      // +0x40
    long (__stdcall *SetFrequency)(SoundBuffer_ *self, unsigned long hz);        // +0x44
    long (__stdcall *Stop)(SoundBuffer_ *self);                                  // +0x48
    long (__stdcall *Unlock)(SoundBuffer_ *self, void *p1, unsigned long n1, void *p2, unsigned long n2); // +0x4c
};
struct SoundBuffer_ {
    SoundBufferMethods *lpVtbl;
};
struct DirectSound_;
struct DirectSoundMethods {
    void *slots00[2];
    unsigned long (__stdcall *Release)(DirectSound_ *self);                      // +0x08
    long (__stdcall *CreateSoundBuffer)(DirectSound_ *self, const BufferDescription *d, SoundBuffer_ **buffer, void *outer); // +0x0c
    void *slots10[1];
    long (__stdcall *DuplicateSoundBuffer)(DirectSound_ *self, SoundBuffer_ *src, SoundBuffer_ **dst); // +0x14
    long (__stdcall *SetCooperativeLevel)(DirectSound_ *self, void *window, unsigned long level); // +0x18
};
struct DirectSound_ {
    DirectSoundMethods *lpVtbl;
};
struct Sample {
    char name[40];           // +0x00
    SoundBuffer_ *buffer;    // +0x28
    SoundBuffer_ *buffer3d;  // +0x2c
    int used;                // +0x30
    int in_3d;               // +0x34
    int f38;                 // +0x38
    int f3c;
};
struct SoundCard {
    GUID_ id;                // +0x00
    char description[100];   // +0x10
    char module[100];        // +0x74
};
struct SoundFormat {
    int rate, bits, stereo, block;
};

extern int sound_ready;
extern int sample_count;
extern Sample *samples;
extern DirectSound_ *direct_sound;
extern SoundBuffer_ *primary_buffer;
extern const GUID_ iid_3d_buffer;
extern int f_4eac58;
extern int f_4eac5c;
extern int f_4eac60;
extern int f_4eac64;
extern int sound_card_next;
extern int sound_card_count;
extern int sound_cards_allocated;
extern SoundCard *sound_cards;
extern int sb16_card;
extern int second_sound_card;
extern void *di_window;
extern SoundFormat sound_formats[14];
extern int (__stdcall *virtual_free)(void *data, int size, int type);
extern void *(__stdcall *global_alloc)(int flags, int size);

// FUNCTION: MENU 0x4258b0
int compare_names(const char *a, const char *b);
typedef int (__stdcall *enumerate_callback)();
// FUNCTION: MENU 0x415160
int __stdcall sound_card_found(GUID_ *id, const char *description, const char *module, void *context);
long __stdcall DirectSoundEnumerateA(enumerate_callback callback, void *context);
extern "C" long __stdcall DirectSoundCreate(const GUID_ *id, DirectSound_ **sound, void *outer);

#pragma auto_inline(off)

// FUNCTION: MENU 0x414f90
const char *ds_error(long result)
{
    switch (result) {
    case (long)0x8878000a:
        return "request failed because resources (like priority level) were already allocated";
    case (long)0x88780064:
        return "specified format is not supported";
    case (long)0x88780032:
        return "this function is not valid for the current state of the object";
    case (long)0x88780078:
        return "no sound driver is installed/available";
    case (long)0x80040110:
        return "object doesn't support aggregation";
    case (long)0x8007000e:
        return "not enough memory free for the direct sound subsystem";
    case (long)0x80070057:
        return "invalid parameters passed to this function";
    case (long)0x80004001:
        return "this function is not supported at this time";
    case (long)0x88780046:
        return "caller doesn't have the priority level needed for this function";
    case (long)0x887800aa:
        return "unitialized error ; call the initialize function first";
    default:
        return "error unidentified";
    }
}

// FUNCTION: MENU 0x4150e0
int alloc_sound_cards(int n)
{
    if (!sound_cards_allocated) {
        sound_cards = (SoundCard *)global_alloc(0x40, n * sizeof(SoundCard));
        if (!sound_cards) {
            fatal_error(" %s(%d) : not enough memory to retrieve driver info\n");
            return 2000;
        }
        sound_card_count = n;
        sound_card_next = 0;
        sound_cards_allocated = 1;
    }
    return 0;
}

// FUNCTION: MENU 0x415140
int next_sound_card()
{
    if (sound_card_next < sound_card_count)
        return sound_card_next++;
    return -1;
}

// What DirectSoundEnumerate calls for each card.
// FUNCTION: MENU 0x415160
int __stdcall sound_card_found(GUID_ *id, const char *description, const char *module, void *context)
{
    int i = next_sound_card();
    if (i == -1)
        return 0;
    trace("%s, %s\n", description, module);
    strcpy(sound_cards[i].description, description);
    strcpy(sound_cards[i].module, module);
    if (!compare_names(module, "SB16.VXD")) {
        trace("sb16 driver found %d\n", i);
        sb16_card = i;
    }
    char *extension = strrchr(module, '.');
    if (extension && !compare_names(extension, ".VXD")) {
        trace("secondary driver found %d\n", i);
        second_sound_card = i;
    }
    if (id)
        sound_cards[i].id = *id;
    return 1;
}

// FUNCTION: MENU 0x415280
int find_sound_cards()
{
    int result = alloc_sound_cards(20);
    if (result)
        return result;
    DirectSoundEnumerateA((enumerate_callback)sound_card_found, 0);
    return 0;
}

// FUNCTION: MENU 0x4152a0
int create_primary(int rate, int bits, int block, int stereo)
{
    WaveFormat format;
    BufferDescription d;
    long result;
    memset(&format, 0, sizeof(format));
    format.tag = 1;
    format.channels = stereo ? 2 : 1;
    format.rate = rate;
    format.block = block;
    format.bytes_a_second = rate * block;
    format.bits = bits;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 1;
    d.bytes = 0;
    d.format = 0;
    result = direct_sound->lpVtbl->CreateSoundBuffer(direct_sound, &d, &primary_buffer, 0);
    if (result) {
        trace(" %s(%d) : error creating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 199, ds_error(result));
        return 11002;
    }
    result = primary_buffer->lpVtbl->SetFormat(primary_buffer, &format);
    if (result) {
        trace(" %s(%d) : error setting format (%s)\n", "C:\\work\\winlib\\Sound.cpp", 204, ds_error(result));
        return 11002;
    }
    result = primary_buffer->lpVtbl->Play(primary_buffer, 0, 0, 1);
    if (result)
        fatal_error(" %s(%d) : error starting primary sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 214, ds_error(result));
    return 0;
}

// FUNCTION: MENU 0x4153e0
SoundBuffer_ *create_buffer(int bytes, int rate, int bits, int block, int stereo)
{
    WaveFormat format;
    BufferDescription d;
    SoundBuffer_ *buffer;
    memset(&format, 0, sizeof(format));
    format.tag = 1;
    format.channels = stereo ? 2 : 1;
    format.rate = rate;
    format.block = block;
    format.bytes_a_second = rate * block;
    format.bits = bits;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 0xe0;
    d.bytes = bytes;
    d.format = &format;
    long result = direct_sound->lpVtbl->CreateSoundBuffer(direct_sound, &d, &buffer, 0);
    if (result)
        fatal_error(" %s(%d) : error creating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 291, ds_error(result));
    return buffer;
}

// FUNCTION: MENU 0x4154b0
int create_3d_buffer(SoundBuffer_ **buffer, SoundBuffer_ **buffer3d, int bytes, int rate, int bits, int block, int stereo)
{
    WaveFormat format;
    BufferDescription d;
    long result;
    memset(&format, 0, sizeof(format));
    format.tag = 1;
    format.channels = stereo ? 2 : 1;
    format.rate = rate;
    format.block = block;
    format.bytes_a_second = rate * block;
    format.bits = bits;
    memset(&d, 0, sizeof(d));
    d.size = sizeof(d);
    d.flags = 0xb8;
    d.bytes = bytes;
    d.format = &format;
    result = direct_sound->lpVtbl->CreateSoundBuffer(direct_sound, &d, buffer, 0);
    if (result)
        fatal_error(" %s(%d) : error creating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 322, ds_error(result));
    result = (*buffer)->lpVtbl->QueryInterface(*buffer, iid_3d_buffer, (void **)buffer3d);
    if (result)
        fatal_error(" %s(%d) : error creating 3d sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 326, ds_error(result));
    return 0;
}

// FUNCTION: MENU 0x4155b0
SoundBuffer_ *duplicate_buffer(SoundBuffer_ *buffer)
{
    SoundBuffer_ *copy;
    long result = direct_sound->lpVtbl->DuplicateSoundBuffer(direct_sound, buffer, &copy);
    if (result)
        fatal_error(" %s(%d) : error duplicating sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 340, ds_error(result));
    return copy;
}

// FUNCTION: MENU 0x4155f0
int is_sample_playing(int sample)
{
    unsigned long status;
    if (!sound_ready)
        return 0;
    if (sample < 0 || sample > sample_count)
        fatal_error(" %s(%d) : illegal sound buffer index %d [0..%d]\n", "C:\\work\\winlib\\Sound.cpp", 367, sample, sample_count);
    if (!samples[sample].used)
        return 0;
    long result = samples[sample].buffer->lpVtbl->GetStatus(samples[sample].buffer, &status);
    if (result)
        fatal_error(" %s(%d) : getting sound status failed %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 375, sample, ds_error(result));
    if ((status & 1) == 1)
        return 1;
    return 0;
}

// FUNCTION: MENU 0x415690
int stop_sample(int sample)
{
    unsigned long status;
    if (!sound_ready)
        return 0;
    if (sample < 0 || sample > sample_count)
        fatal_error(" %s(%d) : illegal sound buffer index %d [0..%d]\n", "C:\\work\\winlib\\Sound.cpp", 482, sample, sample_count);
    if (!samples[sample].used)
        return 0;
    long result = samples[sample].buffer->lpVtbl->GetStatus(samples[sample].buffer, &status);
    if (result)
        fatal_error(" %s(%d) : getting sound status failed %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 490, sample, ds_error(result));
    if ((status & 1) != 1)
        return 0;
    result = samples[sample].buffer->lpVtbl->Stop(samples[sample].buffer);
    if (result)
        fatal_error(" %s(%d) : error releasing sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 498, ds_error(result));
    result = samples[sample].buffer->lpVtbl->SetCurrentPosition(samples[sample].buffer, 0);
    if (result)
        fatal_error(" %s(%d) : error releasing sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 501, ds_error(result));
    return 1;
}

// FUNCTION: MENU 0x4157a0
int stop_all_sounds()
{
    if (!sound_ready)
        return 0;
    for (int i = 0; i < sample_count; i++)
        if (samples[i].used)
            stop_sample(i);
    return 0;
}

// FUNCTION: MENU 0x4157f0
int free_samples()
{
    if (!sound_ready)
        return 0;
    stop_all_sounds();
    for (int i = 0; i < sample_count; i++) {
        if (samples[i].used) {
            if (samples[i].in_3d == 1)
                samples[i].buffer3d->lpVtbl->Release(samples[i].buffer3d);
            samples[i].buffer->lpVtbl->Release(samples[i].buffer);
            samples[i].used = 0;
            samples[i].f38 = 0;
        }
    }
    return 0;
}

// FUNCTION: MENU 0x415880
int find_sample(const char *name, int unused, int from, int playing)
{
    for (int i = from; i < sample_count; i++)
        if (samples[i].used && !compare_names(samples[i].name, name) && (!playing || !is_sample_playing(i)))
            return i;
    return -1;
}

// FUNCTION: MENU 0x4158f0
int find_free_sample(int in_3d)
{
    for (int i = 0; i < sample_count; i++) {
        if (samples[i].in_3d == in_3d && !samples[i].used)
            return i;
        trace("%d used %d\n", i, samples[i].used);
    }
    return -1;
}

// FUNCTION: MENU 0x415950
int drop_sample(int keep)
{
    int best = 0;
    if (!keep)
        best = 1;
    for (int i = 0; i < sample_count; i++)
        if (i != best && i != keep && samples[i].f38 < samples[best].f38)
            best = i;
    trace("deleting %d\n", best);
    long result = samples[best].buffer->lpVtbl->Stop(samples[best].buffer);
    if (result)
        fatal_error(" %s(%d) : error releasing sound buffer (%s)\n", "C:\\work\\winlib\\Sound.cpp", 677, ds_error(result));
    samples[best].buffer->lpVtbl->Release(samples[best].buffer);
    samples[best].used = 0;
    samples[best].f38 = 0;
    return best;
}

// FUNCTION: MENU 0x415a20
void exit_sound()
{
    if (sound_ready) {
        free_samples();
        direct_sound->lpVtbl->Release(direct_sound);
        virtual_free(samples, 0, 2);
        sound_ready = 0;
        f_4eac58 = 0;
        f_4eac5c = 0;
        f_4eac60 = 0;
        f_4eac64 = 0;
    }
}

// FUNCTION: MENU 0x415a70
int try_format(int n, int format)
{
    long result;
    find_sound_cards();
    if (sound_ready)
        return 0;
    if (!f_4eac58) {
        if (sb16_card != -1) {
            trace("Attempting to use sb16 driver\n");
            result = DirectSoundCreate(&sound_cards[sb16_card].id, &direct_sound, 0);
            if (result) {
                trace(" %s(%d) : error creating sound object (%s)\n", "C:\\work\\winlib\\Sound.cpp", 811, ds_error(result));
                return 11001;
            }
            f_4eac58 = 1;
            trace("Attempting to use sb16 driver succesful\n");
        } else if (second_sound_card != -1) {
            trace("Attempting to use secondary driver\n");
            result = DirectSoundCreate(&sound_cards[second_sound_card].id, &direct_sound, 0);
            if (result) {
                trace(" %s(%d) : error creating sound object (%s)\n", "C:\\work\\winlib\\Sound.cpp", 820, ds_error(result));
                return 11001;
            }
            f_4eac58 = 1;
            trace("Attempting to use secondary (unknown) driver succesful\n");
        } else {
            trace("Using default driver\n");
            result = DirectSoundCreate(0, &direct_sound, 0);
            if (result) {
                trace(" %s(%d) : error creating sound object (%s)\n", "C:\\work\\winlib\\Sound.cpp", 828, ds_error(result));
                return 11001;
            }
            f_4eac58 = 1;
            trace("Default driver init failure : No sound\n");
        }
    }
    if (!f_4eac5c) {
        result = direct_sound->lpVtbl->SetCooperativeLevel(direct_sound, di_window, 3) != 0;
        if (result) {
            trace(" %s(%d) : error setting the coop level (%s)\n", "C:\\work\\winlib\\Sound.cpp", 839, ds_error(result));
            return 11001;
        }
        f_4eac5c = 1;
    }
    if (!f_4eac60) {
        samples = (Sample *)global_alloc(0x40, n * sizeof(Sample));
        if (!samples)
            fatal_error(" %s(%d) : not enough memory to create sound buffers\n", "C:\\work\\winlib\\Sound.cpp", 847);
        f_4eac60 = 1;
    }
    sample_count = n;
    for (int i = 0; i < n; i++) {
        samples[i].used = 0;
        samples[i].f38 = 0;
        samples[i].in_3d = 0;
    }
    if (format < 0 || format >= 14)
        fatal_error(" %s(%d) : error illegal sound mode selected\n");
    if (format != 14 && !f_4eac64) {
        if (create_primary(sound_formats[format].rate, sound_formats[format].bits, sound_formats[format].block, sound_formats[format].stereo))
            return 11002;
        trace("setting sound format %dHz %dbits %s\n", sound_formats[format].rate, sound_formats[format].bits, sound_formats[format].stereo ? "STEREO" : "MONO");
        f_4eac64 = 1;
    }
    sound_ready = 1;
    return 0;
}

// FUNCTION: MENU 0x415d10
int set_sample_volume(int sample, int volume)
{
    if (sound_ready) {
        if (sample < 0 || sample > sample_count)
            fatal_error(" %s(%d) : sound buffer index illegal %d\n", "C:\\work\\winlib\\Sound.cpp", 1091, sample);
        if (samples[sample].used) {
            if (volume < -10000 || volume > -100)
                fatal_error(" %s(%d) : attempt at setting buffer %d to illegal volume %dDb\n", "C:\\work\\winlib\\Sound.cpp", 1101, sample, volume);
            long result = samples[sample].buffer->lpVtbl->SetVolume(samples[sample].buffer, volume);
            if (result)
                fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1105, sample, ds_error(result));
        }
    }
    return 0;
}

struct FILE_;
extern "C" unsigned int __cdecl fread(void *to, unsigned int size, unsigned int count, FILE_ *file);
// FUNCTION: MENU 0x4166f0
int seek_resource(FILE_ *file, long offset, int from);
// FUNCTION: MENU 0x416850
FILE_ *open_resource(const char *name);
// FUNCTION: MENU 0x4169c0
void close_resource(FILE_ *file);

// FUNCTION: MENU 0x415e60
int load_sample_data(int sample, FILE_ *file, int bytes, int offset)
{
    void *p1, *p2;
    unsigned long n1, n2;
    if (offset != -1 && seek_resource(file, offset, 0))
        return 1001;
    long result = samples[sample].buffer->lpVtbl->Lock(samples[sample].buffer, 0, bytes, &p1, &n1, &p2, &n2, 1);
    if (result)
        fatal_error(" %s(%d) : error locking sound buffer (%d) (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1258, sample, ds_error(result));
    if (n1 > 0 && fread(p1, n1, 1, file) != 1)
        return 1001;
    if (n2 > 0 && fread(p2, n2, 1, file) != 1)
        return 1001;
    result = samples[sample].buffer->lpVtbl->Unlock(samples[sample].buffer, p1, n1, p2, n2);
    if (result)
        fatal_error(" %s(%d) : error unlocking sound buffer (%d) (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1277, sample, ds_error(result));
    return 0;
}

struct WavHeader {
    char pad00[0x16];
    short channels;          // +0x16
    int rate;                // +0x18
    char pad1c[4];
    short block;             // +0x20
    short bits;              // +0x22
    char pad24[4];
    int bytes;               // +0x28
};

// FUNCTION: MENU 0x415fa0
int load_sample(const char *name, int sample)
{
    WavHeader header;
    if (sound_ready) {
        FILE_ *file = open_resource(name);
        if (!file) {
            trace("[%s]\n", name);
            return 1000;
        }
        if (fread(&header, sizeof(header), 1, file) != 1) {
            close_resource(file);
            return 1001;
        }
        int bytes = header.bytes;
        int stereo = header.channels > 1;
        trace("file        : %s\n", name);
        trace("bufferlength:%d\n", bytes);
        trace("samplerate  :%d\n", header.rate);
        trace("bpps        :%d\n", header.bits);
        trace("align       :%d stereo %d\n", header.block, stereo);
        samples[sample].f3c = bytes;
        if (!samples[sample].in_3d) {
            samples[sample].buffer = create_buffer(bytes, header.rate, header.bits, header.block, stereo);
            if (!samples[sample].buffer)
                return 2000;
        } else {
            if (create_3d_buffer(&samples[sample].buffer, &samples[sample].buffer3d, bytes, header.rate, header.bits, header.block, stereo))
                return 2000;
        }
        load_sample_data(sample, file, bytes, sizeof(header));
        close_resource(file);
    }
    return 0;
}

// FUNCTION: MENU 0x416130
int play_sample(const char *name, int flags)
{
    int i, first, playing;
    if (!sound_ready)
        return -1;
    i = find_sample(name, 0, 0, 0);
    if (i == -1) {
        i = find_free_sample(0);
        if (i == -1)
            i = drop_sample(-1);
        trace("new buffer used %d\n", i);
        if (load_sample(name, i))
            return -1;
        samples[i].used = 1;
        strcpy(samples[i].name, name);
    } else {
        first = i;
        playing = 1;
        if (is_sample_playing(i)) {
            i = find_sample(name, 0, i + 1, playing);
            if (i == -1) {
                i = find_free_sample(0);
                if (i == -1)
                    i = drop_sample(first);
                playing = 0;
            }
        }
        if (!playing) {
            if (i == first)
                fatal_error(" %s(%d) : duplicate buffers\n", "C:\\work\\winlib\\Sound.cpp", 1425);
            trace("duplicate used %d\n", i);
            samples[i].used = 1;
            strcpy(samples[i].name, name);
            samples[i].buffer = duplicate_buffer(samples[first].buffer);
        }
    }
    if (flags & 4) {
        samples[i].f38 = 1000000;
        flags -= 4;
    } else
        samples[i].f38++;
    if (!is_sample_playing(i)) {
        long result = samples[i].buffer->lpVtbl->Play(samples[i].buffer, 0, 0, flags);
        if (result)
            fatal_error(" %s(%d) : error playing sound %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1445, i, ds_error(result));
    }
    trace("playing %s buffer %d\n", name, i);
    return i;
}

// FUNCTION: MENU 0x415dd0
long get_sample_volume(int sample)
{
    long volume;
    if (!sound_ready)
        return 0;
    if (sample < 0 || sample > sample_count)
        fatal_error(" %s(%d) : sound buffer index illegal %d\n", "C:\\work\\winlib\\Sound.cpp", 1133, sample);
    if (!samples[sample].used)
        return 0;
    long result = samples[sample].buffer->lpVtbl->GetVolume(samples[sample].buffer, &volume);
    if (result)
        fatal_error(" %s(%d) : sound buffer index illegal %d (%s)\n", "C:\\work\\winlib\\Sound.cpp", 1142, sample, ds_error(result));
    return volume;
}
