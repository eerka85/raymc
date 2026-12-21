#ifndef MENUS_H
#define MENUS_H

#include "typedef.h"
#include "macros.h"
#include <raylib.h>


typedef struct {
    const char *label;
} Choice;

typedef struct {
    int position;
    State result_state;
} MenuMap;

typedef struct {
    const char *main_label;
    Choice      choices[NO_OF_CREATED_CHOICES];
    Rectangle   buttons[NO_OF_CREATED_CHOICES + 1];
    int         total;
    int         pos_menu;
    MenuMap     menu_map[NO_OF_CREATED_CHOICES + 1];
} Menu;

typedef struct {
    const char *main_label;
    int         min;
    int         max;
    int         pos_menu;
} Slider;

Menu main_menu = {
    .main_label = "main menu",
    .choices = { {"0. LEAVE"}, {"1. CRAFT"}, {"2. MINE"}, {"3. FIGHT"}, {"4. INVENTORY"}, {"5. BASE"} },
    .total = 6,
    .menu_map = {
        {0, STATE_SAVE_AND_LEAVE},
        {1, STATE_CRAFT},
        {2, STATE_MINE},
        {3, STATE_FIGHT},
        {4, STATE_INVENTORY},
        {5, STATE_BASE},
        {STATE_THAT_IM_IN_RN, STATE_MENU}
    }
};

Menu craft_menu = {
    .main_label = "crafting table",
    .choices = { {"0. LEAVE"}, {"1. HELMET (5 iron/dia)"}, {"2. CHESTPLATE (8 iron/dia)"}, {"3. LEGGINS (7 iron/dia)"}, {"4. BOOTS (4 iron/dia)"}, {"5. SWORD (2 iron/dia) + (1 wood)"}, {"6. PICKAXE (3 iron/dia) + (2 wood)"}, {"7. AXE (3 iron/dia) + (2 wood)"}, {"8. BACKPACK (5 leather)"} },
    .total = 9,
    .menu_map = {
        [0] = {0, STATE_MENU},
        [1] = {1, STATE_HELMET},
        [2] = {2, STATE_CHESTPLATE},
        [3] = {3, STATE_LEGGINS},
        [4] = {4, STATE_BOOTS},
        [5] = {5, STATE_SWORD},
        [6] = {6, STATE_PICKAXE},
        [7] = {7, STATE_AXE},
        [8] = {8, STATE_BACKPACK},
        [9] = {STATE_THAT_IM_IN_RN, STATE_CRAFT}
    }
};

Menu mine_menu = {
    .main_label = "mining menu",
    .choices = { {"0. BACK"}, {"1. MINING WOOD"}, {"2. MINING IRON"}, {"3. MINING DIAMONDS"} },
    .total = 4,
    .menu_map = {
        [0] = {0, STATE_MENU},
        [1] = {1, STATE_WOOD_MINE},
        [2] = {2, STATE_IRON_MINE},
        [3] = {3, STATE_DIAMONDS_MINE},
        [4] = {STATE_THAT_IM_IN_RN, STATE_MINE}
    }
};

Menu fighting_menu = {
    .main_label = "fighting menu",
    .choices = { {"0. BACK"}, {"1. BOSS FIGHT"}, {"2. EXPLORE (plains)"}, {"3. EXPLORE (caves)"} },
    .total = 4,
    .menu_map = {
        [0] = {0, STATE_MENU},
        [1] = {1, STATE_BOSS},
        [2] = {2, STATE_EXPLORE_PLAINS},
        [3] = {3, STATE_EXPLORE_CAVES},
        [4] = {STATE_THAT_IM_IN_RN, STATE_FIGHT}
    }
};

Menu boss_menu = {
    .main_label = "BOSS menu",
    .choices = { {"0. BACK"}, {"1. LEVEL - 1 Samurai"}, {"2. LEVEL - 2 Mage"}, {"3. LEVEL - 3 Tank"}, {"4. LEVEL - 4 Assasin"}, {"5. RANDOM LEVEL"} },
    .total = 6,
    .pos_menu = 0,
    .menu_map = {
        [0] = {0, STATE_FIGHT},
        [1] = {1, STATE_SAMURAI},
        [2] = {2, STATE_MAGE},
        [3] = {3, STATE_TANK},
        [4] = {4, STATE_ASSASSIN},
        [5] = {5, STATE_RANDOM_BOSS},
        [6] = {STATE_THAT_IM_IN_RN, STATE_BOSS}
    }
};

Menu base_menu = {
    .main_label = "base menu",
    .choices = { {"0. BACK"}, {"1. VILLAGERS"}, {"2. PLAY DICE"}, {"3. SLEEP"} },
    .total = 4,
    .menu_map = {
        [0] = {0, STATE_MENU},
        [1] = {1, STATE_VILLAGERS},
        [2] = {2, STATE_GAMBA},
        [3] = {3, STATE_SLEEP},
        [4] = {STATE_THAT_IM_IN_RN, STATE_BASE}
    }
};

Menu D_or_I_menu = {
    .main_label = "base menu",
    .choices = { {"0. BACK"}, {"1. IRON"}, {"2. DIAMOND"} },
    .total = 3
};

