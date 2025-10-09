#include <stdio.h>
#include <windows.h>

volatile int counter = 0;          // Shared variable
CRITICAL_SECTION cs;               // Mutex

DWORD WINAPI threadFunction(LPVOID arg) {
    for (int i = 0; i < 1000000; i++) {
        EnterCriticalSection(&cs);
        counter++;
        LeaveCriticalSection(&cs);
    }
    return 0;
}

int main() {
    InitializeCriticalSection(&cs);

    HANDLE t1 = CreateThread(NULL, 0, threadFunction, NULL, 0, NULL);
    HANDLE t2 = CreateThread(NULL, 0, threadFunction, NULL, 0, NULL);

    WaitForSingleObject(t1, INFINITE);
    WaitForSingleObject(t2, INFINITE);

    CloseHandle(t1);
    CloseHandle(t2);
    DeleteCriticalSection(&cs);

    printf("Final counter value: %d\n", counter);
    return 0;
}

