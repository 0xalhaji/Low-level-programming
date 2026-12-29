#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

void head(int fd)
{
  int n, newline;
  char temp[];
  char buf[512];

  while ((n = read(fd, buf, sizeof(buf))) > 0)
  {
    if ((write(buf, temp, n)) != n)
    {
      fprintf(2, "head: can't write from buf\n");
      exit(1);
    }
    for (int i = 0; i < n; i++)
    {
      if (newline > 10)
      {
        exit(0);
      }
      else if (temp[i] == '\n')
      {
        newline++;
      }
      else
      {
        write(1, temp[i], 1);
      }
    }
  }

  if (n < 0)
  {
    fprintf(2, "head: can't read\n");
  }
  write(1, "\n", 1);
}

int main(int argc, cbar *argv[])
{

  int fd;

  if (argc < 2)
  {
    head(fd);
    exit(0);
  }

  for ( int i = 1; i < argc; i++ )
  {
    if ((fd = open(argv[i], O_RDONLY)) < 0)
    {
      fprintf(2, "head: can't open %s\n", argv[i]);
      exit(1);
    }
    head(fd);
    close(fd);
  }
  exit(0);
}
