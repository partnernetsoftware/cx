ENTRY(main)
SECTIONS {
  . = 0;
  .code : { *(.text.entry) *(.text .text.*) *(.rodata .rodata.*) . = ALIGN(16); }
  ASSERT(main == 0, "main must be first")
  /DISCARD/ : { *(.comment .note* .eh_frame* .llvm_addrsig) }
  __cx_errno_ptr = SIZEOF(.code) + 0;
  calloc = SIZEOF(.code) + 16;
  clock_gettime = SIZEOF(.code) + 32;
  closedir = SIZEOF(.code) + 48;
  exit = SIZEOF(.code) + 64;
  fclose = SIZEOF(.code) + 80;
  feof = SIZEOF(.code) + 96;
  ferror = SIZEOF(.code) + 112;
  fopen = SIZEOF(.code) + 128;
  fread = SIZEOF(.code) + 144;
  free = SIZEOF(.code) + 160;
  fwrite = SIZEOF(.code) + 176;
  getenv = SIZEOF(.code) + 192;
  malloc = SIZEOF(.code) + 208;
  memcmp = SIZEOF(.code) + 224;
  memcpy = SIZEOF(.code) + 240;
  opendir = SIZEOF(.code) + 256;
  puts = SIZEOF(.code) + 272;
  readdir = SIZEOF(.code) + 288;
  realloc = SIZEOF(.code) + 304;
  slot_stdout = SIZEOF(.code) + 320;
  strcmp = SIZEOF(.code) + 336;
  write = SIZEOF(.code) + 352;
}
