#include "macros.h"

typedef enum {
    STATE_MENU,
    STATE_CRAFT,
        STATE_HELMET,
        STATE_CHESTPLATE,
        STATE_LEGGINS,
        STATE_BOOTS,
        STATE_SWORD,
        STATE_PICKAXE,
        STATE_AXE,
        STATE_BACKPACK,
    STATE_MINE,
        STATE_WOOD_MINE,
        STATE_IRON_MINE,
        STATE_DIAMONDS_MINE,
    STATE_FIGHT,
        STATE_BOSS,
            STATE_SAMURAI,
            STATE_MAGE,
            STATE_TANK,
            STATE_ASSASSIN,
            STATE_RANDOM_BOSS,
        STATE_EXPLORE_PLAINS,
        STATE_EXPLORE_CAVES,
    STATE_INVENTORY,
    STATE_GAMBA,
    STATE_BASE,
        STATE_VILLAGERS,
            STATE_RICH_VILLAGER,
            STATE_FARMER_VILLAGER,
            STATE_ADVENTURE_VILLAGER,
        STATE_SLEEP,
    STATE_SAVE_AND_LEAVE,
    STATE_LEAVE,
    STATE_SAVE,
    STATE_LOAD,
    STATE_ENTER_GAME,
    STATE_DEATH,
    STATE_ERR
} State;

typedef enum {
    F_STATE_MENU,
    F_STATE_RUN,
    F_STATE_ATTACK,
    F_STATE_TAME,
    F_STATE_LEAVE,
    F_STATE_WIN 
} Fighting_state;

typedef enum {
    I_HELMET,
    D_HELMET,
    I_CHESTPLATE,
    D_CHESTPLATE,
    I_LEGGINS,
    D_LEGGINS,
    I_BOOTS,
    D_BOOTS,
    I_SWORD,
    D_SWORD,
    I_PICKAXE,
    D_PICKAXE,
    I_AXE,
    D_AXE,
    BACKPACK,
    TOTAL_CRAFTING_ITEMS
} What_do_i_craft_please;

typedef enum {
    QUEST_NONE,
    QUEST_SAMURAI,
    QUEST_MAGE,
    QUEST_TANK,
    QUEST_ASSASIN,
    QUEST_DOG,
    TOTAL_QUESTS
} Quest;

typedef struct {
    Quest quest_enum;
    char * what_to_do;
    int reward_emeralds;
    char * name;
    int complete_or_nah;
} Whole_quest;


typedef struct {
    int bones;
	int leather;
	int wool;
	int wood;
	int iron;
	int diamonds;
} Crafting_materials;

typedef struct {
    What_do_i_craft_please Crafting_item_name;
    Crafting_materials needed_materials;
} Crafting_item;

Crafting_item recipe_book[] = {
    [0] =  { .Crafting_item_name = I_HELMET,       .needed_materials = { .iron = 5 } },      
    [1] =  { .Crafting_item_name = D_HELMET,       .needed_materials = { .diamonds = 5 } },  
    [2] =  { .Crafting_item_name = I_CHESTPLATE,   .needed_materials = { .iron = 8 } },      
    [3] =  { .Crafting_item_name = D_CHESTPLATE,   .needed_materials = { .diamonds = 8 } },  
    [4] =  { .Crafting_item_name = I_LEGGINS,      .needed_materials = { .iron = 7 } },      
    [5] =  { .Crafting_item_name = D_LEGGINS,      .needed_materials = { .diamonds = 7 } },  
    [6] =  { .Crafting_item_name = I_BOOTS,        .needed_materials = { .iron = 7 } },      
    [7] =  { .Crafting_item_name = D_BOOTS,        .needed_materials = { .diamonds = 7 } },
    [8] =  { .Crafting_item_name = I_SWORD,        .needed_materials = { .iron = 2, .wood = 1} },
    [9] =  { .Crafting_item_name = D_SWORD,        .needed_materials = { .diamonds = 2, .wood = 1} },
    [10] = { .Crafting_item_name = I_PICKAXE,      .needed_materials = { .iron = 3, .wood = 2} },
    [11] = { .Crafting_item_name = D_PICKAXE,      .needed_materials = { .diamonds = 3, .wood = 2} },
    [12] = { .Crafting_item_name = I_AXE,          .needed_materials = { .iron = 3, .wood = 2} },
    [13] = { .Crafting_item_name = D_AXE,          .needed_materials = { .diamonds = 3, .wood = 2} },
    [14] = { .Crafting_item_name = BACKPACK,       .needed_materials = {.leather = 5} }
};  


