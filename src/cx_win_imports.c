#pragma cx module cx_win_imports
#pragma cx export win_job_assign, win_job_create, win_module_path, win_replace, win_counter
#pragma cx export win_frequency, win_resume, win_job_stop, win_spawn_suspend, win_spawn_wait

int win_job_assign(void *job, void *process) {
    int AssignProcessToJobObject(void *job, void *process);
    return AssignProcessToJobObject(job, process);
}

void *win_job_create(void *security, const char *name) {
    void *CreateJobObjectA(void *security, const char *name);
    return CreateJobObjectA(security, name);
}

unsigned int win_module_path(void *module, char *path, unsigned int cap) {
    unsigned int GetModuleFileNameA(void *module, char *path, unsigned int cap);
    return GetModuleFileNameA(module, path, cap);
}

int win_replace(const char *from, const char *to, unsigned long flags) {
    int MoveFileExA(const char *from, const char *to, unsigned long flags);
    return MoveFileExA(from, to, flags);
}

int win_counter(void *count) {
    int QueryPerformanceCounter(void *count);
    return QueryPerformanceCounter(count);
}

int win_frequency(void *freq) {
    int QueryPerformanceFrequency(void *freq);
    return QueryPerformanceFrequency(freq);
}

unsigned int win_resume(void *thread) {
    unsigned int ResumeThread(void *thread);
    return ResumeThread(thread);
}

int win_job_stop(void *job, unsigned int code) {
    int TerminateJobObject(void *job, unsigned int code);
    return TerminateJobObject(job, code);
}

int win_spawn_suspend(char *cmd, void *si, void *pi) {
    int __cxrt_win_spawn_suspend(char *cmd, void *si, void *pi);
    return __cxrt_win_spawn_suspend(cmd, si, pi);
}

long long win_spawn_wait(int mode, const char *file, char **argv) {
    long long _spawnv(int mode, const char *file, char **argv);
    return _spawnv(mode, file, argv);
}