Menu encounter_menu = {
    .main_label = "encounter menu",
    .choices = { {"0. TRY TO RUN"}, {"1. ATTACK"}, {"2. TRY TO TAME WITH BONES"} },
    .total = 3
};

Menu start_tank_menu = {
    .main_label = "start tank menu",
    .choices = { {"0. NAH (I'd win)"}, {"1. YEA"} },
    .total = 2
};

Menu tank_menu = {
    .main_label = "tank menu",
    .choices = { {"1. ATTACK twice"}, {"2. try to DODGE and then ATTACK"}, {"3. PRAY"} },
    .total = 3
};

Menu samurai_PATAK = {
    .main_label = "Your turn - what will you do?",
    .choices = { {"1. ATTACK"}, {"0. TRY TO ESCAPE"} },
    .total = 2
};

Menu samurai_BOSSS_attack = {
    .main_label = "The samurai attacks - what will you do?",
    .choices = { {"1. TRY TO DODGE"}, {"0. BLOCK"} },
    .total = 2
};

Menu mage_at_or_leave = {
    .main_label = "what will you do?",
    .choices = { {"1. ATTACK"}, {"0. TRY TO ESCAPE"} },
    .total = 2
};

Menu mage_attack_u = {
    .main_label = "The mage is preparing his next attack!",
    .choices = { {"1. ATTACK"}, {"2. DODGE"}, {"3. DEFEND"} },
    .total = 3
};

Menu enter_game = {
    .main_label = "MINECRAFT ADVENTURE IN C",
    .choices = { {"1. Start new game"}, {"2. Load existing game"}, {"3. Quit"} },
    .total = 3,
    .menu_map = {
        [0] = {0, STATE_MENU},
        [1] = {1, STATE_LOAD},
        [2] = {2, STATE_LEAVE},
        [3] = {STATE_THAT_IM_IN_RN, STATE_ENTER_GAME}
    }
};

Menu save_and_leave_game = {
    .main_label = "LEAVE GAME?",
    .choices = { {"1. Save and leave"}, {"2. leave"}, {"3. Go back"} },
    .total = 3,
    .menu_map = {
        [0] = {0, STATE_SAVE},
        [1] = {1, STATE_LEAVE},
        [2] = {2, STATE_MENU},
        [3] = {STATE_THAT_IM_IN_RN, STATE_SAVE_AND_LEAVE}
    }
};

Menu dice_menu = {
    .main_label = "PLAY DICE WITH VILLAGER FOR EMERALDS?",
    .choices = { {"1. YES"}, {"0. Go back"} },
    .total = 2
};

Menu assasin_decision = {
    .main_label = "The assassin has lunged towards you, where will strike?",
    .choices = { {"1. LEFT"}, {"2. STRAIGHT"}, {"3. RIGHT"} },
    .total = 3
};

Menu villager_menu = {
    .main_label = "Villagers welcome you to their village. Who will you go to?",
    .choices = { {"0. Go back"}, {"1. RICH VILLAGER"}, {"2. FARMER VILLAGER"}, {"3. ADVENTURE VILLAGER"} },
    .total = 4,
    .menu_map = {
        [0] = {0, STATE_BASE},
        [1] = {1, STATE_RICH_VILLAGER},
        [2] = {2, STATE_FARMER_VILLAGER},
        [3] = {3, STATE_ADVENTURE_VILLAGER},
        [4] = {STATE_THAT_IM_IN_RN, STATE_VILLAGERS}
    }
};

Menu rich_villager = {
    .main_label = "Rich villager: Ill give you 1 diamond for 2 emeralds, how about it?",
    .choices = { {"1. Alright bet"}, {"2. He hell naw"} },
    .total = 2
};

Menu farmer_villager = {
    .main_label = "Farmer villager: Ill give you 1 bread (heals 2hp) for 1 emeralds, how about it?",
    .choices = { {"1. Alright bet"}, {"2. He hell naw"} },
    .total = 2
};

Menu adventure_villager_do_you_want_a_quest = {
    .main_label = "Adventure villager: Ah.. it looks like you dont have an active quest,\n would you be intrested in an adveture in exchange for a few emeralds?",
    .choices = { {"1. Alright bet"}, {"2. He hell naw"} },
    .total = 2
};

Menu adventure_villager_do_you_accept = {
    .main_label = "Will you accept this quest?",
    .choices = { {"1. Alright bet"}, {"2. He hell naw"} },
    .total = 2
};

Menu adventure_villager_delete = {
    .main_label = "Do you want to abandon quest?",
    .choices = { {"1. Yes"}, {"2. No, go back"} },
    .total = 2
};

Slider how_many_emeralds = {
    .main_label = "How many emeralds do you want to bet"
};

Menu whanna_continue = {
    .main_label = "do you want to try again?",
    .choices = { {"1. YES"}, {"2. NO"} },
    .total = 2
};

Menu whanna_sleep = {
    .main_label = "Would you like to sleep in my house for 1 emerald to skip the night?",
    .choices = { {"1. YES"}, {"2. NO"} },
    .total = 2
};

Menu no_save_file = {
    .main_label = "Cant find your name?",
    .choices = { {"1. START NEW GAME"}, {"2. TRY AGAIN"} },
    .total = 2
};

#endif //MENUS_H