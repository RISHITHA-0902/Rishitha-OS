#include <stdio.h>
#include <stdlib.h>

void create() {
    FILE *fp = fopen("sasi.txt", "w");
    if (fp == NULL) {
        printf("Error creating file.\n");
        return;
    }
    printf("File created successfully.\n");
    fclose(fp);
}

void copy() {
    FILE *src = fopen("sasi.txt", "r");
    if (src == NULL) {
        printf("Source file not found.\n");
        return;
    }

    FILE *dest = fopen("sk.txt", "w");
    if (dest == NULL) {
        printf("Error creating destination file.\n");
        fclose(src);
        return;
    }

    char ch;
    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    fclose(src);
    fclose(dest);
    printf("File copied successfully.\n");
}

void del() {
    if (remove("sasi.txt") == 0)
        printf("File deleted successfully.\n");
    else
        printf("Error deleting file.\n");
}

int main() {
    int n;
    printf("1. Create\n2. Copy\n3. Delete\nEnter your choice: ");
    scanf("%d", &n);

    if (n == 1)
        create();
    else if (n == 2)
        copy();
    else if (n == 3)
        del();
    else
        printf("Invalid choice.\n");

    return 0;
}

