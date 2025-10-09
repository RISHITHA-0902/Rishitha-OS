#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

void createFile() {
    FILE *fp = fopen("C:/Users/itssk/OneDrive/Desktop/sasi.txt", "w");
    if (fp == NULL) {
        printf("Error creating file!\n");
        return;
    }
    fprintf(fp, "This is a sample file.\n"); // Optional content
    fclose(fp);
    printf("File created successfully.\n");
}

void copyFile() {
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    FILE *source = fopen("C:/Users/itssk/OneDrive/Desktop/sasi.txt", "rb");
    if (source == NULL) {
        printf("Source file not found!\n");
        return;
    }

    FILE *dest = fopen("C:/Users/itssk/OneDrive/Desktop/sk.txt", "wb");
    if (dest == NULL) {
        printf("Error creating destination file!\n");
        fclose(source);
        return;
    }

    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, source)) > 0) {
        fwrite(buffer, 1, bytesRead, dest);
    }

    fclose(source);
    fclose(dest);
    printf("File copied successfully.\n");
}

void deleteFile() {
    if (remove("C:/Users/itssk/OneDrive/Desktop/sasi.txt") == 0) {
        printf("File deleted successfully.\n");
    } else {
        printf("Error deleting file or file does not exist.\n");
    }
}

int main() {
    int choice;
    printf("1. Create\t2. Copy\t3. Delete\nEnter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: createFile(); break;
        case 2: copyFile(); break;
        case 3: deleteFile(); break;
        default: printf("Invalid choice.\n"); break;
    }

    return 0;
}

