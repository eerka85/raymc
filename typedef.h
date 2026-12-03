#include "macros.h"

typedef struct {
    const char *label;
} Choice;

typedef struct {
    const char *main_label;
    Choice     choices[NO_OF_CREATED_CHOICES];
    int        total;
    int        pos_menu;
} Menu;

typedef struct {
    int position;
    State result_state;
} MenuMap;

typedef struct {
    const char *main_label;
    int        min;
    int        max;
    int        pos_menu;
} Slider;

Menu main_menu = {
    "main menu",
    { {"0. LEAVE"}, {"1. CRAFT"}, {"2. MINE"}, {"3. FIGHT"}, {"4. INVENTORY"}, {"5. BASE"} },
    6,
    0 //pos
};
MenuMap MAP_main_menu[] = {
    {0, STATE_SAVE_AND_LEAVE},
    {1, STATE_CRAFT},
    {2, STATE_MINE},
    {3, STATE_FIGHT},
    {4, STATE_INVENTORY},
    {5, STATE_BASE},
    {STATE_THAT_IM_IN_RN, STATE_MENU}
};

Menu craft_menu = {
    "crafting table",
    { {"0. LEAVE"}, {"1. HELMET (5 iron/dia)"}, {"2. CHESTPLATE (8 iron/dia)"}, {"3. LEGGINS (7 iron/dia)"}, {"4. BOOTS (4 iron/dia)"}, {"5. SWORD (2 iron/dia) + (1 wood)"}, {"6. PICKAXE (3 iron/dia) + (2 wood)"}, {"7. AXE (3 iron/dia) + (2 wood)"}, {"8. BACKPACK (5 leather)"} },
    9,
    0 //pos
};
MenuMap MAP_craft_menu[] = {
    {0, STATE_MENU},
    {1, STATE_HELMET},
    {2, STATE_CHESTPLATE},
    {3, STATE_LEGGINS},
    {4, STATE_BOOTS},
    {5, STATE_SWORD},
    {6, STATE_PICKAXE},
    {7, STATE_AXE},
    {8, STATE_BACKPACK},
    {STATE_THAT_IM_IN_RN, STATE_CRAFT}
};

Menu mine_menu = {
    "mining menu",
    { {"0. BACK"}, {"1. MINING WOOD"}, {"2. MINING IRON"}, {"3. MINING DIAMONDS"} },
    4,
    0 //pos
};
MenuMap MAP_mine_menu[] = {
    {0, STATE_MENU},
    {1, STATE_WOOD_MINE},
    {2, STATE_IRON_MINE},
    {3, STATE_DIAMONDS_MINE},
    {STATE_THAT_IM_IN_RN, STATE_MINE}
};

Menu fighting_menu = {
    "fighting menu",
    { {"0. BACK"}, {"1. BOSS FIGHT"}, {"2. EXPLORE (plains)"}, {"3. EXPLORE (caves)"}},
    4,
    0 //pos
};
MenuMap MAP_fighting_menu[] = {
    {0, STATE_MENU},
    {1, STATE_BOSS},
    {2, STATE_EXPLORE_PLAINS},
    {3, STATE_EXPLORE_CAVES},
    {STATE_THAT_IM_IN_RN, STATE_FIGHT}
};

Menu boss_menu = {
    "BOSS menu",
    { {"0. BACK"}, {"1. LEVEL - 1 Samurai"}, {"2. LEVEL - 2 Mage"}, {"3. LEVEL - 3 Tank"}, {"4. LEVEL - 4 Assasin"}, {"5. RANDOM LEVEL"} },
    6,
    0 //pos
};
MenuMap MAP_boss_menu[] = {
    {0, STATE_FIGHT},
    {1, STATE_SAMURAI},
    {2, STATE_MAGE},
    {3, STATE_TANK},
    {4, STATE_ASSASSIN},
    {5, STATE_RANDOM_BOSS},
    {STATE_THAT_IM_IN_RN, STATE_BOSS}
};

Menu base_menu = {
    "base menu",
    { {"0. BACK"}, {"1. VILLAGERS"}, {"2. PLAY DICE"}, {"3. SLEEP"} },
    4,
    0 //pos
};
MenuMap MAP_base_menu[] = {
    {0, STATE_MENU},
    {1, STATE_VILLAGERS},
    {2, STATE_GAMBA},
    {3, STATE_SLEEP},
    {STATE_THAT_IM_IN_RN, STATE_BASE}
};

