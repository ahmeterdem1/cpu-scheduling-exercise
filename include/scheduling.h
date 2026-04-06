//
// Created by AHMET ERDEM on 6.04.2026.
//

#ifndef SCHEDULING_EXERCIZE_SCHEDULING_H
#define SCHEDULING_EXERCIZE_SCHEDULING_H

#include <stdlib.h>
#include <limits.h>
#include <float.h>
#include "process.h"
#include "cpu.h"

#define QUANTUM 4

void shortest_job_first(CPU* cpu);

void round_robin(CPU* cpu);  // will only activate when cpu->clock % QUANTUM == 0

void priority_scheduling(CPU* cpu);

void completely_fair_scheduler(CPU* cpu);

#endif //SCHEDULING_EXERCIZE_SCHEDULING_H
