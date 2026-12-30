/* Names the loader: with this unit the image is dynamic, and a library may start threads (tools/check-tape-foreign-stack.cx). */
#include <dlfcn.h>
void *(*host_load)(const char *, int) = dlopen;
