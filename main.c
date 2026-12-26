// (.)(.)
#include "raylib.h"
#include <iso646.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "macros.h"

#include "typedef.h"

#include "menus.h"

//my RAYLIB FUNCTIONS
int centre_width_screen(int width);
int centre_height_screen(int height);

void calc_vectors_menu_text(Menu *drawn_menu);
void draw_menu(Menu * drawn_menu);
int move_in_menu(Menu * using_menu);
State handle_normal_menus(Menu *using_menu/*, MenuPrinter print_menu_function*/);

int int_nof_digits(int number);
int just_print(char sequence[], ...);

int which_box_crafting(Vector2 Vtable, int texture_muli);
int which_box_hotbar(Vector2 Vinventory, int texture_muli);
void draw_items(int texture_muli, ItemHotbar hotbra[]);
void calc_pos_inventory(Vector2 Vinventory, int texture_muli, ItemHotbar hotbra[], int max);
int not_ghonna_tell_what_this_function_does_1(int num);
int not_ghonna_tell_what_this_function_does_2(int num);
State crafting_table(int * picked_item, ItemHotbar hotbra[]);


//TEXTURES??
Texture2D no_texture;
Texture2D texture_table;
Texture2D texture_inventory;
Texture2D texture_diamond;


int main(void){
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(800, 450, "raymc");
    SetTargetFPS(60);
    bool should_quit = false;

    no_texture = LoadTexture("/home/eerka/Desktop/linux_programy/raymc/assets/no_texture.png");
    texture_table = LoadTexture("/home/eerka/Desktop/linux_programy/raymc/assets/crafting.png");
    texture_inventory = LoadTexture("/home/eerka/Desktop/linux_programy/raymc/assets/i.png");
    texture_diamond = LoadTexture("/home/eerka/Desktop/linux_programy/raymc/assets/diamond.png");
    int picked_item = NO_BOX_CRAFTING;
    ItemHotbar hotbra[BOX_IN_HOTBAR] = {
        [0] = {.ammount = &materials.crafting_materials.bones    , .texture = no_texture      , .ok_reset = true},
        [1] = {.ammount = &materials.crafting_materials.leather  , .texture = no_texture      , .ok_reset = true},
        [2] = {.ammount = &materials.crafting_materials.wood     , .texture = no_texture      , .ok_reset = true},
        [3] = {.ammount = &materials.crafting_materials.wool     , .texture = no_texture      , .ok_reset = true},
        [4] = {.ammount = &materials.crafting_materials.iron     , .texture = no_texture      , .ok_reset = true},
        [5] = {.ammount = &materials.crafting_materials.diamonds , .texture = texture_diamond , .ok_reset = true}
    };

    materials.current_status = STATE_MENU;

    while (!WindowShouldClose() && !should_quit) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
            DrawFPS(0, 0);
            switch(materials.current_status){
                case STATE_MENU:
                    materials.current_status = handle_normal_menus(&main_menu);
                break;
                case STATE_CRAFT:
                    materials.current_status = crafting_table(&picked_item, hotbra);   
                break;

                case STATE_ERR:
                    DrawText("something went wrong", centre_width_screen(MeasureText("something went wrong", DEFAULT_FONT *2 )), centre_height_screen(DEFAULT_FONT*2), DEFAULT_FONT * 2, BLACK);
                    if(IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        materials.current_status = STATE_MENU;
                        break;
                    }
                break;
                case STATE_SAVE_AND_LEAVE: //temporary (i hope)
                    materials.current_status = STATE_LEAVE;
                break;
                case STATE_LEAVE:
                    should_quit = true;
                break;
                default:
                    materials.current_status = STATE_ERR;
                break;
            }

        EndDrawing();
    }

    CloseWindow(); 
    return 0;
}

int centre_width_screen(int width){
    return (GetScreenWidth() / 2) - (width /2);
}

int centre_height_screen(int height){
    return (GetScreenHeight() / 2) - (height / 2);
}


void calc_vectors_menu_text(Menu *drawn_menu){
    int total_height = (drawn_menu->total * DEFAULT_FONT) + ((drawn_menu->total - 1) * (DEFAULT_FONT / 2));

    drawn_menu->buttons[0].width = MeasureText(drawn_menu->main_label, DEFAULT_FONT * 1.5);     // main label
    drawn_menu->buttons[0].height = DEFAULT_FONT * 1.5;
    drawn_menu->buttons[0].x = centre_width_screen(drawn_menu->buttons[0].width);
    drawn_menu->buttons[0].y = centre_height_screen(total_height) - DEFAULT_FONT * 3;

    for(int i = 0; i < drawn_menu->total; i++){                                                          //choices
        drawn_menu->buttons[i+1].width = MeasureText(drawn_menu->choices[i].label, DEFAULT_FONT);
        drawn_menu->buttons[i+1].height = DEFAULT_FONT;
        drawn_menu->buttons[i+1].x = centre_width_screen(drawn_menu->buttons[i+1].width);
        drawn_menu->buttons[i+1].y = centre_height_screen(total_height) + (i * (DEFAULT_FONT * 2)); // space between lines is the number at the end minus 1? i think
    }
}

