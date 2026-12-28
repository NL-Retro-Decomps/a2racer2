// slotio.cpp: save-slot bounds checks and SLOTS.RAS load/save.
#include <string.h>

#pragma auto_inline(off)

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *out, const char *fmt, ...);

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x4012d0
int file_exists(const char *name);
// FUNCTION: MENU 0x401320
int read_file(void *buf, int size, const char *name);
// FUNCTION: MENU 0x4013d0
int write_file(void *buf, int size, const char *name);

#pragma pack(push, 1)
struct HighscoreEntry {
    char name[10];           // +0x00 (0x43ec81)
    int time;                // +0x0a (0x43ec8b -> wait 0x43ec8a is +0x09! Let's check!)
};
struct RacerScore {
    unsigned char flag;      // +0x00
    char name[9];            // +0x01
    int time;                // +0x0a -> 14 bytes!
};
struct SaveSlot {
    int f00;                 // +0x00 (0x43ec28)
    int order;               // +0x04 (0x43ec2c)
    char name[10];           // +0x08 (0x43ec30)
    int car;                 // +0x12 (0x43ec3a)
    int etappe;              // +0x16 (0x43ec3e)
    int f1a;                 // +0x1a (0x43ec42)
    int money;               // +0x1e (0x43ec46)
    unsigned char device;    // +0x22 (0x43ec4a)
    int upgrades[6];         // +0x23 (0x43ec4b)
    int keys[6];             // +0x3b (0x43ec63)
    int sensitivity;         // +0x53 (0x43ec7b)
    unsigned char max_etappe; // +0x57 (0x43ec7f)
    RacerScore highscores[8][4]; // +0x58 (0x43ec80)
};
#pragma pack(pop)

void calc_racer_total(int slot, char *name, int *time, int *flag);
void insert_highscore_entry(RacerScore *scores, int idx);

// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[9];
extern int active_slot;
void reset_slot(int slot);

// FUNCTION: MENU 0x40b060
unsigned char check_highscore_etappe(unsigned char i, const char *file, int line);
// FUNCTION: MENU 0x40b090
unsigned char check_highscore_place(unsigned char i, const char *file, int line);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);

// FUNCTION: MENU 0x40a6e0
void calc_racer_total(int slot, char *name, int *total_time, int *car_out)
{
    int max_e = save_slots[check_slot(__FILE__, 71, slot)].etappe;
    *total_time = 0;
    for (int e = 1; e < max_e + 1; e++) {
        for (int p = 0; p < 4; p++) {
            if (!strcmp(name, save_slots[check_slot(__FILE__, 83, slot)]
                                  .highscores[check_highscore_etappe(e, __FILE__, 83)]
                                             [check_highscore_place(p, __FILE__, 83)]
                                  .name)) {
                *total_time += save_slots[check_slot(__FILE__, 88, slot)]
                                   .highscores[check_highscore_etappe(e, __FILE__, 88)]
                                              [check_highscore_place(p, __FILE__, 88)]
                                   .time;
            }
        }
    }
    *car_out = 0;
    for (int p2 = 0; p2 < 4; p2++) {
        if (!strcmp(name, save_slots[check_slot(__FILE__, 100, slot)]
                              .highscores[check_highscore_etappe(max_e, __FILE__, 100)]
                                         [check_highscore_place(p2, __FILE__, 100)]
                              .name)) {
            *car_out = save_slots[check_slot(__FILE__, 105, slot)]
                           .highscores[check_highscore_etappe(max_e, __FILE__, 105)]
                                      [check_highscore_place(p2, __FILE__, 105)]
                           .flag;
        }
    }
}

