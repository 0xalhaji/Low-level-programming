#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


void wc(int fd, char *filename)
{
  char buf[512];
  int word, character, len, inword;

  word = bytes = len = inword = 0;
  int n;

  while ((n = read(fd, buf, sizeof(buf))) > 0)
  {
    for (int i = 0; i < n; i++)
    {
      bytes++;

      if (buf[i] == '\n')
      {
        len++;
      }

      if (strchr(" \t\n\r\v", buf[i]))
      {
        inword = 0;
      }
      else if (!inword)
      {
        word++;
        inword = 1;
      }
    }
  }
  if (n < 0)
  {
    fprintf(2, "xwc: can't read %s\n", filename);
    exit(1);
  }
  printf("%d %d %d %s\n", len, word, bytes, filename);
}

int main(int argc, char *argv[])
{
  int fd;

  if (argc < 2)
  {
    wc(0, "");
    exit(0);
  }

  for (int i = 1; i < argc; i++)
  {
    if ((fd = open(argv[i], O_RDONLY)) < 0)
    {
      fprintf(2, "xwc: can't open %s\n", argv[i]);
      exit(1);
    }
    wc(fd, argv[i]);
    close(fd);
  }
  exit(0);
}
