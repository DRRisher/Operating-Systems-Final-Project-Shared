#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int pid;

  printf(1, "tracetest: start pid=%d\n", getpid());
  printf(1, "tracetest: expected calls include getpid, uptime, sleep, fork, wait, write, and exit\n");

  uptime();
  sleep(5);

  pid = fork();

  if(pid < 0){
    printf(2, "tracetest: fork failed\n");
    exit();
  }

  if(pid == 0){
    printf(1, "tracetest: child pid=%d\n", getpid());
    uptime();
    exit();
  }

  wait();

  printf(1, "tracetest: done\n");
  exit();
}
