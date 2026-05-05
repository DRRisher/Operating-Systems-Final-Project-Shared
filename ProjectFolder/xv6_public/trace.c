#include "types.h"
#include "stat.h"
#include "user.h"

static void
usage(void)
{
  printf(2, "usage: trace on|off|status\n");
}

int
main(int argc, char *argv[])
{
  int state;

  if(argc != 2){
    usage();
    exit();
  }

  if(strcmp(argv[1], "on") == 0){
    state = trace(1);
  } else if(strcmp(argv[1], "off") == 0){
    state = trace(0);
  } else if(strcmp(argv[1], "status") == 0){
    state = trace(-1);
  } else {
    usage();
    exit();
  }

  if(state < 0){
    printf(2, "trace: invalid trace state\n");
    exit();
  }

  printf(1, "trace %s\n", state ? "on" : "off");
  exit();
}
