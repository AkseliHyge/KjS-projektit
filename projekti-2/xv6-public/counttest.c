#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"
#include "syscall.h"

int
main(void)
{
  char buf[16];
  int fd;

  printf(1, "read() alussa: %d\n", getreadcount());

  fd = open("README", O_RDONLY);
  if(fd >= 0) {
    read(fd, buf, sizeof(buf));
    close(fd);
  }

  printf(1, "read() luvun jalkeen: %d\n", getreadcount());
  printf(1, "open() kutsut: %d\n", getsyscallcount(SYS_open, 0));
  printf(1, "write() kutsut: %d\n", getsyscallcount(SYS_write, 0));

  // Nollataan read()-laskuri
  printf(1, "read() ennen nollausta: %d\n", getsyscallcount(SYS_read, 1));
  printf(1, "read() nollauksen jalkeen: %d\n", getreadcount());

  // Virheellinen kutsunumero
  printf(1, "virheellinen kutsu (99): %d\n", getsyscallcount(99, 0));

  exit();
}
