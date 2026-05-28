#include "solution_algorithms.h"
#include <stdio.h>
Schedule Horarios;
Shift bancoTrabajadores;

void initSolutionVariables()
{
    initSchedule(&Horarios, 7);
    initShift(&bancoTrabajadores, "00:00", "00:00");
}



int solveShift(Schedule* schedule, Shift* bank, int globalShift){
    if(globalShift >= 21){
        return scheduleIsFair(bank);
    }

    int dayIndex = globalShift / 3;
    int shiftIndex = globalShift % 3;

    int maxDoctorShifts = maxAllowedShifts(&bank->doctors);
    int maxNurseShifts = maxAllowedShifts(&bank->nurses);

    Shift* currentShift = &schedule->days[dayIndex].dayShifts[shiftIndex];

    for(int d = 0; d < bank->doctors.cant_items; d++){
        Worker* doctor = (Worker*)itemOf(bank->doctors, d);

        if(!canWork(doctor, dayIndex, shiftIndex)){
            continue;
        }

        if(doctor->totalShifts >= maxDoctorShifts){
            continue;
        }

        for(int n = 0; n < bank->nurses.cant_items; n++){
            Worker* nurse = (Worker*)itemOf(bank->nurses, n);

            if(!canWork(nurse, dayIndex, shiftIndex)){
                continue;
            }

            if(nurse->totalShifts >= maxNurseShifts){
                continue;
            }

            WorkerState doctorState = saveWorkerState(doctor);
            WorkerState nurseState = saveWorkerState(nurse);

            assignWorkerToShift(currentShift, doctor, dayIndex, shiftIndex);
            assignWorkerToShift(currentShift, nurse, dayIndex, shiftIndex);

            if(solveShift(schedule, bank, globalShift + 1)){
                return 1;
            }

            popList(&currentShift->doctors);
            popList(&currentShift->nurses);

            restoreWorkerState(doctor, doctorState);
            restoreWorkerState(nurse, nurseState);
        }
    }

    return 0;
}

int maxAllowedShifts(List* workers){
    return (21 + workers->cant_items - 1) / workers->cant_items;
}

int isFairGroup(List* workers){
    if(workers->cant_items == 0){
        return 0;
    }

    Worker* first = (Worker*)itemOf(*workers, 0);
    int min = first->totalShifts;
    int max = first->totalShifts;

    for(int i = 1; i < workers->cant_items; i++){
        Worker* worker = (Worker*)itemOf(*workers, i);

        if(worker->totalShifts < min){
            min = worker->totalShifts;
        }

        if(worker->totalShifts > max){
            max = worker->totalShifts;
        }
    }

    return (max - min <= 1);
}

int scheduleIsFair(Shift* bank){
    if(!isFairGroup(&bank->doctors)){
        return 0;
    }

    if(!isFairGroup(&bank->nurses)){
        return 0;
    }

    return 1;
}

WorkerState saveWorkerState(Worker* worker){
    WorkerState state;

    state.totalShifts = worker->totalShifts;
    state.workedDayCount = worker->workedDayCount;
    state.lastDay = worker->lastDay;
    state.lastShift = worker->lastShift;

    for(int i = 0; i < 7; i++){
        state.workedDays[i] = worker->workedDays[i];
    }

    return state;
}

void restoreWorkerState(Worker* worker, WorkerState state){
    worker->totalShifts = state.totalShifts;
    worker->workedDayCount = state.workedDayCount;
    worker->lastDay = state.lastDay;
    worker->lastShift = state.lastShift;

    for(int i = 0; i < 7; i++){
        worker->workedDays[i] = state.workedDays[i];
    }
}

int generateScheduleBacktracking(Schedule* schedule, Shift* bank){
    return solveShift(schedule, bank, 0);
}



int canWork(Worker* worker, int DayIndex, int ShiftIndex){
    int CurrentGlobalShift = DayIndex * 3 + ShiftIndex;
    if(worker->lastDay != -1){
        int lastGlobalShift = worker->lastDay * 3 + worker->lastShift;
        if(CurrentGlobalShift - lastGlobalShift ==1){
            return 0;
        }
    }

    if (worker->workedDays[DayIndex] == 0 && worker->workedDayCount >= 5){
        return 0;
    }
    return 1;
}

/*
Worker* selectBestWorker(List* workers, int dayIndex, int shiftIndex){
    Worker* bestWorker = NULL;

    for(int i =0; i< workers->cant_items;i++){
        Worker * current = (Worker*)itemOf(*workers,i);

        if(canWork(current,dayIndex,shiftIndex)){
            if(bestWorker == NULL || current->totalShifts < bestWorker->totalShifts){
                bestWorker= current;
            }
        }


    }

    return bestWorker;

}  

*/

void assignWorkerToShift(Shift* shift , Worker* worker, int dayIndex, int shiftIndex){

    if(worker->type == Doctor){
        pushList(&shift->doctors,worker);
    }else{
        pushList(&shift->nurses,worker);
    }


    worker->totalShifts++;

    if(worker->workedDays[dayIndex] ==0){
        worker->workedDays[dayIndex] =1;
        worker->workedDayCount++;
    }

    worker->lastDay = dayIndex;
    worker->lastShift = shiftIndex;

}

void printSchedule(Schedule* schedule){
    if(schedule == NULL){
        return;
    }

    for(int day = 0; day < 7; day++){
        printf("\n=============================\n");
        printf("%s\n", printNameDay(schedule->days[day].day));
        printf("=============================\n");

        for(int shift = 0; shift < 3; shift++){
            Shift* currentShift = &schedule->days[day].dayShifts[shift];

            printf("Turno %d: %s - %s\n",
                   shift + 1,
                   currentShift->range[0],
                   currentShift->range[1]);

            printf("  Doctores: ");

            if(currentShift->doctors.cant_items == 0){
                printf("Sin doctor asignado");
            }else{
                for(int i = 0; i < currentShift->doctors.cant_items; i++){
                    Worker* doctor = (Worker*)itemOf(currentShift->doctors, i);
                    printf("%s", doctor->name);

                    if(i < currentShift->doctors.cant_items - 1){
                        printf(", ");
                    }
                }
            }

            printf("\n");

            printf("  Enfermeros: ");

            if(currentShift->nurses.cant_items == 0){
                printf("Sin enfermero asignado");
            }else{
                for(int i = 0; i < currentShift->nurses.cant_items; i++){
                    Worker* nurse = (Worker*)itemOf(currentShift->nurses, i);
                    printf("%s", nurse->name);

                    if(i < currentShift->nurses.cant_items - 1){
                        printf(", ");
                    }
                }
            }

            printf("\n\n");
        }
    }
}

void printinfo(List* workers,int opc ){
    if(opc ==1){
        printf("=====INFROMACION DE DOCTORES=====\n");
    } else if(opc ==0){
            printf("=====INFROMACION DE ENFERMEROS=====\n");

    }

    for(int i =0;i<workers->cant_items;i++){
        Worker* worker  =(Worker*)itemOf(*workers,i);

        printf("%s | TURNOS TRABAJADOS: %i | DIAS TRABAJADOS: %i\n",worker->name,worker->totalShifts,worker->workedDayCount );


    }

}
