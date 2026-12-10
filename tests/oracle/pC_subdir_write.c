#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
int main(void){
  const char*dir="cx_oracle_sub_q7";
  const char*p="cx_oracle_sub_q7/out.txt";
  int m=mkdir(dir,0755);
  printf("mkdir %d\n",m==0);
  FILE*f=fopen(p,"w");
  printf("open %d\n",f!=NULL);
  if(!f)return 1;
  size_t n=fwrite("alpha\nbeta\n",1,11,f);
  printf("wrote %d\n",(int)n);
  printf("close %d\n",fclose(f)==0);
  char buf[64];memset(buf,0,sizeof buf);
  f=fopen(p,"r");
  printf("reopen %d\n",f!=NULL);
  if(!f)return 1;
  size_t r=fread(buf,1,sizeof buf-1,f);fclose(f);
  printf("read %d\n",(int)r);
  printf("same %d\n",strcmp(buf,"alpha\nbeta\n")==0);
  printf("unlink %d\n",unlink(p)==0);
  printf("rmdir %d\n",rmdir(dir)==0);
  return 0;}