typedef struct {
    char P_name[32];
    int no_of_TANKs_defeated;
    int no_of_SAMURAI_defeated;
    int no_of_MAGES_defeated;
    int no_of_ASSASSIN_defeated;
	float player_hp_fighting;
	int bones;
	int leather;
	int wool;
	int wood;
	int iron;
	int diamonds;
    int emeralds;
	int i_helmet;
	int d_helmet;
	int i_chestplate;
	int d_chestplate;
	int i_leggings;
	int d_leggings; 
	int i_boots;
	int d_boots;
	int d_sword; 
	int i_sword;
	int i_pickaxe;
	int d_pickaxe;
	int i_axe;
	int d_axe;
    int backpack;
	int pet_doggos;
    float attack_dmg;
    float protection_armor;
    int call_of_the_night;
    Fighting_state current_F_state;
    State current_status;
    Quest active_quest;
    int quest_complete_or_nah;
} Materials;

typedef struct {
    const char * name;
    int running_resistance;
    int hitting_resistance;
    float hp_mon;
    float max_hp;
    float attack_dmg;
    int xtra_accuracy;
    //void (*print_monster)();
    Crafting_materials loottable;
    int emerald_drop;
    bool double_fight;
} Monster;






















Materials materials = {
    .P_name = "unnamed one",
    .no_of_TANKs_defeated = 0,
    .no_of_SAMURAI_defeated = 0,
    .no_of_MAGES_defeated = 0,
    .no_of_ASSASSIN_defeated = 0,
    .player_hp_fighting = 10.0f,
    .bones = 0,
    .leather = 0,
    .wool = 0,
    .wood = 0,
    .iron = 0,
    .diamonds = 0,
    .emeralds = 0,
    .i_helmet = 0,
    .d_helmet = 0,
    .i_chestplate = 0,
    .d_chestplate = 0,
    .i_leggings = 0,
    .d_leggings = 0,
    .i_boots = 0,
    .d_boots = 0,
    .d_sword = 0,
    .i_sword = 0,
    .i_pickaxe = 0,
    .d_pickaxe = 0,
    .i_axe = 0,
    .d_axe = 0,
    .backpack = 0,
    .pet_doggos = 0,
    .attack_dmg = BAREHANDED_DMG,
    .protection_armor = 0.0f,
    .call_of_the_night = 5,
    .current_F_state = F_STATE_MENU,
    .current_status = STATE_MENU,
    .active_quest = QUEST_NONE,
    .quest_complete_or_nah = 0
};


Monster zombie = {
    .hp_mon = 8.0f,
    .max_hp = 8.0f,
    .running_resistance = 6,
    .name = "Zombie",
    .attack_dmg = 1.0f,
    .xtra_accuracy = 1,
    .hitting_resistance = 3,
    .loottable = { .iron = 1 },
    //.print_monster = print_zom,
    .emerald_drop = 2
};

Monster skeleton = {
    .hp_mon = 5.0f,
    .max_hp = 5.0f,
    .running_resistance = 7,
    .name = "Skeleton",
    .attack_dmg = 2.0f,
    .xtra_accuracy = 1,
    .hitting_resistance = 4,
    .loottable = { .bones = 2 },
    //.print_monster = print_skel,
    .emerald_drop = 2
};

