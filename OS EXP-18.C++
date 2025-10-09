#include <stdio.h>
#include <windows.h>

#define BUFFER_SIZE 5
#define MAX_ITEMS 10

int buffer[BUFFER_SIZE] = {0};
int in = 0, out = 0;
int produced_items = 0, consumed_items = 0;

CRITICAL_SECTION cs;          // Mutex for buffer
HANDLE empty, full;           // Semaphores

DWORD WINAPI producer(LPVOID arg) {
    while (produced_items < MAX_ITEMS) {
        WaitForSingleObject(empty, INFINITE);   // Wait if buffer full
        EnterCriticalSection(&cs);             // Enter critical section

        buffer[in] = produced_items + 1;
        printf("Produced: %d\n", buffer[in]);
        in = (in + 1) % BUFFER_SIZE;
        produced_items++;

        LeaveCriticalSection(&cs);             // Exit critical section
        ReleaseSemaphore(full, 1, NULL);      // Signal item available

        Sleep(500); // Simulate production time
    }
    return 0;
}

DWORD WINAPI consumer(LPVOID arg) {
    while (consumed_items < MAX_ITEMS) {
        WaitForSingleObject(full, INFINITE);    // Wait if buffer empty
        EnterCriticalSection(&cs);             // Enter critical section

        int item = buffer[out];
        buffer[out] = 0;
        printf("Consumed: %d\n", item);
        out = (out + 1) % BUFFER_SIZE;
        consumed_items++;

        LeaveCriticalSection(&cs);             // Exit critical section
        ReleaseSemaphore(empty, 1, NULL);     // Signal space available

        Sleep(1000); // Simulate consumption time
    }
    return 0;
}

int main() {
    InitializeCriticalSection(&cs);

    empty = CreateSemaphore(NULL, BUFFER_SIZE, BUFFER_SIZE, NULL);
    full  = CreateSemaphore(NULL, 0, BUFFER_SIZE, NULL);

    HANDLE prodThread = CreateThread(NULL, 0, producer, NULL, 0, NULL);
    HANDLE consThread = CreateThread(NULL, 0, consumer, NULL, 0, NULL);

    WaitForSingleObject(prodThread, INFINITE);
    WaitForSingleObject(consThread, INFINITE);

    CloseHandle(prodThread);
    CloseHandle(consThread);
    CloseHandle(empty);
    CloseHandle(full);
    DeleteCriticalSection(&cs);

    return 0;
}

