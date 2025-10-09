#include <stdio.h>

void sort(int a[], int n) {
    int i, j, t;
    for(i = 0; i < n - 1; i++)
        for(j = i + 1; j < n; j++)
            if(a[i] > a[j]) {
                t = a[i]; a[i] = a[j]; a[j] = t;
            }
}

void rsort(int a[], int n) {
    int i, j, t;
    for(i = 0; i < n - 1; i++)
        for(j = i + 1; j < n; j++)
            if(a[i] < a[j]) {
                t = a[i]; a[i] = a[j]; a[j] = t;
            }
}

void bestfit(int mp[], int p[], int m, int n) {
    int i, j;
    for(j = 0; j < m; j++) {
        int idx = -1;
        for(i = 0; i < n; i++) {
            if(mp[i] >= p[j]) {
                if(idx == -1 || mp[i] < mp[idx])
                    idx = i;
            }
        }
        if(idx != -1) {
            printf("Process %d of size %d fits in partition %d\n", j+1, p[j], mp[idx]);
            mp[idx] -= p[j];
        } else {
            printf("Process %d of size %d must wait\n", j+1, p[j]);
        }
    }
}

void firstfit(int mp[], int p[], int m, int n) {
    bestfit(mp, p, m, n); // For first fit, no sorting needed
}

void worstfit(int mp[], int p[], int m, int n) {
    rsort(mp, n); // Sort partitions in descending order
    bestfit(mp, p, m, n);
}

int main() {
    int m, n, i, ch;
    int mp[20], p[20];

    printf("Number of memory partitions: ");
    scanf("%d", &n);

    printf("Number of processes: ");
    scanf("%d", &m);

    printf("Enter memory partitions: \n");
    for(i = 0; i < n; i++) scanf("%d", &mp[i]);

    printf("Enter process sizes: \n");
    for(i = 0; i < m; i++) scanf("%d", &p[i]);

    printf("1. First Fit\t2. Best Fit\t3. Worst Fit\nEnter your choice: ");
    scanf("%d", &ch);

    switch(ch) {
        case 1: firstfit(mp, p, m, n); break;
        case 2: bestfit(mp, p, m, n); break;
        case 3: worstfit(mp, p, m, n); break;
        default: printf("Invalid choice\n"); break;
    }

    return 0;
}