Monster sheep ={
    .hp_mon = 3.0f,
    .max_hp = 3.0f,
    .running_resistance = 1,
    .name = "Sheep",
    .attack_dmg = 0.1f,
    .hitting_resistance = 3,
    .loottable = { .wool = 1 },
    //.print_monster = print_sheep,
    .emerald_drop = 0
};

Monster wolf ={
    .hp_mon = 5.0f,
    .max_hp = 5.0f,
    .running_resistance = 3,                
    .name = "Wolf",
    .attack_dmg = 0.5f,
    .hitting_resistance = 4,
    .loottable = { .bones = 1 },
    //.print_monster = print_wolf,
    .emerald_drop = 1
};

Monster bat = {
    .hp_mon = 2.5f,
    .max_hp = 2.5f,
    .running_resistance = 1,
    .name = "bat",
    .attack_dmg = 0.2f,
    .hitting_resistance = 6,
    .loottable = {},
    //.print_monster = print_bat_png,
    .emerald_drop = 1
};

Monster Creeper = { //dies at monster attack
    .hp_mon = 5.0f,
    .max_hp = 5.0f,
    .running_resistance = 6,
    .name = "Creeper",
    .attack_dmg = 5.0f,
    .xtra_accuracy = -3,
    .hitting_resistance = 3,
    .loottable = { .diamonds = 1 },
    //.print_monster = print_creeper_png,
    .emerald_drop = 2
};

Monster double_zombie = {
    .hp_mon = 16.0f,
    .max_hp = 16.0f,
    .running_resistance = 6,
    .name = "Horde of Zombies",
    .attack_dmg = 1.0f,
    .xtra_accuracy = 1,
    .hitting_resistance = 3,
    .loottable = { .iron = 2 },
    //.print_monster = print_zom,
    .emerald_drop = 4,
    .double_fight = true
};

Monster double_skeleton = {
    .hp_mon = 10.0f,
    .max_hp = 10.0f,
    .running_resistance = 7,
    .name = "Horde of Skeletons",
    .attack_dmg = 2.0f,
    .xtra_accuracy = 1,
    .hitting_resistance = 4,
    .loottable = { .bones = 4 },
    //.print_monster = print_skel,
    .emerald_drop = 4,
    .double_fight = true    
};

Whole_quest quest_book[] = {
    [0] = { .name = "No Quest",              .quest_enum = QUEST_NONE,       .what_to_do = "do nothing ig?",                                                  .reward_emeralds = 0},
    [1] = { .name = "Defeat the SAMURAI",    .quest_enum = QUEST_SAMURAI,    .what_to_do = "You must defeat the SAMURAI boss (FIGHT > BOSS > SAMURAI)",       .reward_emeralds = QUEST_REWARD_FOR_BOSS},
    [2] = { .name = "Defeat the MAGE",       .quest_enum = QUEST_MAGE,       .what_to_do = "You must defeat the MAGE boss (FIGHT > BOSS > MAGE)",             .reward_emeralds = QUEST_REWARD_FOR_BOSS},
    [3] = { .name = "Defeat the TANK",       .quest_enum = QUEST_TANK,       .what_to_do = "You must defeat the TANK boss (FIGHT > BOSS > TANK)",             .reward_emeralds = QUEST_REWARD_FOR_BOSS},
    [4] = { .name = "Defeat the ASSASSIN",   .quest_enum = QUEST_ASSASIN,    .what_to_do = "You must defeat the ASSASIN boss (FIGHT > BOSS > ASSASIN)",       .reward_emeralds = QUEST_REWARD_FOR_BOSS},
    [5] = { .name = "Tame a wild wolf",      .quest_enum = QUEST_DOG,        .what_to_do = "You must tame a wild wolf using a bone (FIGHT > EXPLORE PLAINS)", .reward_emeralds = QUEST_REWARD_FOR_BOSS/2}
};