#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <sys/time.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <time.h>

#define MMAP_SIZE ((uint64_t)96*1024*1024*1024)

#include <omp.h>
int main(int argc, char** argv){

  uint64_t sz = MMAP_SIZE;
  if (argc==2)
    sz = (uint64_t)atoi(argv[1])*1024*1024*1024;


  printf("FEMU cxl-ssd device Warm-up:\n\t Trigger EPT_VIOLATION for all pages\n");
  int fd = open("/dev/dax0.0", O_RDWR);
  if (fd < 0) {
    perror("open: ");
    exit(0);
  }

  uint64_t *cxl = (uint64_t*)mmap(NULL, sz, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
  if (cxl == MAP_FAILED) {
    perror("mmap: ");
    exit(0);
  }
  int a = 0;
  printf("Size: %.1f GB\n", sz/1024./1024./1024.);

  #pragma omp parallel for num_threads(8)
  for (uint64_t i=0;i<sz/8;i+=4096/8) {
    cxl[i] = 0;
  }

  munmap(cxl, sz);

  close(fd);
  printf("Done\n");
  return 0;
}

