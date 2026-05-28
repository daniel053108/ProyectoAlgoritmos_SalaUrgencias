#include "ui.h"



Color getWorkerColor(Shift* bank, Worker* worker){
    Color colors[] = {
    RED, BLUE, GREEN, ORANGE,
    PURPLE, MAROON, DARKGREEN, SKYBLUE,
    GOLD, PINK, VIOLET, BROWN,
    DARKBLUE, LIME, MAGENTA, BEIGE,
    DARKPURPLE, DARKBROWN, YELLOW, DARKGRAY 
    };

    int colorCount = 12;

    int index = 0;

    for(int i = 0; i < bank->doctors.cant_items; i++){
        Worker* current = (Worker*)itemOf(bank->doctors, i);

        if(current == worker){
            return colors[index % colorCount];
        }

        index++;
    }

    for(int i = 0; i < bank->nurses.cant_items; i++){
        Worker* current = (Worker*)itemOf(bank->nurses, i);

        if(current == worker){
            return colors[index % colorCount];
        }

        index++;
    }

    return GRAY;
}


void drawScheduleCalendar(Schedule* schedule, Shift* bank){
    int startX = 150;
    int startY = 100;

    int cellWidth = 350;
    int cellHeight = 85;

    int dayLabelWidth = 120;

    const char* shiftNames[3] = {
        "0:00 - 8:00",
        "8:00 - 16:00",
        "16:00 - 24:00"
    };

    for(int shift = 0; shift < 3; shift++){
        int x = startX + shift * cellWidth;
        int y = startY - 40;

        DrawRectangleLines(x, y, cellWidth, 40, BLACK);
        DrawText(shiftNames[shift], x + 80, y + 10, 20, BLACK);
    }

    for(int day = 0; day < 7; day++){
        int y = startY + day * cellHeight;

        DrawRectangleLines(startX - dayLabelWidth, y, dayLabelWidth, cellHeight, BLACK);
        DrawText(printNameDay(schedule->days[day].day), startX - dayLabelWidth + 10, y + 30, 20, BLACK);

        for(int shift = 0; shift < 3; shift++){
            int x = startX + shift * cellWidth;

            Shift* currentShift = &schedule->days[day].dayShifts[shift];

            DrawRectangleLines(x, y, cellWidth, cellHeight, BLACK);

            if(currentShift->doctors.cant_items > 0){
                Worker* doctor = (Worker*)itemOf(currentShift->doctors, 0);
                Color doctorColor = getWorkerColor(bank, doctor);

                DrawRectangle(x + 8, y + 10, cellWidth - 16, 28, doctorColor);
                DrawText(doctor->name, x + 15, y + 15, 18, WHITE);
            }

            if(currentShift->nurses.cant_items > 0){
                Worker* nurse = (Worker*)itemOf(currentShift->nurses, 0);
                Color nurseColor = getWorkerColor(bank, nurse);

                DrawRectangle(x + 8, y + 47, cellWidth - 16, 28, nurseColor);
                DrawText(nurse->name, x + 15, y + 52, 18, WHITE);
            }
        }
    }
}

void drawWorkerLegend(Shift* bank){
    int x = 30;
    int y = 720;

    DrawText("Colores de trabajadores:", x, y, 20, BLACK);

    y += 30;

    for(int i = 0; i < bank->doctors.cant_items; i++){
        Worker* doctor = (Worker*)itemOf(bank->doctors, i);
        Color color = getWorkerColor(bank, doctor);

        DrawRectangle(x, y, 20, 20, color);
        DrawText(doctor->name, x + 30, y, 18, BLACK);

        x += 160;
    }

    x = 30;
    y += 30;

    for(int i = 0; i < bank->nurses.cant_items; i++){
        Worker* nurse = (Worker*)itemOf(bank->nurses, i);
        Color color = getWorkerColor(bank, nurse);

        DrawRectangle(x, y, 20, 20, color);
        DrawText(nurse->name, x + 30, y, 18, BLACK);

        x += 160;

        if(x > 1200){
            x = 30;
            y += 30;
        }
    }
}