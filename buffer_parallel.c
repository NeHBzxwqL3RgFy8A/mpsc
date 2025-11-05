#include <stdio.h>
#include <unistd.h>

#include "buffer/buffer.h"

int main() {
  commit_buffer* cb;
  while (!initBuffer(16, &cb));

  pid_t pid = fork();
  if (pid == -1) fprintf(stderr, "fork() failed");
  
  if (pid == 0) {
    for (int i = 0; i < 1000000; i++) {
      int c_id_write = -1;
      int blocks = 1;
      while (!get_next_commit(cb, &c_id_write)) {
	fprintf(stderr, "child sleeping %d", blocks * 2);
	sleep(blocks *= 2);
      }

      fprintf(stderr, "child %d \n", c_id_write);

      validate_write(cb, c_id_write);
    }
  } else {
    for (int i = 0; i < 1000000; i++) {
      int c_id_write = -1;
      int blocks = 1;
      while(!get_next_commit(cb, &c_id_write)) {
	fprintf(stderr, "parent sleeping %d", blocks * 2);
	sleep(blocks *= 2);
      }

      fprintf(stderr, "parent %d \n", c_id_write);

      validate_write(cb, c_id_write);
    } 
  }

  return 0;
}
