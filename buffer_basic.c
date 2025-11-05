#include <stdio.h>

#include "buffer/buffer.h"

int main() {
  commit_buffer* cb;
  while (!initBuffer(16, &cb));

  for (int i = 0; i < 32; i++) {
    int c_id_write = -1;
    int c_id_val = -1;
    
    get_next_commit(cb, &c_id_write);

    if (i % 4 == 0) c_id_val = validate_write(cb, i/4);


    fprintf(stderr, "attempt %d commit %d validate %d\n", i, c_id_write, c_id_val);
  }

  destBuffer(cb);

  return 0; 
}
