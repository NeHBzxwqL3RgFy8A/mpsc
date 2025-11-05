#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>

#include "buffer.h"

bool __sync_mod_comp_inc(volatile int* ptr, volatile int* comp, int* ret, int mod) {
  int old_ptr = *ptr;
  int temp;
  
  while (old_ptr - *comp < mod) {
    temp = __sync_val_compare_and_swap(ptr, old_ptr, old_ptr + 1);
    if (old_ptr == temp) {
      *ret = old_ptr;
      return true;
    }
    old_ptr = temp;
  }
  
  return false; 
}

bool initBuffer(int size, commit_buffer** ret) {
  //commit_buffer* cb = (commit_buffer*) malloc(sizeof(commit_buffer));

  commit_buffer* cb = (commit_buffer*) mmap(NULL, sizeof(commit_buffer),
					    PROT_READ | PROT_WRITE,
					    MAP_SHARED | MAP_ANONYMOUS,
					    -1, 0);
  if (cb == MAP_FAILED) {
    return false; 
  }
  
  cb->next_valid_write = 0;
  cb->last_valid_read = 0;

  //cb->commit_state = malloc(sizeof(char) * size);
  cb->commit_state = mmap(NULL, sizeof(char) * size,
			  PROT_READ | PROT_WRITE,
			  MAP_SHARED | MAP_ANONYMOUS,
			  -1, 0);
  if (cb->commit_state == MAP_FAILED) {
    munmap(cb, sizeof(commit_buffer));
    return false;
  }
  
  for (int i = 0; i < size; i++) {
    (cb->commit_state)[i] = VALID_WRITE;
  }
  cb->size = size;

  *ret = cb;
  return true;
}

void destBuffer(commit_buffer* cb) {
  //free(cb->commit_state);
  munmap(cb->commit_state, sizeof(char) * cb->size);
  //free(cb);
  munmap(cb, sizeof(commit_buffer));
  return;
}

bool get_next_commit(volatile commit_buffer* cb, int* commit_id) {
  volatile int* next_valid_write = &(cb->next_valid_write);
  volatile int* last_valid_read = &(cb->last_valid_read);

  if (__sync_mod_comp_inc(next_valid_write, last_valid_read, commit_id, cb->size)) {
    (cb->commit_state)[*commit_id % cb->size] = CLAIM_WRITE;
    return true;
  }

  return false; 
}

int validate_write(volatile commit_buffer* cb, int commit_id) {  
  (cb->commit_state)[commit_id % cb->size] = VALID_WRITE;
  volatile int last_valid_read = cb->last_valid_read;

  //if (last_valid_read != commit_id) return last_valid_read;

  do {
    if (last_valid_read == cb->next_valid_write) break;
    last_valid_read++;
  } while ((cb->commit_state)[last_valid_read % cb->size] == VALID_WRITE);

  if (cb->last_valid_read < last_valid_read) cb->last_valid_read = last_valid_read;

  return cb->last_valid_read;
}
