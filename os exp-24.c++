#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fp;
    char buf[100];

    // Create file
    fp = fopen("sample.txt", "w");
    if (fp == NULL) {
        perror("create");
        exit(1);
    }
    printf("File created.\n");
    fclose(fp);

    // Write to file
    fp = fopen("sample.txt", "a");
    if (fp == NULL) {
        perror("write");
        exit(1);
    }
    fputs("Hello World!\n", fp);
    printf("Data written.\n");
    fclose(fp);

    // Read from file
    fp = fopen("sample.txt", "r");
    if (fp == NULL) {
        perror("read");
        exit(1);
    }
    printf("File contents:\n");
    while (fgets(buf, sizeof(buf), fp)) {
        printf("%s", buf);
    }
    fclose(fp);

    // Delete file
    if (remove("sample.txt") == 0)
        printf("\nFile deleted.\n");
    else
        printf("\nError deleting file.\n");

    return 0;
}


