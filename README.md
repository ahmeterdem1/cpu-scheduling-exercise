# Basic CPU-Process Simulator to Run Scheduling Algorithms On

As exercise.

Processes are basically arrays of integers, where every other integer
in the array is a CPU burst or an IO burst. Here an example:

```
[5, 3, 10, 2]
```

- "5" represents a CPU burst of length as 5 clock cycles.
- "3" represents an IO burst of length as 3 clock cycles
- "10" represents a CPU burst of length as 10 clock cycles.
- "2" represents an IO burst of length as 2 clock cycles.

There are other data kept with processes such as priority and vruntime.

CPU is basically an encapsulator of queues. There is a single running
process at most at any time. If a process is running, its current value
in its current CPU burst goes down by 1 at each clock cycle. If a process is
waiting and in the IO stage, its integer value in its current IO burst goes
down by 1 at each clock cycle. If a process is in the ready state, nothing
happens to it unless preemption happens. 

New processes, ready processes and waiting processes are kept in process lists.
A scheduler function is expected to take a CPU pointer to itself and is expected
to modify the internals of the CPU.

