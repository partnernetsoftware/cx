#pragma cx module cxmod_host
#pragma cx export cxmod_host_identity, cxmod_host_errno, cxmod_host_symlink
#include "cxmod_host.h"

int cxmod_host_identity(const char *path, long long *id) { return cxm_native_identity(path, id); }
int cxmod_host_errno(void) { return cxm_native_errno(); }
int cxmod_host_symlink(const char *path) { return cxm_native_symlink(path); }
