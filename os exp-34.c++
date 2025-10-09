#include <stdio.h>
#include <stdlib.h>

struct Record {
    int no;
    char data[50];
};

int main() {
    FILE *fp;
    struct Record r;
    int n, found;

    // Create and write records
    fp = fopen("seqfile.txt", "wb");
    if (fp == NULL) {
        printf("Error creating file.\n");
        return 1;
    }

    printf("Enter records (0 to stop):\n");
    while (1) {
        printf("Record No: ");
        scanf("%d", &r.no);
        if (r.no == 0)
            break;
        printf("Data: ");
        scanf(" %[^\n]", r.data);
        fwrite(&r, sizeof(r), 1, fp);
    }
    fclose(fp);

    // Read records by number
    fp = fopen("seqfile.txt", "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (1) {
        printf("\nEnter record no to read (0 to exit): ");
        scanf("%d", &n);
        if (n == 0)
            break;

        rewind(fp); // Go back to start for each new search
        found = 0;
        while (fread(&r, sizeof(r), 1, fp)) {
            if (r.no == n) {
                printf("Record Found: %d %s\n", r.no, r.data);
                found = 1;
                break;
            }
        }
        if (!found)
            printf("Record not found.\n");
    }

    fclose(fp);
    return 0;
}

