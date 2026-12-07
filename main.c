#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "macros.h"

#include "typedef.h"

#include "menus.h"

//RAYLIB FUNCTIONS
int centre_width_screen(int width);
int centre_height_screen(int height);

void calc_vectors_menu_text(Menu *drawn_menu);
void draw_menu(Menu * drawn_menu);
int move_in_menu(Menu * using_menu);
State handle_normal_menus(Menu *using_menu, MenuMap map[]/*, MenuPrinter print_menu_function*/);


int main(void){
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(800, 450, "raymc");
    SetTargetFPS(60);

    materials.current_status = STATE_MENU;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
            switch(materials.current_status){
                case STATE_MENU:
                    materials.current_status = handle_normal_menus(&main_menu, MAP_main_menu);
                break;
                case STATE_CRAFT:
                    materials.current_status = handle_normal_menus(&craft_menu, MAP_craft_menu);    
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
                    exit(67);
                }
            }
        }
    }
    return 0;
}

State handle_normal_menus(Menu *using_menu, MenuMap map[]/*, MenuPrinter print_menu_function*/){
    draw_menu(using_menu); // idk if i should only calc once but the performance isnt bad so i will move it later probs (probs not)
    if(move_in_menu(using_menu)){
        for(int i = 0; i < using_menu->total; i++) {
            if(using_menu->pos_menu == map[i].position) {
                return map[i].result_state;
            }
        }
        return STATE_ERR;
    }
    else return materials.current_status;
}

