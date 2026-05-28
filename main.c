#include "raylib.h"
#include<stdio.h>
#include "src/utils.h"
#include "src/solution_algorithms.h"
#include "src/ui.h"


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



    InitWindow(1400, 800, "Horario de sala de urgencias");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Horario semanal", 30, 20, 30, BLACK);
        drawScheduleCalendar(&schedule,&bank);
        drawWorkerLegend(&bank);
        EndDrawing();
    }

    CloseWindow();
    
    return 0;
}