#pragma once

#include "raylib.h"
#include "solution_algorithms.h"

Color getWorkerColor(Shift* bank, Worker* worker);
void drawScheduleCalendar(Schedule* schedule, Shift* bank);
void drawWorkerLegend(Shift* bank);

