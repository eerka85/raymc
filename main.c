#include "raylib.h"
#include <string.h>

//macros
#define DEFAULT_FONT 20
#define NO_OF_CREATED_CHOICES   15
 
//typedef
typedef struct {
    const char *label;
} Choice;

typedef struct {
    const char *main_label;
    Choice     choices[NO_OF_CREATED_CHOICES];
    int        total;
    int        pos_menu;
} Menu;

//RAYLIB FUNCTIONS
int centre_width_screen(int width);
int centre_height_screen(int height);
void draw_menu(Menu drawn_menu);


//typdef declaration
Menu craft_menu = {
    "crafting table",
    { {"0. LEAVE"}, {"1. HELMET (5 iron/dia)"}, {"2. CHESTPLATE (8 iron/dia)"}, {"3. LEGGINS (7 iron/dia)"}, {"4. BOOTS (4 iron/dia)"}, {"5. SWORD (2 iron/dia) + (1 wood)"}, {"6. PICKAXE (3 iron/dia) + (2 wood)"}, {"7. AXE (3 iron/dia) + (2 wood)"}, {"8. BACKPACK (5 leather)"} },
    9,
    0 //pos
};

int main(void)
{
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(800, 450, "raymc");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_menu(craft_menu);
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

void draw_menu(Menu drawn_menu){
    int total_height = (drawn_menu.total * DEFAULT_FONT) + ((drawn_menu.total - 1) * (DEFAULT_FONT / 2));

    DrawText(drawn_menu.main_label, centre_width_screen(strlen(drawn_menu.main_label) * (DEFAULT_FONT / 2)), centre_height_screen(total_height) - DEFAULT_FONT * 1.5, DEFAULT_FONT, DARKGRAY);

    for(int i = 0; i < drawn_menu.total; i++){
        DrawText(drawn_menu.choices[i].label, centre_width_screen(strlen(drawn_menu.choices[i].label) * (DEFAULT_FONT / 2)), centre_height_screen(total_height) + (i * (DEFAULT_FONT * 1.5)), DEFAULT_FONT, DARKBLUE);
    }
}