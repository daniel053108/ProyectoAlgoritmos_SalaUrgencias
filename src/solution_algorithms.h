#pragma once
#include "utils.h"
#include "structs.h"

extern Schedule Horarios;
extern Shift bancoTrabajadores;

typedef struct _WorkerState{
    int totalShifts;
    int workedDays[7];
    int workedDayCount;
    int lastDay;
    int lastShift;
} WorkerState;

void initSolutionVariables(void);
int solveShift(Schedule* schedule, Shift* bank, int globalShift);
WorkerState saveWorkerState(Worker* worker);
void restoreWorkerState(Worker* worker, WorkerState state);
int scheduleIsFair(Shift* bank);
int isFairGroup(List* workers);
int canWork(Worker* worker, int DayIndex, int ShiftIndex);
void assignWorkerToShift(Shift* shift , Worker* worker, int dayIndex, int shiftIndex);
int generateScheduleBacktracking(Schedule* schedule, Shift* bank);
void printSchedule(Schedule* schedule);
int maxAllowedShifts(List* workers);
void printinfo(List* workers , int opc);
