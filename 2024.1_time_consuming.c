#include <stdio.h>
#include <time.h>

typedef struct timeWorking {
    int start;
    int end;
}time_working;

int compare(const void *a,const void *b) {
    time_working *JobA = (time_working*)a;
    time_working *JobB = (time_working*) b;
    if (JobA -> start != JobB -> start) return JobA -> start -JobB -> start;
    return JobA -> end - JobB -> end;
}
