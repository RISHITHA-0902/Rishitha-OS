#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *fp;
    char data[] = "Hello, shared memory!";
    
    // Simulate shared memory by writing to a file
    fp = fopen("shmfile.txt", "w");
    if (fp == NULL) {
        printf("Error creating file!\n");
        exit(1);
    }

    fputs(data, fp);
    fclose(fp);

    printf("Data written to simulated shared memory: %s\n", data);
    return 0;
}

