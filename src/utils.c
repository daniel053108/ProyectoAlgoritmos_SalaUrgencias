#include "utils.h"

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

void initWorker(Worker* _worker, WorkerType type){
    _worker->name = "prueba";
    _worker->remaining_shift = 5;
    _worker->type = type;
}

void initBank(Shift* _bank, int _cantDoctors, int _cantNurses){
    initShift(_bank, "0:00", "0:00");
    for(int i = 0; i < _cantDoctors; i++){
        Worker* doctor = (Worker*)malloc(sizeof(Worker));
        initWorker(doctor, Doctor);
        addNode(&_bank->doctors, doctor);
    }
    for(int i = 0; i < _cantNurses; i++){
        Worker* nurse = (Worker*)malloc(sizeof(Worker));
        initWorker(nurse, Enfermero);
        addNode(&_bank->nurses, nurse);
    }
}
