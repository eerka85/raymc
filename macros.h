#ifndef MACROS_H  //macros
#define MACROS_H

#define DEFAULT_FONT 20
#define NO_OF_CREATED_CHOICES   15
#define MAX_PALYER_HP_FIGHTING  10.0f
#define STATE_THAT_IM_IN_RN     999

#define QUEST_REWARD_FOR_BOSS   20 //half of this is wolf blabla

#define D_SWORD_DMG    2.5f
#define I_SWORD_DMG    2.0f
#define BAREHANDED_DMG 1.5f

#define D_ARMOR_PIECE  1.0f
#define I_ARMOR_PIECE  0.5f


#define TANK_DAMAGE_TRESHOLD 2

#define NO_BOX_CRAFTING -1
#define BOX_IN_HOTBAR 9 



#define grow_jupr()                                               \
            ({                                                    \
                cap *= 2;                                         \
                char * grown = realloc(printed_sequence, cap);    \
                if(grown == NULL){                                \
                    va_end(ap);                                   \
                    free(printed_sequence);                       \
                    return -2;                                    \
                }                                                 \
                printed_sequence = grown;                         \
            })

#define DOUBLE_DIGITS 4

#endif //MACROS_H