Menu D_or_I_menu = {
    "base menu",
    { {"0. BACK"}, {"1. IRON"}, {"2. DIAMOND"} },
    3,
    0 //pos
};
Menu encounter_menu = {
    "what will you do?",
    { {"0. TRY TO RUN"}, {"1. ATTACK"}, {"2. TRY TO TAME WITH BONES"} },
    2,
    0
};
Menu start_tank_menu = {
    "Take a closer look?",
    { {"0. NAH (I'd win)"}, {"1. YEA"} },
    2,
    0
};
Menu tank_menu = {
    "Your turn - what will you do?",
    { {"1. ATTACK twice"}, {"2. try to DODGE and then ATTACK"}, {"3. PRAY"} },
    3,
    0
};
Menu samurai_PATAK = {
    "Your turn - what will you do?",
    { {"1. ATTACK"}, {"0. TRY TO ESCAPE"} },
    2,
    0
};
Menu samurai_BOSSS_attack = {
    "The samurai attacks - what will you do?",
    { {"1. TRY TO DODGE"}, {"0. BLOCK"} },
    2,
    0
};
Menu mage_at_or_leave = {
    "what will you do?",
    { {"1. ATTACK"}, {"0. TRY TO ESCAPE"} },
    2,
    0
};
Menu mage_attack_u = {
    "The mage is preparing his next attack!",
    { {"1. ATTACK"}, {"2. DODGE"}, {"3. DEFEND"} },
    3,
    0
};

Menu enter_game = {
    "MINECRAFT ADVENTURE IN C",
    { {"1. Start new game"}, {"2. Load existing game"}, {"3. Quit"} },
    3,
    0
};
MenuMap MAP_enter_game[] = {
    {0, STATE_MENU},
    {1, STATE_LOAD},
    {2, STATE_LEAVE},
    {STATE_THAT_IM_IN_RN, STATE_ENTER_GAME}
};

Menu save_and_leave_game = {
    "LEAVE GAME?",
    { {"1. Save and leave"}, {"2. leave"}, {"3. Go back"} },
    3,
    0
};
MenuMap MAP_save_and_leave_game[] = {
    {0, STATE_SAVE},
    {1, STATE_LEAVE},
    {2, STATE_MENU},
    {STATE_THAT_IM_IN_RN, STATE_SAVE_AND_LEAVE}
};

Menu dice_menu = {
    "PLAY DICE WITH VILLAGER FOR EMERALDS?",
    { {"1. YES"}, {"0. Go back"} },
    2,
    0
};
Menu assasin_decision = {
    "The assassin has lunged towards you, where will strike?",
    { {"1. LEFT"}, {"2. STRAIGHT"}, {"3. RIGHT"} },
    3,
    0
};

Menu villager_menu = {
    "Villagers welcome you to their village. Who will you go to?",
    { {"0. Go back"}, {"1. RICH VILLAGER"}, {"2. FARMER VILLAGER"}, {"3. ADVENTURE VILLAGER"} },
    4,
    0
};
MenuMap MAP_villager_menu[] = {
    {0, STATE_BASE},
    {1, STATE_RICH_VILLAGER},
    {2, STATE_FARMER_VILLAGER},
    {3, STATE_ADVENTURE_VILLAGER},
    {STATE_THAT_IM_IN_RN, STATE_VILLAGERS}
};

Menu rich_villager = {
    "Rich villager: Ill give you 1 diamond for 2 emeralds, how about it?",
    { {"1. Alright bet"}, {"2. He hell naw"} },
    2,
    0  
};

Menu farmer_villager = {
    "Farmer villager: Ill give you 1 bread (heals 2hp) for 1 emeralds, how about it?",
    { {"1. Alright bet"}, {"2. He hell naw"} },
    2,
    0  
};

Menu adventure_villager_do_you_want_a_quest = {
    "Adventure villager: Ah.. it looks like you dont have an active quest,\n would you be intrested in an adveture in exchange for a few emeralds?",
    { {"1. Alright bet"}, {"2. He hell naw"} },
    2,
    0  
};

Menu adventure_villager_do_you_accept = {
    "Will you accept this quest?",
    { {"1. Alright bet"}, {"2. He hell naw"} },
    2,
    0  
};

Menu adventure_villager_delete = {
    "Do you want to abandon quest?",
    { {"1. Yes"}, {"2. No, go back"} },
    2,
    0  
};

Slider how_many_emeralds = {
    .main_label = "How many emeralds do you want to bet",
    .min = 0,
    .max = 0,
    .pos_menu = 0
};

Menu whanna_continue = {
    .main_label = "do you want to try again?",
    .choices = { {"1. YES"}, {"2. NO"} },
    .total = 2,
    .pos_menu = 0
};

Menu whanna_sleep = {
    .main_label = "Would you like to sleep in my house for 1 emerald to skip the night?",
    .choices = { {"1. YES"}, {"2. NO"} },
    .total = 2,
    .pos_menu = 0
};

Menu no_save_file = {
    .main_label = "Cant find your name?",
    .choices = { {"1. START NEW GAME"}, {"2. TRY AGAIN"} },
    .total = 2,
    .pos_menu = 0
};