void draw_menu(Menu *drawn_menu){
    Color color_text = DARKGRAY;
    calc_vectors_menu_text(drawn_menu);

    //DrawRectangleRec(drawn_menu.buttons[0], BLUE);
    DrawText(drawn_menu->main_label, drawn_menu->buttons[0].x, drawn_menu->buttons[0].y , DEFAULT_FONT * 1.5, DARKBLUE);

    for(int i = 0; i < drawn_menu->total; i++){
        color_text = DARKGRAY;
        if(i == drawn_menu->pos_menu) color_text = RED;
        //DrawRectangleRec(drawn_menu->buttons[i+1], LIGHTGRAY);
        DrawText(drawn_menu->choices[i].label, drawn_menu->buttons[i+1].x, drawn_menu->buttons[i+1].y, DEFAULT_FONT, color_text);
    }
}

int move_in_menu(Menu * using_menu){
    if(IsKeyPressed(KEY_ENTER)){
        return 1;
    }
    else if(IsKeyPressed(KEY_DOWN)){
        if(using_menu->pos_menu == using_menu->total -1){
            using_menu->pos_menu = 0;
        }
        else{
            using_menu->pos_menu++;
        }
    }
    else if(IsKeyPressed(KEY_UP)){
        if(using_menu->pos_menu == 0){
            using_menu->pos_menu = using_menu->total -1;
        }
        else{
            using_menu->pos_menu--;
        }
    }
    else{
        for(int i = 0; i < using_menu->total; i++){
            if(CheckCollisionPointRec(GetMousePosition(), using_menu->buttons[i+1])){
                using_menu->pos_menu = i;
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    return 1;
                }
            }
        }
    }
    return 0;
}

State handle_normal_menus(Menu *using_menu/*, MenuPrinter print_menu_function*/){
    draw_menu(using_menu); // idk if i should only calc once but the performance isnt bad so i will move it later probs (probs not)
    if(move_in_menu(using_menu)){
        for(int i = 0; i < using_menu->total; i++) {
            if(using_menu->pos_menu == using_menu->menu_map[i].position) {
                return using_menu->menu_map[i].result_state;
            }
        }
        return STATE_ERR;
    }
    else return materials.current_status;
}

int int_nof_digits(int number){
    int x = 0;
    if(number < 0) number *= -1;
    while(number != 0){
        number = number / 10;
        x++;
    }
    return x;
}

int just_print(char sequence[], ...){
    va_list ap;
    va_start(ap, sequence);

    size_t cap = 32;
    size_t last = 0;
    char * printed_sequence = malloc(cap);

    if(printed_sequence == NULL){
        va_end(ap);
        free(printed_sequence);
        return -1;
    }
    
    printed_sequence[0] = '\0';


    int args_done = 0;


    for(int i = 0; sequence[i] != '\0'; i++){
        if(sequence[i] == '%'){
            switch(sequence[i+1]){
                case 's': {
                    char * string_arg = va_arg(ap, char *);
                    size_t arg_len = strlen(string_arg);

                    if(last + arg_len + 1 > cap){
                        grow_jupr();
                    }

                    memcpy(&printed_sequence[last], string_arg, arg_len);
                    last += arg_len;
                break;
                }

                case 'd':
                case 'i': {
                    int int_arg = va_arg(ap, int);
                    size_t arg_len = int_nof_digits(int_arg);

                    if(last + arg_len + 1 > cap){
                        grow_jupr();
                    }

                    snprintf(&printed_sequence[last], arg_len+1, "%d", int_arg);
                    last += arg_len;
                break;
                }

                case 'l': {
                   switch(sequence[i+2]) {
                        case 'f': {
                            double double_arg = va_arg(ap, double);
                            size_t arg_len = int_nof_digits(double_arg) + 1 + DOUBLE_DIGITS;

                            if(last + arg_len + 1 > cap){
                                grow_jupr();
                            }

                            snprintf(&printed_sequence[last], arg_len +1, "%lf", double_arg);
                            last += arg_len;
                        break;
                        }
                   }
                break;
                }



                default: {
                    if(last + 1 > cap){
                        grow_jupr();
                    }
                    printed_sequence[last] = sequence[i];
                    last++;
                    i--; //so that it doesnt delete the char after % 
                    args_done--; //doesnt count
                break;
                }
            }
            i++;
            args_done++;
        }
        else{
            if(last + 1 > cap){
                grow_jupr();
            }
            printed_sequence[last] = sequence[i];
            last++;
        }
        
        printed_sequence[last] = '\0';
    }
    

    


    DrawText(printed_sequence, centre_width_screen(MeasureText(printed_sequence, DEFAULT_FONT *2)), centre_height_screen(DEFAULT_FONT *2), DEFAULT_FONT *2, BLACK);
    free(printed_sequence);
    va_end(ap);
    return args_done;
}

