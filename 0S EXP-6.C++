#include <stdio.h>
#include <conio.h>
#include <limits.h>

int main(void) {
    int NOP, i;
    printf("Total number of processes in the system (1-10): ");
    if (scanf("%d", &NOP) != 1 || NOP <= 0 || NOP > 10) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    int at[10], bt[10], rem[10];
    for (i = 0; i < NOP; i++) {
        printf("\nEnter Arrival and Burst time for Process[%d]\n", i + 1);
        printf(" Arrival time: ");
        scanf("%d", &at[i]);
        printf(" Burst time: ");
        scanf("%d", &bt[i]);
        rem[i] = bt[i];           // remaining time
    }

    int quant;
    printf("\nEnter the Time Quantum for the process: ");
    scanf("%d", &quant);
    if (quant <= 0) {
        printf("Invalid time quantum.\n");
        return 1;
    }

    // Ready queue (circular)
    int queue[200], front = 0, rear = 0, cap = 200;
    int inqueue[10] = {0};

    // set time to earliest arrival
    int earliest = INT_MAX;
    for (i = 0; i < NOP; i++) if (at[i] < earliest) earliest = at[i];
    int time = earliest;

    // enqueue processes that have arrived by 'time'
    for (i = 0; i < NOP; i++) if (at[i] <= time) { queue[rear] = i; rear = (rear + 1) % cap; inqueue[i] = 1; }

    int completed = 0;
    int wt_sum = 0, tat_sum = 0;

    printf("\nProcess No\tBurst Time\tTAT\tWaiting Time\n");

    while (completed < NOP) {
        if (front == rear) {
            // no ready process: jump to next arrival
            int nextArr = INT_MAX;
            for (i = 0; i < NOP; i++)
                if (rem[i] > 0 && at[i] < nextArr) nextArr = at[i];
            time = nextArr;
            for (i = 0; i < NOP; i++)
                if (rem[i] > 0 && at[i] <= time && !inqueue[i]) { queue[rear] = i; rear = (rear + 1) % cap; inqueue[i] = 1; }
        }

        int idx = queue[front]; front = (front + 1) % cap; inqueue[idx] = 0;

        if (rem[idx] <= quant) {
            time += rem[idx];
            rem[idx] = 0;
            completed++;
            int tat = time - at[idx];
            int wt = tat - bt[idx];
            wt_sum += wt;
            tat_sum += tat;
            printf("P[%d]\t\t%d\t\t%d\t%d\n", idx + 1, bt[idx], tat, wt);

            // enqueue any newly arrived processes
            for (i = 0; i < NOP; i++)
                if (rem[i] > 0 && at[i] <= time && !inqueue[i]) { queue[rear] = i; rear = (rear + 1) % cap; inqueue[i] = 1; }
        } else {
            rem[idx] -= quant;
            time += quant;

            // enqueue any newly arrived processes
            for (i = 0; i < NOP; i++)
                if (rem[i] > 0 && at[i] <= time && !inqueue[i]) { queue[rear] = i; rear = (rear + 1) % cap; inqueue[i] = 1; }

            // push current process back into queue
            if (rem[idx] > 0 && !inqueue[idx]) { queue[rear] = idx; rear = (rear + 1) % cap; inqueue[idx] = 1; }
        }
    }

    float avg_wt = (float)wt_sum / NOP;
    float avg_tat = (float)tat_sum / NOP;
    printf("\nAverage Waiting Time: %.2f\n", avg_wt);
    printf("Average Turn Around Time: %.2f\n", avg_tat);

    getch(); // pause (works in Dev C++)
    return 0;
}

