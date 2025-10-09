#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct message {
    char msg_text[100];
};

int main() {
    struct message msg;

    // -------- Producer (writes message) --------
    strcpy(msg.msg_text, "Hello, message queue!");
    FILE *fp = fopen("msgqueue.txt", "w");
    if (fp == NULL) {
        printf("Error creating file!\n");
        exit(1);
    }
    fputs(msg.msg_text, fp);
    fclose(fp);

    printf("Producer: Data sent -> %s\n", msg.msg_text);

    // -------- Consumer (reads message) --------
    fp = fopen("msgqueue.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    fgets(msg.msg_text, sizeof(msg.msg_text), fp);
    fclose(fp);

    printf("Consumer: Data received -> %s\n", msg.msg_text);

    // Remove simulated queue (delete the file)
    remove("msgqueue.txt");

    return 0;
}