// FUNCTION: MENU 0x40a970
void insert_highscore_entry(RacerScore *scores, int idx)
{
    int pos = -1;
    if (idx < 0 || idx >= 4)
        fatal_error("%s (%d) Illegal index for highscore index! \nIndex was: %d", __FILE__, 127, idx);
    for (int i = 0; i < 4; i++) {
        int t = save_slots[check_slot(__FILE__, 134, active_slot)]
                    .highscores[check_highscore_etappe(0, __FILE__, 134)]
                               [check_highscore_place(i, __FILE__, 134)]
                    .time;
        if (scores[idx].time < t) {
            pos = i;
            break;
        }
    }
    if (pos == -1)
        return;
    for (int j = 3; j > pos; j--) {
        save_slots[check_slot(__FILE__, 156, active_slot)]
            .highscores[check_highscore_etappe(0, __FILE__, 156)]
                       [check_highscore_place(j, __FILE__, 156)]
            .flag = save_slots[check_slot(__FILE__, 156, active_slot)]
                        .highscores[check_highscore_etappe(0, __FILE__, 156)]
                                   [check_highscore_place(j - 1, __FILE__, 156)]
                        .flag;
        strcpy(save_slots[check_slot(__FILE__, 157, active_slot)]
                   .highscores[check_highscore_etappe(0, __FILE__, 157)]
                              [check_highscore_place(j, __FILE__, 157)]
                   .name,
               save_slots[check_slot(__FILE__, 157, active_slot)]
                   .highscores[check_highscore_etappe(0, __FILE__, 157)]
                              [check_highscore_place(j - 1, __FILE__, 157)]
                   .name);
        save_slots[check_slot(__FILE__, 158, active_slot)]
            .highscores[check_highscore_etappe(0, __FILE__, 158)]
                       [check_highscore_place(j, __FILE__, 158)]
            .time = save_slots[check_slot(__FILE__, 158, active_slot)]
                        .highscores[check_highscore_etappe(0, __FILE__, 158)]
                                   [check_highscore_place(j - 1, __FILE__, 158)]
                        .time;
    }
    save_slots[check_slot(__FILE__, 163, active_slot)]
        .highscores[check_highscore_etappe(0, __FILE__, 163)]
                   [check_highscore_place(pos, __FILE__, 163)]
        .flag = scores[idx].flag;
    strcpy(save_slots[check_slot(__FILE__, 164, active_slot)]
               .highscores[check_highscore_etappe(0, __FILE__, 164)]
                          [check_highscore_place(pos, __FILE__, 164)]
               .name,
           scores[idx].name);
    save_slots[check_slot(__FILE__, 165, active_slot)]
        .highscores[check_highscore_etappe(0, __FILE__, 165)]
                   [check_highscore_place(pos, __FILE__, 165)]
        .time = scores[idx].time;
}

// FUNCTION: MENU 0x40aeb0
void sort_slot_highscores()
{
    int flag;
    int time;
    char name[10];
    RacerScore scores[4];
    for (int i = 0; i < 3; i++) {
        wsprintfA(name, "racer %d", i + 1);
        calc_racer_total(active_slot, name, &time, &flag);
        scores[i].flag = (unsigned char)flag;
        strcpy(scores[i].name, name);
        scores[i].time = time;
    }
    strcpy(name, save_slots[check_slot(__FILE__, 200, active_slot)].name);
    calc_racer_total(active_slot, name, &time, &flag);
    scores[3].flag = (unsigned char)flag;
    strcpy(scores[3].name, name);
    scores[3].time = time;
    for (int j = 0; j < 4; j++) {
        save_slots[check_slot(__FILE__, 212, active_slot)]
            .highscores[check_highscore_etappe(0, __FILE__, 212)]
                       [check_highscore_place(j, __FILE__, 212)]
            .time = 0x0fffffff;
    }
    for (int k = 0; k < 4; k++)
        insert_highscore_entry(scores, k);
}

// FUNCTION: MENU 0x40a6a0
int count_used_slots()
{
    int n = 0;
    for (int i = 0; i < 9; i++) {
        if (save_slots[check_slot(__FILE__, 45, i)].f00)
            n++;
    }
    return n;
}

// FUNCTION: MENU 0x40b060
unsigned char check_highscore_etappe(unsigned char i, const char *file, int line)
{
    if (i >= 8)
        fatal_error("%s (%d) (Highscores) Incorrect index etappe:%d ", file, line, i);
    return i;
}

// FUNCTION: MENU 0x40b090
unsigned char check_highscore_place(unsigned char i, const char *file, int line)
{
    if (i >= 4)
        fatal_error("%s (%d) (Highscores) Incorrect index place:%d ", file, line, i);
    return i;
}

// FUNCTION: MENU 0x40b0c0
int check_key(const char *file, int line, int key)
{
    if (key < 0 || key >= 6)
        fatal_error("%s(%d) Incorrect key:%d", file, line, key);
    return key;
}

// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot)
{
    if (slot < 0 || slot >= 9)
        fatal_error("%s(%d) Incorrect slot index:%d", file, line, slot);
    return slot;
}

// FUNCTION: MENU 0x40b120
void save_slot()
{
    trace("\n%s(%d): Entry save_slot\n", __FILE__, 386);
    if (write_file(save_slots, sizeof(save_slots), "SLOTS.RAS"))
        fatal_error("%s(%d): save_slot():\n Failed writing %s.\n", __FILE__, 391, "SLOTS.RAS");
}

// FUNCTION: MENU 0x40b170
void load_slot()
{
    trace("\n%s(%d): Entry load_slot", __FILE__, 408);
    if (!file_exists("SLOTS.RAS"))
        fatal_error("%s(%d): load_slot():\n File %s does not exist.\n", __FILE__, 413, "SLOTS.RAS");
    if (read_file(save_slots, sizeof(save_slots), "SLOTS.RAS"))
        fatal_error("%s(%d): load_slot():\n Error reading save games.\n", __FILE__, 419);
}

