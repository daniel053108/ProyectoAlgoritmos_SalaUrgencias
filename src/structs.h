#include <stdint.h>
#include "List.h"

typedef enum _workerType{
    Enfermero = 0,
    Doctor = 1
}WorkerType;

typedef enum _NameDay{
    Lunes = 0,
    Martes = 1,
    Miercoles = 2,
    Jueves = 3,
    Viernes = 4,
    Sabado = 5,
    Domingo = 6
}NameDay;

typedef struct _Worker{
    char* name;
    WorkerType type;
    uint8_t remaining_shift;
}Worker;

typedef struct _Shift{
    List doctors;
    List nurses; 
    char* range[2];
}Shift;

typedef struct _Day{
    NameDay day;
    Shift dayShifts[3];
}Day;

typedef struct _Schedule{
    Day days[7];
}Schedule;



