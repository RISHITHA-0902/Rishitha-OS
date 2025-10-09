#include <stdio.h>

int main() {
    int n, i, j;
    int at[10], bt[10], pid[10];
    int time = 0, sum_wt = 0, sum_tat = 0;

    printf("Enter number of processes (max 10): ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 10) return 1;

    for (i = 0; i < n; i++) {
        printf("Arrival time of P%d: ", i + 1); scanf("%d", &at[i]);
        printf("Burst time of P%d:   ", i + 1); scanf("%d", &bt[i]);
        pid[i] = i + 1;
    }

    /* Sort by arrival time (simple selection sort) */
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (at[i] > at[j]) {
                int t;
                t = at[i]; at[i] = at[j]; at[j] = t;
                t = bt[i]; bt[i] = bt[j]; bt[j] = t;
                t = pid[i]; pid[i] = pid[j]; pid[j] = t;
            }

    printf("\nPID\tAT\tBT\tStart\tEnd\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        int start = (time < at[i]) ? at[i] : time;
        int end = start + bt[i];
        int wt = start - at[i];
        int tat = end - at[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], start, end, wt, tat);

        sum_wt += wt;
        sum_tat += tat;
        time = end;
    }

    printf("\nAverage waiting time    = %.2f\n", (float)sum_wt / n);
    printf("Average turnaround time = %.2f\n", (float)sum_tat / n);

    return 0;
}

