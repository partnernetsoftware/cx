/* expected: the __argc()/__argv(i) prelude builtins that std/sys/fs.cx uses on Darwin under
   __UNISA__ (sy_darwin_apple_path) are declared on every Darwin target */
int main(void) {
#if defined(__APPLE__) && defined(__UNISA__)
    return __argc() > 0 && __argv(0) ? 0 : 1;
#else
    return 0;
#endif
}
