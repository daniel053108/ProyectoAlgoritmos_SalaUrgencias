#include "raylib.h"
#include<stdio.h>
#include "src/utils.h"


int main(void) {
    Schedule schedule;
    Shift bank;

    initSchedule(&schedule,7);
    initBank(&bank,4,8);
    printf("Doctores en banco: %i", bank.doctors.cant_items);
    printf("Enfermeros en banco: %i",bank.nurses.cant_items);



    /*const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Raylib en C Puro");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("¡Raylib configurado en C correctamente!", 190, 200, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    */
    return 0;
}