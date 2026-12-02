#include <stdio.h>
#include <stdlib.h>

#define ID_LEN 5

typedef struct {
  size_t capacity;
  size_t len;
  int *id;
  int *occurences;
} Ids;

void init_ids(Ids *ids) {
  ids->capacity = 2;
  ids->len = 0;
  ids->id = malloc(sizeof(int) * ids->capacity);
  ids->occurences = malloc(sizeof(int) * ids->capacity);
}

void push_id(Ids *ids, int id) {
  ids->len++;
  if (ids->len > ids->capacity) {
	ids->capacity *= 2;
    ids->id = realloc(ids->id, ids->capacity * sizeof(int));
    ids->occurences = realloc(ids->occurences, ids->capacity * sizeof(int));
  }
  ids->id[ids->len - 1] = id;
  ids->occurences[ids->len - 1] = 0;
}

void sort_ids_by_occurence(Ids *ids) {
  bool sorted = false;
  while(!sorted){
	bool changed = false;

	for (size_t i = 0; i < ids->len - 1; i++) {
      if (ids->occurences[i] < ids->occurences[i + 1]) {
		changed = true;
		// switch occurences
        int middle = ids->occurences[i];
        ids->occurences[i] = ids->occurences[i + 1];
        ids->occurences[i + 1] = middle;

        // switch ids
        middle = ids->id[i];
        ids->id[i] = ids->id[i + 1];
		ids->id[i + 1] = middle;
	  }
	}

	if(!changed) sorted = true;
  }
}

Ids ids;

int main() {
  init_ids(&ids);

  FILE* input = fopen("./input.txt", "r");
  if (input == nullptr) {
    perror("fopen");
  }

  char current[ID_LEN];
  while (fgets(current, ID_LEN, input) != NULL) {
	current[3] = '\0';
	push_id(&ids, atoi(current));
  }

  for (size_t i = 0; i < ids.len; i++) {
	for (size_t j = 0; j < ids.len; j++) {
	  if(ids.id[i] == ids.id[j]) ids.occurences[i]++;
	}
  }

  sort_ids_by_occurence(&ids);

  for (size_t i = 0; i < ids.len; i++) {
    printf("%i  %i\n", ids.id[i], ids.occurences[i]);
  }
          

  fclose(input);
  return 0;
}
