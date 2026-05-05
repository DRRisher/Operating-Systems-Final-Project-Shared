#include "types.h"
#include "stat.h"
#include "user.h"

static void
usage(void)
{
  printf(2, "usage: strace command [args...]\n");
}

int
main(int argc, char *argv[])
{
  int pid;

  if(argc < 2){
    usage();
    exit();
  }

  if(trace(1) < 0){
    printf(2, "strace: could not enable tracing\n");
    exit();
  }

  pid = fork();

  if(pid < 0){
    trace(0);
    printf(2, "strace: fork failed\n");
    exit();
  }

  if(pid == 0){
    exec(argv[1], &argv[1]);
    printf(2, "strace: exec %s failed\n", argv[1]);
    exit();
  }

  wait();

  if(trace(0) < 0){
    printf(2, "strace: could not disable tracing\n");
    exit();
  }

  exit();
}
