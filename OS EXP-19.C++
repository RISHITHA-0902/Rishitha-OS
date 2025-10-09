#include <stdio.h>
#include <windows.h>

volatile int counter = 0;          // Shared counter
CRITICAL_SECTION cs;               // Mutex

DWORD WINAPI threadFunction(LPVOID arg) {
    for (int i = 0; i < 1000000; ++i) {
        EnterCriticalSection(&cs);
        counter++;
        LeaveCriticalSection(&cs);
    }
    return 0;
}

int main() {
    InitializeCriticalSection(&cs);

    HANDLE thread1 = CreateThread(NULL, 0, threadFunction, NULL, 0, NULL);
    HANDLE thread2 = CreateThread(NULL, 0, threadFunction, NULL, 0, NULL);

    WaitForSingleObject(thread1, INFINITE);
    WaitForSingleObject(thread2, INFINITE);

    CloseHandle(thread1);
    CloseHandle(thread2);
    DeleteCriticalSection(&cs);

    printf("Final counter value: %d\n", counter);
    return 0;
}

