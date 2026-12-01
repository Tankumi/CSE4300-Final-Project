#include <cstdio>
#include <vector>
#include "simulator.h"
#include "scheduler.h"
#include "process.h"

using std::vector;

static void runAndReport(const vector<Process>& workload, Scheduler& sched){
    Simulator s(workload, sched); // Simulator copies the workload, so each run starts fresh
    s.run();

    printf("== %s ==\n", sched.name());
    printf("Timeline (PIDs): ");
    for(int pid : s.getTimeline()){
        if(pid == -1) printf("- ");
        else printf("%d ", pid);
    }
    printf("\n");

    double totalTurnaround = 0, totalResponse = 0, totalWait = 0;
    printf("PID  Arrival  Burst  Priority  Start  End  Turnaround  Response  Wait\n");
    for(Process p : s.getProcesses()){
        int turnaround = p.getEnd() - p.getArrival();
        int response = p.getStart() - p.getArrival();
        int wait = turnaround - p.getBurst();
        totalTurnaround += turnaround;
        totalResponse += response;
        totalWait += wait;
        printf("%3d  %7d  %5d  %8d  %5d  %3d  %10d  %8d  %4d\n",
               p.getPid(), p.getArrival(), p.getBurst(), p.getPriority(),
               p.getStart(), p.getEnd(), turnaround, response, wait);
    }
    double n = s.getProcesses().size();
    printf("Avg turnaround: %.2f  Avg response: %.2f  Avg wait: %.2f\n\n",
           totalTurnaround / n, totalResponse / n, totalWait / n);
}

int main(){
    // Workload: each Process(pid, arrival, burst, priority) is one simulated process.
    //   pid      - process ID, used to label it in the timeline and stats table
    //   arrival  - tick at which the process enters the ready queue
    //   burst    - total CPU ticks it needs to finish (its workload);
    //              remaining time starts at this value and drops by 1 each tick it runs
    //   priority - only used by PriorityScheduler; higher number = higher priority
    //              (optional, defaults to 0)
    // Every scheduler below runs its own copy of this same workload,
    // so the results can be compared directly.
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 0, 4, 3),
        Process(3, 1, 4, 2),
        Process(4, 2, 1, 5),
    };

    FIFO fifo;
    SJF sjf;
    SRTCF srtcf;
    RR rr(2);
    PriorityScheduler priority;

    Scheduler* schedulers[] = {&fifo, &sjf, &srtcf, &rr, &priority};
    for(Scheduler* sched : schedulers){
        runAndReport(processes, *sched);
    }
}
