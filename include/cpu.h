//
// Created by AHMET ERDEM on 6.04.2026.
//

#ifndef SCHEDULING_EXERCIZE_CPU_H
#define SCHEDULING_EXERCIZE_CPU_H

#include <stdlib.h>
#include "process.h"


// SINGLE CORE CPU MODEL
typedef struct {
    int clock;
    ProcessList* new_processes;
    ProcessList* ready_processes;
    Process* running_process;
    ProcessList* waiting_processes;
    // We can just free terminated processes.
} CPU;

void init_cpu(CPU* cpu);

void destroy_cpu(CPU* cpu);

void change_new_to_ready(CPU* cpu);

void cleanup_terminated(CPU* cpu);

void update_waiting(CPU* cpu);

void change_waiting_to_ready(CPU* cpu);

// dispatcher is expected to be the function that takes a CPU*, and actually schedules the processes
// by modifying the internals of the given cpu. No ordering should be assumed in ProcessList objects.
// CPU will only modify the running process if it has CPU cycles left, else will remove it to either
// the waiting list will terminate it.
void run_cycle(CPU* cpu, void dispatcher(CPU*));

void run_cycle_nonpreemptive(CPU* cpu, void dispatcher(CPU*));

void dequeue_context_switch(CPU* cpu);

void indexed_context_switch(CPU* cpu, int index);


#endif //SCHEDULING_EXERCIZE_CPU_H