extern int start_budget;

// FUNCTION: MENU 0x40b1f0
void reset_slot(int slot)
{
    check_slot(__FILE__, 438, slot);
    if (start_budget == -1)
        fatal_error("%s (%d) Start budget not initted yet!", __FILE__, 443);
    save_slots[check_slot(__FILE__, 446, slot)].f00 = 0;
    save_slots[check_slot(__FILE__, 447, slot)].car = 0;
    save_slots[check_slot(__FILE__, 448, slot)].etappe = 0;
    save_slots[check_slot(__FILE__, 449, slot)].f1a = 0;
    save_slots[check_slot(__FILE__, 450, slot)].name[0] = 0;
    save_slots[check_slot(__FILE__, 451, slot)].order = 0;
    save_slots[check_slot(__FILE__, 452, slot)].money = start_budget;
    save_slots[check_slot(__FILE__, 453, slot)].device = 0;
    save_slots[check_slot(__FILE__, 454, slot)].upgrades[0] = 0;
    save_slots[check_slot(__FILE__, 455, slot)].upgrades[1] = 0;
    save_slots[check_slot(__FILE__, 456, slot)].upgrades[2] = 0;
    save_slots[check_slot(__FILE__, 457, slot)].upgrades[3] = 0;
    save_slots[check_slot(__FILE__, 458, slot)].upgrades[4] = 0;
    save_slots[check_slot(__FILE__, 459, slot)].upgrades[5] = 0;
    save_slots[check_slot(__FILE__, 462, slot)].keys[0] = 0x25;
    save_slots[check_slot(__FILE__, 463, slot)].keys[1] = 0x27;
    save_slots[check_slot(__FILE__, 464, slot)].keys[2] = 0x26;
    save_slots[check_slot(__FILE__, 465, slot)].keys[3] = 0x28;
    save_slots[check_slot(__FILE__, 466, slot)].keys[4] = 0x11;
    save_slots[check_slot(__FILE__, 467, slot)].keys[5] = 0x12;
    save_slots[check_slot(__FILE__, 469, slot)].sensitivity = 50;
    save_slots[check_slot(__FILE__, 472, slot)].max_etappe = 0;
    for (int e = 0; e < 8; e++) {
        for (int p = 0; p < 4; p++) {
            save_slots[check_slot(__FILE__, 478, slot)]
                .highscores[check_highscore_etappe(e, __FILE__, 478)]
                           [check_highscore_place(p, __FILE__, 478)]
                .flag = 0;
            save_slots[check_slot(__FILE__, 479, slot)]
                .highscores[check_highscore_etappe(e, __FILE__, 479)]
                           [check_highscore_place(p, __FILE__, 479)]
                .name[0] = 0;
            save_slots[check_slot(__FILE__, 480, slot)]
                .highscores[check_highscore_etappe(e, __FILE__, 480)]
                           [check_highscore_place(p, __FILE__, 480)]
                .time = 0;
        }
    }
}

// FUNCTION: MENU 0x40b6c0
void init_slots()
{
    trace("\n%s(%d) Entry init_slots", __FILE__, 500);
    active_slot = 0;
    if (!file_exists("SLOTS.RAS")) {
        for (int i = 0; i < 9; i++)
            reset_slot(i);
        save_slot();
    } else
        load_slot();
}

// FUNCTION: MENU 0x40b710
int find_newest_slot()
{
    int best_order = -1;
    int best = 0;
    for (int i = 0; i < 9; i++) {
        if (save_slots[check_slot(__FILE__, 542, i)].order > best_order) {
            best = i;
            best_order = save_slots[check_slot(__FILE__, 547, i)].order;
        }
    }
    return best;
}

// FUNCTION: MENU 0x40b780
void shift_slot_order(int slot)
{
    check_slot(__FILE__, 572, slot);
    for (int i = 0; i < 9; i++) {
        if (slot < save_slots[check_slot(__FILE__, 579, i)].order)
            save_slots[check_slot(__FILE__, 581, i)].order--;
    }
}

// FUNCTION: MENU 0x40b7f0
void delete_slot(int slot)
{
    check_slot(__FILE__, 599, slot);
    shift_slot_order(slot);
    reset_slot(slot);
}

// FUNCTION: MENU 0x40b820
void touch_slot(int slot)
{
    save_slots[check_slot(__FILE__, 623, slot)].order = save_slots[check_slot(__FILE__, 623, find_newest_slot())].order + 1;
}
