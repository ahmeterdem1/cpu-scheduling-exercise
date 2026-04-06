//
// Created by AHMET ERDEM on 6.04.2026.
//

#include <stdlib.h>
#include "process.h"

void init_process(Process* p, int* bursts, unsigned int bursts_length) {
    p->state = PROCESS_NEW;
    p->bursts = bursts;  // be careful
    p->bursts_length = bursts_length;
    p->stage = 0;
    TOTAL_PROCESSES++;
    p->pid = TOTAL_PROCESSES;
    p->priority = 120;  // in accordance with nice values of linux
    p->vruntime = 0.;
};

void destroy_process(Process* p) {
    if (p == NULL) {
        return;
    }

    if (p->bursts != NULL) {
        free(p->bursts);
        p->bursts = NULL;
    }

    p->pid = -1;
    p->state = PROCESS_TERMINATED;
}

void run_process(Process* p) {

    if (p->bursts_length == p->stage) return;

    if (*(p->bursts + p->stage) > 0 && (p->state == PROCESS_RUNNING || p->state == PROCESS_WAITING)) {
        *(p->bursts + p->stage) = *(p->bursts + p->stage) - 1;

        if (p->state == PROCESS_RUNNING) {
            // update vruntime
            p->vruntime += p->priority / 139.;  // Lower priority value (higher priority) means lower increase in vruntime
            // I made this formula up
        }

        if (*(p->bursts + p->stage) == 0) {
            p->stage++;
            if (p->stage == p->bursts_length) {
                p->state = PROCESS_TERMINATED;
                return;
            }
            if (p->stage % 2 == 0) {
                p->state = PROCESS_READY;
            } else {
                p->state = PROCESS_WAITING;
            }
        }

    } else {
        p->stage++;
        if (p->stage == p->bursts_length) {
            p->state = PROCESS_TERMINATED;
            return;
        }
        if (p->stage % 2 == 0) {
            p->state = PROCESS_READY;
        } else {
            p->state = PROCESS_WAITING;
        }

    }
}

void set_priority(Process* p, unsigned int new_priority) {
    p->priority = new_priority;
};

void init_list(ProcessList* list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void destroy_list(ProcessList* list) {
    if (list == NULL) {
        return;
    }

    ProcessNode* current = list->head;
    ProcessNode* next_node = NULL;

    while (current != NULL) {
        next_node = current->next;

        if (current->process != NULL) {
            destroy_process(current->process);
            free(current->process);
        }


        free(current);

        current = next_node;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}


void enqueue_process(ProcessList* list, Process* p) {
    ProcessNode* new_node = (ProcessNode*) malloc(sizeof(ProcessNode));
    new_node->process = p;
    new_node->next = NULL;

    if (list->tail == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}


Process* dequeue_process(ProcessList* list) {
    if (list->head == NULL) return NULL;

    ProcessNode* temp = list->head;
    Process* p = temp->process;

    list->head = list->head->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }

    free(temp);
    list->size--;
    return p;
}


Process* pop_process_at_index(ProcessList* list, int index) {
    if (list == NULL || list->head == NULL || index < 0 || index >= list->size) {
        return NULL;
    }

    // Case 1: Popping the head (index 0)
    if (index == 0) {
        return dequeue_process(list);
    }

    // Case 2: Popping from middle or tail
    ProcessNode* prev = list->head;
    for (int i = 0; i < index - 1; i++) {
        prev = prev->next;
    }

    ProcessNode* target_node = prev->next;
    Process* p = target_node->process;

    // Unlink the node
    prev->next = target_node->next;

    // If we popped the tail, update the tail pointer
    if (target_node == list->tail) {
        list->tail = prev;
    }

    free(target_node);
    list->size--;

    return p;
}


