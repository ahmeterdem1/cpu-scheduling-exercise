//
// Created by AHMET ERDEM on 6.04.2026.
//

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include "cpu.h"
#include "process.h"
#include "scheduling.h"


void run_simulation(void (*scheduler)(CPU*), const char* scheduler_name) {
    printf("\n=================================================================\n");
    printf(" Starting Simulation: %s\n", scheduler_name);
    printf("=================================================================\n");
    TOTAL_PROCESSES = 0;
    CPU* cpu = (CPU*) malloc(sizeof(CPU));
    init_cpu(cpu);

    // ---------------------------------------------------------
    // Process 1: "The Sprinter" (Short bursts, High Priority)
    // ---------------------------------------------------------
    Process* p1 = (Process*) malloc(sizeof(Process));
    int* b1 = (int*) malloc(sizeof(int) * 3);
    b1[0] = 2; b1[1] = 1; b1[2] = 2;
    init_process(p1, b1, 3);
    set_priority(p1, 100); // High priority (lower number in Linux nice scale)
    enqueue_process(cpu->new_processes, p1);

    // ---------------------------------------------------------
    // Process 2: "The Number Cruncher" (CPU Bound, Low Priority)
    // ---------------------------------------------------------
    Process* p2 = (Process*) malloc(sizeof(Process));
    int* b2 = (int*) malloc(sizeof(int) * 3);
    b2[0] = 8; b2[1] = 2; b2[2] = 6;
    init_process(p2, b2, 3);
    set_priority(p2, 130); // Low priority
    enqueue_process(cpu->new_processes, p2);

    // ---------------------------------------------------------
    // Process 3: "The Web Server" (I/O Bound, Normal Priority)
    // ---------------------------------------------------------
    Process* p3 = (Process*) malloc(sizeof(Process));
    int* b3 = (int*) malloc(sizeof(int) * 5);
    b3[0] = 1; b3[1] = 6; b3[2] = 1; b3[3] = 6; b3[4] = 1;
    init_process(p3, b3, 5);
    set_priority(p3, 120); // Normal priority
    enqueue_process(cpu->new_processes, p3);

    // ---------------------------------------------------------
    // Process 4: "The Staggered Job" (Mixed, Low-Mid Priority)
    // ---------------------------------------------------------
    Process* p4 = (Process*) malloc(sizeof(Process));
    int* b4 = (int*) malloc(sizeof(int) * 5);
    b4[0] = 4; b4[1] = 3; b4[2] = 3; b4[3] = 3; b4[4] = 2;
    init_process(p4, b4, 5);
    set_priority(p4, 125); // Low-mid priority
    enqueue_process(cpu->new_processes, p4);


    while (true) {
        run_cycle(cpu, scheduler);

        long current_pid = (cpu->running_process != NULL) ? cpu->running_process->pid : -1;

        printf("Clock: %3d | Run PID: %2ld | Wait Q: %d | Ready Q: %d | New Q: %d\n",
               cpu->clock,
               current_pid,
               cpu->waiting_processes->size,
               cpu->ready_processes->size,
               cpu->new_processes->size);

        if (cpu->running_process == NULL &&
            cpu->new_processes->size == 0 &&
            cpu->ready_processes->size == 0 &&
            cpu->waiting_processes->size == 0) {
            printf("\n>>> Simulation Complete for %s <<<\n", scheduler_name);
            break;
        }

        usleep(20000);
    }

    destroy_cpu(cpu);
}

int main(int argc, char* argv[]) {

    run_simulation(round_robin, "Round Robin (RR)");

    //run_simulation(shortest_job_first, "Shortest Job First (SRTF)");

    //run_simulation(priority_scheduling, "Priority Scheduling");

    //run_simulation(completely_fair_scheduler, "Completely Fair Scheduler (CFS)");

    return 0;
}
