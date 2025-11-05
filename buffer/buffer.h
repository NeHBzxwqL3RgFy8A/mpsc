#ifndef _BUFFER_H_
#define _BUFFER_H_

#include <stdbool.h>

#define VALID_WRITE 0
#define CLAIM_WRITE 1

typedef struct {
  char* commit_state;
  int size;
  
  int next_valid_write;
  int last_valid_read;
} commit_buffer;

bool initBuffer(int size, commit_buffer** ret);
void destBuffer(commit_buffer* cb);

bool get_next_commit(volatile commit_buffer* cb, int* commit_id);
int validate_write(volatile commit_buffer* cb, int commit_id);

#endif
