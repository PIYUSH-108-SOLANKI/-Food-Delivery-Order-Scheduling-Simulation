/* scheduler.c
   Simulation: FCFS, non-preemptive SJF, non-preemptive Priority.
   Uses dynamic memory (malloc/free), struct-based organization.
   Compile: gcc -std=c11 -O2 -o scheduler scheduler.c
   Run: ./scheduler            (interactive)
        ./scheduler orders.txt  (file input)
   File format (orders.txt):
     first line: n
     next n lines: <arrival> <prep> <priority>
     priority: 0 = Express, 1 = Normal
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    int arrival;
    int prep;       
    int priority;   
    int completed;
    int waiting;
    int turnaround;
    int completion;
} Order;

typedef struct {
    double avg_waiting;
    double avg_turnaround;
} AlgorithmMetrics;

void reset_metrics(Order *arr, int n) {
    for (int i=0;i<n;i++) {
        arr[i].completed = 0;
        arr[i].waiting = 0;
        arr[i].turnaround = 0;
        arr[i].completion = 0;
    }
}

void print_results(const char *title, Order *arr, int n, AlgorithmMetrics *metrics) {
    printf("\n==== %s ====\n", title);
    printf("ID\tArrival\tPrep\tPriority\tWaiting\tTurnaround\tCompletion\n");
    int total_w = 0, total_t = 0;
    for (int i=0;i<n;i++){
        printf("%d\t%d\t%d\t%s\t\t%d\t%d\t\t%d\n",
               arr[i].id, arr[i].arrival, arr[i].prep,
               arr[i].priority==0 ? "Express" : "Normal",
               arr[i].waiting, arr[i].turnaround, arr[i].completion);
        total_w += arr[i].waiting;
        total_t += arr[i].turnaround;
    }
    printf("Average Waiting Time: %.2f\n", (double)total_w / n);
    printf("Average Turnaround Time: %.2f\n", (double)total_t / n);
    
    if (metrics) {
        metrics->avg_waiting = (double)total_w / n;
        metrics->avg_turnaround = (double)total_t / n;
    }
}

/* FCFS: stable sort by arrival then id, then simulate */
void fcfs_schedule(Order *orig, int n, AlgorithmMetrics *metrics) {
    Order *arr = malloc(sizeof(Order)*n);
    memcpy(arr, orig, sizeof(Order)*n);

    // insertion sort by arrival (stable)
    for (int i=1;i<n;i++){
        Order key = arr[i];
        int j = i-1;
        while (j>=0 && (arr[j].arrival > key.arrival || (arr[j].arrival==key.arrival && arr[j].id > key.id))) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }

    int time = 0;
    for (int i=0;i<n;i++){
        if (time < arr[i].arrival) time = arr[i].arrival;
        arr[i].waiting = time - arr[i].arrival;
        time += arr[i].prep;
        arr[i].completion = time;
        arr[i].turnaround = arr[i].completion - arr[i].arrival;
    }

    // copy back results into orig by id match
    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            if (orig[j].id == arr[i].id) {
                orig[j].waiting = arr[i].waiting;
                orig[j].turnaround = arr[i].turnaround;
                orig[j].completion = arr[i].completion;
                break;
            }
        }
    }

    print_results("FCFS Scheduling", orig, n, metrics);
    free(arr);
}

/* Non-preemptive SJF: pick arrived job with smallest prep */
void sjf_schedule(Order *orig, int n, AlgorithmMetrics *metrics) {
    Order *arr = malloc(sizeof(Order)*n);
    memcpy(arr, orig, sizeof(Order)*n);
    reset_metrics(arr, n);

    int completed_count = 0, time = 0;
    while (completed_count < n) {
        int idx = -1;
        int min_prep = 1<<30;
        for (int i=0;i<n;i++){
            if (!arr[i].completed && arr[i].arrival <= time) {
                if (arr[i].prep < min_prep || (arr[i].prep == min_prep && arr[i].arrival < arr[idx].arrival)) {
                    min_prep = arr[i].prep;
                    idx = i;
                }
            }
        }
        if (idx == -1) { time++; continue; }
        arr[idx].waiting = time - arr[idx].arrival;
        time += arr[idx].prep;
        arr[idx].completion = time;
        arr[idx].turnaround = arr[idx].completion - arr[idx].arrival;
        arr[idx].completed = 1;
        completed_count++;
    }

    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            if (orig[j].id == arr[i].id) {
                orig[j].waiting = arr[i].waiting;
                orig[j].turnaround = arr[i].turnaround;
                orig[j].completion = arr[i].completion;
                break;
            }
        }
    }

    print_results("Non-Preemptive SJF Scheduling", orig, n, metrics);
    free(arr);
}

