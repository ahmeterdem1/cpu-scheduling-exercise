//
// Created by AHMET ERDEM on 6.04.2026.
//

#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include "scheduling.h"
#include "cpu.h"
#include "process.h"

// This becomes shortest remaining time first with "run_cycle" function
// because this function assumes preemption.
void shortest_job_first(CPU* cpu) {
    // We are only interested in the ready list of processes.
    int shortest_burst = INT_MAX;
    int current_burst;
    int target_index = -1;

    if (cpu->ready_processes->size == 0) {
        return;
    }

    ProcessNode* temp = cpu->ready_processes->head;
    for (int i = 0; i < cpu->ready_processes->size; i++) {
        current_burst = temp->process->bursts[temp->process->stage];
        if (current_burst < shortest_burst) {
            shortest_burst = current_burst;
            target_index = i;
        }
        temp = temp->next;
    }

    // If the current process has shorter burst, then do nothing
    if (cpu->running_process &&
        cpu->running_process->stage < cpu->running_process->bursts_length
        && shortest_burst >= cpu->running_process->bursts[cpu->running_process->stage]) return;

    indexed_context_switch(cpu, target_index);
}

void round_robin(CPU* cpu) {
    // If there is no running processes and there are ready processes, then run.
    if (cpu->clock % QUANTUM != 1
        && (cpu->ready_processes->size == 0 && cpu->running_process)) return;
    if (cpu->ready_processes->size == 0) return;

    dequeue_context_switch(cpu);

}

void priority_scheduling(CPU* cpu) {
    if (cpu->ready_processes->size == 0) return;

    unsigned int current_priority = INT_MAX;
    if (cpu->running_process) {
        current_priority = cpu->running_process->priority;
    }

    int target_index = -1;
    ProcessNode* temp = cpu->ready_processes->head;
    for (int i = 0; i < cpu->ready_processes->size; i++) {
        if (temp->process->priority < current_priority) {
            current_priority = temp->process->priority;
            target_index = i;
        }
    }
    if (target_index == -1) return;  // Do not perform a context switch
    indexed_context_switch(cpu, target_index);
}

void completely_fair_scheduler(CPU* cpu) {
    if (cpu->ready_processes->size == 0) return;

    double current_vruntime = DBL_MAX;
    if (cpu->running_process) {
        current_vruntime = cpu->running_process->vruntime;
    }

    int target_index = -1;
    ProcessNode* temp = cpu->ready_processes->head;
    for (int i = 0; i < cpu->ready_processes->size; i++) {
        if (temp->process->vruntime < current_vruntime) {
            current_vruntime = temp->process->vruntime;
            target_index = i;
        }
    }

    if (target_index == -1) return;
    indexed_context_switch(cpu, target_index);
}