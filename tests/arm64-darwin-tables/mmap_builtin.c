/* std/sys/mem.cx sym_map: __mmap(0, n, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0).
   expected: builds on osx/arm64 like on osx/x86_64. Part 1 uses literal numbers (isolates the
   __mmap builtin), part 2 the PROT_/MAP_ names (isolates the constant table). */
int main(void) {
    long r = __mmap(0, 4096L, 0L, 0x1002L, -1, 0);
#ifdef CX_REPRO_NAMES
    r = __mmap(0, 4096L, (long)PROT_NONE, (long)(MAP_PRIVATE | MAP_ANON), -1, 0);
#endif
    return r < 0;
}