int which_box_crafting(Vector2 Vtable, int texture_muli){

    int retun = 0;
    Rectangle box = {Vtable.x + (21 * texture_muli), Vtable.y + (11 * texture_muli), 8 * texture_muli, 8 * texture_muli};
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            //DrawRectangleRec(box, RED); //for debug
            if(CheckCollisionPointRec(GetMousePosition(), box)){
                return retun;
            }
            box.x += box.width + (texture_muli);
            retun++;
        }
        box.x -= (3 * box.width ) + (3 * texture_muli);
        box.y += box.width + texture_muli;
    }
    return NO_BOX_CRAFTING;
}

int which_box_hotbar(Vector2 Vinventory, int texture_muli){
    Rectangle box = {Vinventory.x + texture_muli, Vinventory.y + texture_muli , 8 * texture_muli, 8 * texture_muli};
    for(int i = 0; i < 9; i++){
        if(CheckCollisionPointRec(GetMousePosition(), box)){
            //DrawRectangleRec(box, RED);
            return i;
        }
        box.x += box.width + texture_muli;
    }
    return NO_BOX_CRAFTING;
}

void draw_items(int texture_muli, ItemHotbar hotbra[]){
    char buffer[8];
    for(int i = 0; hotbra[i].texture.height != 0; i++){
        DrawTextureEx(hotbra[i].texture, hotbra[i].pos, 0, texture_muli, WHITE);
        snprintf(buffer, 8, "%d", *hotbra[i].ammount);
        DrawText(buffer, hotbra[i].pos.x + 3, hotbra[i].pos.y + 3, DEFAULT_FONT, BLACK);
    }
}

void calc_pos_inventory(Vector2 Vinventory, int texture_muli, ItemHotbar hotbra[], int max){
    for(int i = 0; i < max; i++){
        if(hotbra[i].ok_reset){
            hotbra[i].pos.x = Vinventory.x + texture_muli + (i * 9 * texture_muli);
            hotbra[i].pos.y = Vinventory.y + texture_muli;
        }
    }
}

int not_ghonna_tell_what_this_function_does_1(int num){
    if(num > 5){
        return num -6;
    }
    else if(num > 2){
        return num - 3;
    }
    return num;
}

int not_ghonna_tell_what_this_function_does_2(int num){
    if(num > 5){
        return 2;
    }
    else if(num > 2){
        return 1;
    }
    return 0;
}

State crafting_table(int * picked_item, ItemHotbar hotbra[]){
    int texture_muli = 10;

    Vector2 Vtable = {.x = centre_width_screen(texture_table.width * texture_muli) , .y = centre_height_screen(texture_table.height * texture_muli)};
    DrawTextureEx(texture_table, Vtable, 0, texture_muli, WHITE);
    Vector2 Vinventory = {.x = centre_width_screen(texture_inventory.width * texture_muli), .y = GetScreenHeight() - (texture_inventory.height * texture_muli)};
    DrawTextureEx(texture_inventory, Vinventory, 0, texture_muli, WHITE);

    calc_pos_inventory(Vinventory, texture_muli, hotbra,BOX_IN_HOTBAR);

    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if(*picked_item == NO_BOX_CRAFTING){
            *picked_item = which_box_hotbar(Vinventory, texture_muli);
        }
        else{
            if(which_box_crafting(Vtable, texture_muli) != NO_BOX_CRAFTING){
                hotbra[*picked_item].pos.x = Vtable.x + (21 * texture_muli) + (not_ghonna_tell_what_this_function_does_1(which_box_crafting(Vtable, texture_muli)) * (texture_muli * 9));
                hotbra[*picked_item].pos.y = Vtable.y + (11 * texture_muli) + (not_ghonna_tell_what_this_function_does_2(which_box_crafting(Vtable, texture_muli)) * (texture_muli * 9));
                hotbra[*picked_item].ok_reset = false;
            }
            else{
                calc_pos_inventory(Vinventory, texture_muli, hotbra,BOX_IN_HOTBAR);
            }
            *picked_item = NO_BOX_CRAFTING;
        }
    }
    if(*picked_item != NO_BOX_CRAFTING) hotbra[*picked_item].pos = GetMousePosition();


    draw_items(texture_muli, hotbra);


    
    
    return STATE_CRAFT;
}

/*TODO LIST
 - saving
 - new crafting system
 - regroup State, materials etc.                                       DONE
 - mines and crafting animation / skill check?
 - menus background
 - speech bubble with villager heads?
 - REDO whole fighting (ui at least and sum skill check perchance)
 - sliders
 - 
 -
*/