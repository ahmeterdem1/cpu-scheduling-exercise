//
// Created by AHMET ERDEM on 6.04.2026.
//

#ifndef SCHEDULING_EXERCIZE_PROCESS_H
#define SCHEDULING_EXERCIZE_PROCESS_H

#define PROCESS_NEW 0
#define PROCESS_READY 1
#define PROCESS_RUNNING 2
#define PROCESS_WAITING 3
#define PROCESS_TERMINATED 4

static long TOTAL_PROCESSES = 0;

typedef struct {
    long pid;
    int state;
    int* bursts;  // An array of integers that represent [CPU burst, IO burst, CPU burst, IO burst, ...] in an alternating order
                  // each integer value corresponds to the cpu cycle count required to finish stage
    unsigned int bursts_length;
    unsigned int stage;  // Represents in which index we are in the bursts array
    unsigned int priority;
    double vruntime;
} Process;

void init_process(Process* p, int* bursts, unsigned int bursts_length);

void destroy_process(Process* p);

void run_process(Process *p);

void set_priority(Process* p, unsigned int new_priority);

typedef struct ProcessNode {
    Process* process;
    struct ProcessNode* next;
} ProcessNode;

typedef struct {
    ProcessNode* head;
    ProcessNode* tail;
    int size;
} ProcessList;


void init_list(ProcessList* list);
void destroy_list(ProcessList* list);
void enqueue_process(ProcessList* list, Process* p);
Process* pop_process_at_index(ProcessList* list, int index);
Process* dequeue_process(ProcessList* list);

#endif //SCHEDULING_EXERCIZE_PROCESS_H
