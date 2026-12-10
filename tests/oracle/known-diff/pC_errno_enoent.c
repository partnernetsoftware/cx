#include <stdio.h>
#include <errno.h>
int main(void){
  errno=0;
  FILE*f=fopen("cx_oracle_no_such_dir_zz/missing.txt","r");
  printf("null %d\n",f==NULL);
  printf("enoent %d\n",errno==ENOENT);
  errno=0;
  f=fopen("cx_oracle_missing_file_zz.txt","r");
  printf("null %d\n",f==NULL);
  printf("enoent %d\n",errno==ENOENT);
  printf("done\n");
  return 0;}
