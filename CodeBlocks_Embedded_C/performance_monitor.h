#ifndef PERFORMANCE_MONITOR_H
#define PERFORMANCE_MONITOR_H

#include <time.h>

typedef struct
{
    clock_t start_time;
    double elapsed_time_ms;

} PerformanceData;

void start_performance_monitor(PerformanceData *performance);

void stop_performance_monitor(PerformanceData *performance);

void display_performance(const PerformanceData *performance);

#endif
