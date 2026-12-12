# Local changes to TinyCC tests2

Reapply these edits when syncing upstream.

- `137_funcall_struct_args.c:17,22`: change `void main(void)` to `int main(void)` and return 0 after `bug(dot(a), dot(a))`. C99 5.1.2.2.3 leaves the termination status unspecified when the return type of `main` is incompatible with `int`. Keep the structure arguments and compare both stdout and exit status.
