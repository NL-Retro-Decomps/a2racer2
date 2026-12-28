// ini_io.cpp: reading and writing game.ini, menu.ini, and raser.ini.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x410a10
void set_ini_filename(const char *name);
// FUNCTION: MENU 0x410ae0
void write_ini_value_setting(const char *section, const char *key, int value);
// FUNCTION: MENU 0x410b40
int read_ini_value_setting(const char *section, const char *key);
int check_slot(const char *file, int line, int slot);

#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x1e];
    int etappe;              // +0x1e (0x43ec3e - 0x43ec20)
    int f22;                 // +0x22
    int money;               // +0x26 (0x43ec46 - 0x43ec20)
    char pad2a[9];
    int damage;              // +0x33 (0x43ec53 - 0x43ec20)
    char pad37[0x218 - 0x37];
};
#pragma pack(pop)

extern int movies_size;
extern int movies_on;
extern int active_slot;
extern int start_budget;
extern SaveSlot save_slots[];

void read_menu_ini_a();
void read_menu_ini_b();
void write_ini_a();
void write_ini_b();
void write_ini_c();
void read_game_ini_a();
void read_game_ini_b();
void read_menu_ini_c();

// FUNCTION: MENU 0x401480
void read_movie_settings()
{
    set_ini_filename("raser.ini");
    movies_size = read_ini_value_setting("movies", "size");
    movies_on = read_ini_value_setting("movies", "on");
}

// FUNCTION: MENU 0x401a50
void write_player_money()
{
    set_ini_filename("game.ini");
    write_ini_value_setting("PLAYER", "money", save_slots[check_slot(__FILE__, 304, active_slot)].money);
}

// FUNCTION: MENU 0x401aa0
void write_active_save_game()
{
    set_ini_filename("menu.ini");
    write_ini_value_setting("PLAYER", "save_game", active_slot);
}

// FUNCTION: MENU 0x401ad0
void read_active_save_game()
{
    set_ini_filename("menu.ini");
    active_slot = read_ini_value_setting("PLAYER", "save_game");
    if (active_slot < 0 || active_slot >= 9)
        fatal_error("%s (%d) Error reading active save game!\n save game was: %d", __FILE__, 343, active_slot);
}

// FUNCTION: MENU 0x401c70
void write_player_etappe()
{
    set_ini_filename("game.ini");
    write_ini_value_setting("etappe", "etappe", save_slots[check_slot(__FILE__, 417, active_slot)].etappe);
}

// FUNCTION: MENU 0x401cc0
void write_all_game_settings()
{
    write_ini_a();
    write_ini_b();
    write_ini_c();
    write_player_money();
    write_player_etappe();
    write_active_save_game();
}

// FUNCTION: MENU 0x401ce0
void read_player_damage()
{
    set_ini_filename("game.ini");
    int dmg = read_ini_value_setting("PLAYER", "damage");
    save_slots[check_slot(__FILE__, 478, active_slot)].damage = dmg;
}

// FUNCTION: MENU 0x402390
void read_race_results()
{
    read_game_ini_a();
    read_game_ini_b();
    read_player_damage();
}

// FUNCTION: MENU 0x4023a0
int read_player_finished()
{
    set_ini_filename("game.ini");
    return read_ini_value_setting("PLAYER", "finished");
}

// FUNCTION: MENU 0x4023c0
void read_start_budget()
{
    set_ini_filename("menu.ini");
    start_budget = read_ini_value_setting("PLAYER", "start_budget");
    if (start_budget < 0 || start_budget >= 999999)
        fatal_error("%s (%d) Illegal value for start budget : %d", __FILE__, 668, start_budget);
}

// FUNCTION: MENU 0x402410
void read_all_menu_settings()
{
    read_menu_ini_a();
    read_menu_ini_b();
    read_start_budget();
    read_menu_ini_c();
}
