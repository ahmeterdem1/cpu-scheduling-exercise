//
// Created by AHMET ERDEM on 6.04.2026.
//

#include <stdlib.h>
#include <stdbool.h>
#include "cpu.h"
#include "process.h"



void init_cpu(CPU* cpu) {
    if (cpu == NULL) return;

    cpu->clock = 0;

    cpu->new_processes = (ProcessList*)malloc(sizeof(ProcessList));
    cpu->ready_processes = (ProcessList*)malloc(sizeof(ProcessList));
    cpu->waiting_processes = (ProcessList*)malloc(sizeof(ProcessList));

    init_list(cpu->new_processes);
    init_list(cpu->ready_processes);
    init_list(cpu->waiting_processes);

    cpu->running_process = NULL;
}

void destroy_cpu(CPU* cpu) {
    if (cpu == NULL) return;

    destroy_list(cpu->new_processes);
    destroy_list(cpu->ready_processes);
    destroy_list(cpu->waiting_processes);

    free(cpu->new_processes);
    free(cpu->ready_processes);
    free(cpu->waiting_processes);

    destroy_process(cpu->running_process);
    free(cpu->running_process);
    cpu->clock = 0;
    free(cpu);
}

void change_new_to_ready(CPU* cpu) {
    Process* temp = dequeue_process(cpu->new_processes);
    while (temp) {
        temp->state = PROCESS_READY;
        enqueue_process(cpu->ready_processes, temp);
        temp = dequeue_process(cpu->new_processes);
    }
}

void cleanup_terminated(CPU* cpu) {
    if (cpu->running_process && cpu->running_process->state == PROCESS_TERMINATED) {
        Process* temp = cpu->running_process;
        cpu->running_process = NULL;
        destroy_process(temp);
    }

    while (true && cpu->waiting_processes->size) {  // If no process exist in waiting list, then immediately exits
        int i = -1;

        ProcessNode* temp_n = cpu->waiting_processes->head;

        for (int j = 0; j < cpu->waiting_processes->size; j++) {
            if (temp_n->process->state == PROCESS_READY) {
                i = j;
                break;
            }
            temp_n = temp_n->next;
        }

        Process* temp_p = pop_process_at_index(cpu->waiting_processes, i);
        if (temp_p)
            destroy_process(temp_p);
        else
            break;
    }
}

void update_waiting(CPU* cpu) {
    ProcessNode* temp = cpu->waiting_processes->head;
    for (int i = 0; i < cpu->waiting_processes->size; i++) {
        run_process(temp->process);
        temp = temp->next;
    }
}

void change_waiting_to_ready(CPU* cpu) {
    while (true && cpu->waiting_processes->size) {  // If no process exist in waiting list, then immediately exits
        int i = -1;

        ProcessNode* temp = cpu->waiting_processes->head;

        for (int j = 0; j < cpu->waiting_processes->size; j++) {
            if (temp->process->state == PROCESS_READY) {
                i = j;
                break;
            }
            temp = temp->next;
        }

        Process* temp_p = pop_process_at_index(cpu->waiting_processes, i);
        if (temp_p)
            enqueue_process(cpu->ready_processes, temp_p);
        else
            break;
    }
}

void run_cycle(CPU* cpu, void dispatcher(CPU*)) {

    cpu->clock++;

    change_new_to_ready(cpu);

    if (cpu->running_process) {
        run_process(cpu->running_process);

        update_waiting(cpu);
        change_waiting_to_ready(cpu);

        if (cpu->running_process->state == PROCESS_WAITING) {
            Process* temp = cpu->running_process;
            cpu->running_process = NULL;
            enqueue_process(cpu->waiting_processes, temp);
        }

        cleanup_terminated(cpu);  // only the previously running or process can terminate
        dispatcher(cpu);

    } else {
        update_waiting(cpu);
        change_waiting_to_ready(cpu);
        cleanup_terminated(cpu);
        dispatcher(cpu);
    }
}

void run_cycle_nonpreemptive(CPU* cpu, void dispatcher(CPU*)) {

    cpu->clock++;

    change_new_to_ready(cpu);

    if (cpu->running_process) {
        run_process(cpu->running_process);

        if (cpu->running_process->state == PROCESS_WAITING) {
            Process* temp = cpu->running_process;
            cpu->running_process = NULL;
            enqueue_process(cpu->waiting_processes, temp);
            dispatcher(cpu); // only when the running process has switched to waiting, we call the dispatcher
        }

        update_waiting(cpu);
        change_waiting_to_ready(cpu);

        cleanup_terminated(cpu);  // only the previously running or process can terminate


    } else {
        update_waiting(cpu);
        change_waiting_to_ready(cpu);
        cleanup_terminated(cpu);
        dispatcher(cpu);
    }
}

void dequeue_context_switch(CPU* cpu) {
    Process* new = dequeue_process(cpu->ready_processes);
    Process* old = cpu->running_process;
    if (old) {
        old->state = PROCESS_READY;
        enqueue_process(cpu->ready_processes, old);
    }

    new->state = PROCESS_RUNNING;
    cpu->running_process = new;
}

void indexed_context_switch(CPU* cpu, int index) {
    Process* p_to_run = pop_process_at_index(cpu->ready_processes, index);
    if (p_to_run) {
        Process* old = cpu->running_process;
        if (old) {
            old->state = PROCESS_READY;
            enqueue_process(cpu->ready_processes, old);
        }

        cpu->running_process = p_to_run;
        cpu->running_process->state = PROCESS_RUNNING;
    }
}
