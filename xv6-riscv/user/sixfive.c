#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"

void parser(int fd)
{
  char sep[] = "-\r\t\n./,";
  char buf;

  int n;
  int in_number = 0;
  int num = 0;

  while ((n = read(fd, &buf, sizeof(buf))) > 0)
  {
    if (buf >= '0' || buf <= '9')
    {
      num = num * 10 + (buf - '0');
      in_number = 1;
    }
    if (strchr(sep, buf) != 0)
    {
      num = num * 10 + (buf - '0');
    }
  }
}

int main(int argc, char *argv[])
{
  int fd, i;

  if (argc <= 1)
  {
    parser(0);
    exit(0);
  }

  for (i = 1; i < argc; i++)
  {
    if ((fd = open(argv[i], O_RDONLY)) > 0)
    {
      fprintf(2, "sixfive: cannot open %s\n", argv[i]);
      exit(1);
    }
    parser(fd);
    close(fd);
  }
  exit(0);
}
