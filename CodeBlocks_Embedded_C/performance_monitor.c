#include <stdio.h>
#include <time.h>

#include "performance_monitor.h"

void start_performance_monitor(PerformanceData *performance)
{
    if(performance == NULL)
    {
        return;
    }

    performance->start_time = clock();
    performance->elapsed_time_ms = -1.0;
}

void stop_performance_monitor(PerformanceData *performance)
{
    clock_t end_time;

    if(performance == NULL)
    {
        return;
    }

    end_time = clock();

    if(performance->start_time == (clock_t)-1 ||
       end_time == (clock_t)-1)
    {
        performance->elapsed_time_ms = -1.0;
        return;
    }

    performance->elapsed_time_ms =
        ((double)(end_time - performance->start_time)
        / CLOCKS_PER_SEC) * 1000.0;
}

void display_performance(const PerformanceData *performance)
{
    if(performance == NULL)
    {
        return;
    }

    printf("\n===== SYSTEM PERFORMANCE =====\n");

    if(performance->elapsed_time_ms < 0.0)
    {
        printf("Unable to measure processing time.\n");
    }
    else
    {
        printf("Processing Time: %.3f ms\n",
               performance->elapsed_time_ms);
    }
}
