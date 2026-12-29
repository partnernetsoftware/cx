/* The functions of facts/libc-bridge.tsv and of Tape that a Windows image imports, as the Windows SDK and the UCRT declare
   them, with the C name after a function that CX calls by another one.  The argument counts agree with the headers of
   mingw-w64.  tools/check-win-import-rets.cx compares the import table and the calls of Tape with these, and the
   functions of the Tape runtime, the last four lines, with their definitions. */
int *_errno(void); /* _ux_errno */
char *getenv(const char *);
int _read(int, void *, unsigned); /* read */
int _write(int, const void *, unsigned); /* write */
int _close(int); /* close */
long long _lseeki64(int, long long, int); /* lseek */
int _isatty(int); /* isatty */
int _open(const char *, int, ...); /* open */
size_t fwrite(const void *, size_t, size_t, FILE *);
int fflush(FILE *);
int _fileno(FILE *);
FILE *_popen(const char *, const char *);
int _pclose(FILE *);
int puts(const char *);
char *_getcwd(char *, int); /* getcwd */
int _chdir(const char *); /* chdir */
int _access(const char *, int); /* access */
int _chmod(const char *, int); /* chmod */
int _mkdir(const char *); /* mkdir */
int _rmdir(const char *); /* rmdir */
int _unlink(const char *); /* unlink */
int rename(const char *, const char *);
char *_fullpath(char *, const char *, size_t);
int _commit(int); /* fsync */
int _stat64(const char *, struct _stat64 *); /* stat */
int _fstat64(int, struct _stat64 *); /* fstat */
void *malloc(size_t);
void *calloc(size_t, size_t);
void *realloc(void *, size_t);
void free(void *);
void exit(int);
void _exit(int);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
BOOL AssignProcessToJobObject(HANDLE, HANDLE);
BOOL CloseHandle(HANDLE);
HANDLE CreateFileA(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
HANDLE CreateFileW(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
BOOL CreateHardLinkA(LPCSTR, LPCSTR, LPSECURITY_ATTRIBUTES);
HANDLE CreateJobObjectA(LPSECURITY_ATTRIBUTES, LPCSTR);
BOOL CreateProcessA(LPCSTR, LPSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCSTR, LPSTARTUPINFOA, LPPROCESS_INFORMATION);
BOOL FindClose(HANDLE);
HANDLE FindFirstFileA(LPCSTR, LPWIN32_FIND_DATAA);
BOOL FindNextFileA(HANDLE, LPWIN32_FIND_DATAA);
BOOL FlushInstructionCache(HANDLE, LPCVOID, SIZE_T);
HANDLE GetCurrentProcess(void);
DWORD GetCurrentProcessId(void); /* getpid */
DWORD GetEnvironmentVariableA(LPCSTR, LPSTR, DWORD);
BOOL GetExitCodeProcess(HANDLE, LPDWORD);
DWORD GetFileAttributesA(LPCSTR);
BOOL GetFileInformationByHandle(HANDLE, LPBY_HANDLE_FILE_INFORMATION);
BOOL GetFileInformationByHandleEx(HANDLE, FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD);
DWORD GetFinalPathNameByHandleW(HANDLE, LPWSTR, DWORD, DWORD);
DWORD GetLastError(void);
DWORD GetModuleFileNameA(HMODULE, LPSTR, DWORD);
FARPROC GetProcAddress(HMODULE, LPCSTR);
HANDLE GetProcessHeap(void);
void GetSystemTimeAsFileTime(LPFILETIME);
BOOL GetVolumeInformationByHandleW(HANDLE, LPWSTR, DWORD, LPDWORD, LPDWORD, LPDWORD, LPWSTR, DWORD);
LPVOID HeapAlloc(HANDLE, DWORD, SIZE_T);
BOOL HeapFree(HANDLE, DWORD, LPVOID);
LPVOID HeapReAlloc(HANDLE, DWORD, LPVOID, SIZE_T);
HMODULE LoadLibraryA(LPCSTR);
BOOL MoveFileExA(LPCSTR, LPCSTR, DWORD);
int MultiByteToWideChar(UINT, DWORD, LPCSTR, int, LPWSTR, int);
HANDLE OpenFileById(HANDLE, LPFILE_ID_DESCRIPTOR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD);
BOOL QueryPerformanceCounter(LARGE_INTEGER *);
BOOL QueryPerformanceFrequency(LARGE_INTEGER *);
DWORD ResumeThread(HANDLE);
BOOL SetEnvironmentVariableA(LPCSTR, LPCSTR);
BOOL SetFileInformationByHandle(HANDLE, FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD);
void SetLastError(DWORD);
BOOL SetThreadStackGuarantee(PULONG);
void Sleep(DWORD);
BOOL TerminateJobObject(HANDLE, UINT);
BOOL TerminateProcess(HANDLE, UINT);
DWORD WaitForSingleObject(HANDLE, DWORD);
int WideCharToMultiByte(UINT, DWORD, LPCWSTR, int, LPSTR, int, LPCSTR, LPBOOL);
FILE *__acrt_iob_func(unsigned);
int *__p___argc(void);
char ***__p___argv(void);
char ***__p__environ(void);
int _configure_narrow_argv(int);
intptr_t _get_osfhandle(int);
int _open_osfhandle(intptr_t, int);
int _initialize_narrow_environment(void);
void _initterm(_PVFV *, _PVFV *);
int _putenv_s(const char *, const char *);
void _set_app_type(int);
int _set_fmode(int);
_invalid_parameter_handler _set_invalid_parameter_handler(_invalid_parameter_handler);
int _setmode(int, int);
intptr_t _spawnv(int, const char *, const char *const *);
long long _time64(long long *);
clock_t clock(void);
int putchar(int);
int system(const char *);
void ExitProcess(UINT);
HANDLE GetStdHandle(DWORD);
BOOL WriteFile(HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED);
BOOL FreeLibrary(HMODULE);
ULONGLONG GetTickCount64(void);
BOOL CreatePipe(PHANDLE, PHANDLE, LPSECURITY_ATTRIBUTES, DWORD);
BOOL SetHandleInformation(HANDLE, DWORD, DWORD);
DWORD GetCurrentDirectoryW(DWORD, LPWSTR);
HANDLE FindFirstFileW(LPCWSTR, LPWIN32_FIND_DATAW);
BOOL FindNextFileW(HANDLE, LPWIN32_FIND_DATAW);
DWORD GetFileAttributesW(LPCWSTR);
BOOLEAN CreateSymbolicLinkW(LPCWSTR, LPCWSTR, DWORD);
BOOL DeleteFileW(LPCWSTR);
BOOL MoveFileExW(LPCWSTR, LPCWSTR, DWORD);
int _wopen(const wchar_t *, int, ...);
errno_t _chsize_s(int, long long);
int _wrmdir(const wchar_t *);
struct tm *_localtime64(const long long *);
struct tm *_gmtime64(const long long *);
long long _mktime64(struct tm *);
size_t strlen(const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
HANDLE __cx_win_create_out(LPCSTR, LPSECURITY_ATTRIBUTES);
BOOL __cx_win_spawn(LPSTR, LPSTARTUPINFOA, LPPROCESS_INFORMATION);
BOOL __cxrt_win_spawn_suspend(LPSTR, LPSTARTUPINFOA, LPPROCESS_INFORMATION);
int __cx_win_w2u8(LPCWSTR, int, LPSTR, int);
