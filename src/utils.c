#include "utils.h"
#include<string.h>
#include<stdio.h>

void initShift(Shift* _shift, char* rangeStart, char* rangeEnd){
    initList(&_shift->doctors, "Doctores");
    initList(&_shift->nurses, "Enfermeros");
    _shift->range[0] = rangeStart;
    _shift->range[1] = rangeEnd;
}

void initDay(Day* _day, NameDay _nameDay){
    _day->day = _nameDay;
    initShift(&_day->dayShifts[0], "0:00", "8:00");
    initShift(&_day->dayShifts[1], "8:00", "16:00");
    initShift(&_day->dayShifts[2], "16:00", "24:00");
}

int initSchedule(Schedule* _schedule, int _cantDays){
    if(_cantDays > 7 || _cantDays <= 0){
        return 0;
    }

    for(int i = 0; i < _cantDays; i++){
        initDay(&_schedule->days[i], i);
    }

    return 1;
}

char* printNameDay(NameDay name){
    switch (name)
    {
    case 0:
        return "Lunes";
    case 1:
        return "Martes";
    case 2:
        return "Miercoles";
    case 3: 
        return "Jueves";
    case 4:
        return "Viernes";
    case 5:
        return "Sabado";
    case 6:
        return "Domingo";
    default:
        break;
    }
}

char* printNameWorkerType(WorkerType type){
    switch (type)
    {
        case 0:
            return "Enfermero";
        case 1:
            return "Doctor";
        default:
            break;
    }
}

void initWorker(Worker* _worker, WorkerType type,const char* name){
    
    strncpy(_worker->name, name, sizeof(_worker->name) - 1);
    _worker->name[sizeof(_worker->name) - 1] = '\0';

    _worker->totalShifts = 0;
    _worker->lastDay = -1;
    _worker->type = type;
    _worker->workedDayCount = 0;
    _worker->totalShifts  =0;
    _worker->lastShift = -1;

    for(int i =0;i < 7 ; i++){
        _worker->workedDays[i] = 0;
    }
}

void initBank(Shift* bank, int cantDoctors, int cantNurses){
    initShift(bank, "0:00", "0:00");

    for(int i = 0; i < cantDoctors; i++){
        Worker* doctor = malloc(sizeof(Worker));

        char name[30];
        snprintf(name, sizeof(name), "Doctor %d", i + 1);

        initWorker(doctor, Doctor, name);
        pushList(&bank->doctors, doctor);
    }

    for(int i = 0; i < cantNurses; i++){
        Worker* nurse = malloc(sizeof(Worker));

        char name[30];
        snprintf(name, sizeof(name), "Enfermero %d", i + 1);

        initWorker(nurse, Enfermero, name);
        pushList(&bank->nurses, nurse);
    }
}

void printWorkers(Shift bank){
    printf("===== DOCTORES =====\n");
    for(int i =0; i < bank.doctors.cant_items; i++){
        Worker* doctor = (Worker*)itemOf(bank.doctors, i);
        printf("[%i] Nombre: %s\n",i+1,doctor->name);
    }
    printf("===== ENFEREMEROS =====\n");
    for(int i =0; i < bank.nurses.cant_items; i++){
        Worker* nurse = (Worker*)itemOf(bank.nurses, i);
        printf("[%i] Nombre: %s\n",i+1,nurse->name);
    }

}


