#include "structs.h"

void initShift(Shift* _shift, char* rangeStart, char* rangeEnd);
void initDay(Day* _day, NameDay _nameDay);
int initSchedule(Schedule* _schedule, int _cantDays);
char* printNameDay(NameDay name);
char* printNameWorkerType(WorkerType type);
void initWorker(Worker* _worker, WorkerType type,const char* name);
void initBank(Shift* _bank, int _cantDoctors, int _cantNurses);
void printWorkers(Shift bank);