/* Non-preemptive Priority: lower numeric value = higher priority */
void priority_schedule(Order *orig, int n, AlgorithmMetrics *metrics) {
    Order *arr = malloc(sizeof(Order)*n);
    memcpy(arr, orig, sizeof(Order)*n);
    reset_metrics(arr, n);

    int completed_count = 0, time = 0;
    while (completed_count < n) {
        int idx = -1;
        int best_pr = 1<<30;
        for (int i=0;i<n;i++){
            if (!arr[i].completed && arr[i].arrival <= time) {
                if (arr[i].priority < best_pr
                    || (arr[i].priority == best_pr && arr[i].arrival < arr[idx].arrival)
                    || (arr[i].priority == best_pr && arr[i].arrival == arr[idx].arrival && arr[i].id < arr[idx].id)) {
                    best_pr = arr[i].priority;
                    idx = i;
                }
            }
        }
        if (idx == -1) { time++; continue; }
        arr[idx].waiting = time - arr[idx].arrival;
        time += arr[idx].prep;
        arr[idx].completion = time;
        arr[idx].turnaround = arr[idx].completion - arr[idx].arrival;
        arr[idx].completed = 1;
        completed_count++;
    }

    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            if (orig[j].id == arr[i].id) {
                orig[j].waiting = arr[i].waiting;
                orig[j].turnaround = arr[i].turnaround;
                orig[j].completion = arr[i].completion;
                break;
            }
        }
    }

    print_results("Non-Preemptive Priority Scheduling", orig, n, metrics);
    free(arr);
}

int main(int argc, char *argv[]) {
    int n = 0;
    Order *orders = NULL;

    if (argc >= 2) {
        // read from file
        FILE *f = fopen(argv[1], "r");
        if (!f) { perror("Cannot open file"); return 1; }
        if (fscanf(f, "%d", &n) != 1) { fprintf(stderr, "Bad file format\n"); fclose(f); return 1; }
        orders = malloc(sizeof(Order)*n);
        for (int i=0;i<n;i++){
            int a,p,pr;
            if (fscanf(f, "%d %d %d", &a, &p, &pr) != 3) { fprintf(stderr, "Bad file format line %d\n", i+2); free(orders); fclose(f); return 1; }
            orders[i].id = i+1;
            orders[i].arrival = a;
            orders[i].prep = p;
            orders[i].priority = pr;
        }
        fclose(f);
    } else {
        printf("Enter number of orders: ");
        if (scanf("%d", &n) != 1 || n <= 0) return 1;
        orders = malloc(sizeof(Order)*n);
        for (int i=0;i<n;i++){
            orders[i].id = i+1;
            printf("Order %d - Arrival Time: ", i+1); scanf("%d", &orders[i].arrival);
            printf("Order %d - Preparation Time: ", i+1); scanf("%d", &orders[i].prep);
            printf("Order %d - Priority (0=Express,1=Normal): ", i+1); scanf("%d", &orders[i].priority);
        }
    }

    // create copies for each algorithm so they don't interfere
    Order *copy = malloc(sizeof(Order)*n);
    AlgorithmMetrics m_fcfs, m_sjf, m_priority;

    memcpy(copy, orders, sizeof(Order)*n);
    fcfs_schedule(copy, n, &m_fcfs);

    memcpy(copy, orders, sizeof(Order)*n);
    sjf_schedule(copy, n, &m_sjf);

    memcpy(copy, orders, sizeof(Order)*n);
    priority_schedule(copy, n, &m_priority);

    printf("\n==== Overall Comparison ====\n");
    printf("Algorithm\tAvg Waiting\tAvg Turnaround\n");
    printf("FCFS     \t%.2f       \t%.2f\n", m_fcfs.avg_waiting, m_fcfs.avg_turnaround);
    printf("SJF      \t%.2f       \t%.2f\n", m_sjf.avg_waiting, m_sjf.avg_turnaround);
    printf("Priority \t%.2f       \t%.2f\n", m_priority.avg_waiting, m_priority.avg_turnaround);

    printf("============================================================\n");
    if (m_fcfs.avg_waiting <= m_sjf.avg_waiting && m_fcfs.avg_waiting <= m_priority.avg_waiting) {
        printf("Conclusion: FCFS is the most efficient algorithm\n");
        printf("for this set of orders (Lowest Average Waiting Time: %.2f).\n", m_fcfs.avg_waiting);
    } else if (m_sjf.avg_waiting <= m_fcfs.avg_waiting && m_sjf.avg_waiting <= m_priority.avg_waiting) {
        printf("Conclusion: SJF is the most efficient algorithm\n");
        printf("for this set of orders (Lowest Average Waiting Time: %.2f).\n", m_sjf.avg_waiting);
    } else {
        printf("Conclusion: Priority Scheduling is the most efficient algorithm\n");
        printf("for this set of orders (Lowest Average Waiting Time: %.2f).\n", m_priority.avg_waiting);
    }
    printf("============================================================\n");

    free(orders);
    free(copy);
    return 0;
}
