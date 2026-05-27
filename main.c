#include "raylib.h"
#include<stdio.h>
#include "src/utils.h"
#include "src/solution_algorithms.h"


int main(void) {
    Schedule schedule;
    Shift bank;


    initSchedule(&schedule,7);
    initBank(&bank,4,8);

    if(generateScheduleBacktracking(&schedule,&bank)){
        printf("Horario generado con backtracking\n");
        printSchedule(&schedule);
        printinfo(&bank.doctors,1);          
        printinfo(&bank.nurses,0);


    }else{
        printf("No se pudo generar horario");
    }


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