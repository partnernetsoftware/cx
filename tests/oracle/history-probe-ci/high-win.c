#include <windows.h>

__declspec(dllexport) char *history_high_address;

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    (void)instance;
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        /* Keep the allocation for the life of this short-lived oracle process. */
        history_high_address = VirtualAlloc((void *)0x200000000ULL, 4096,
                                            MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    }
    return TRUE;
}
