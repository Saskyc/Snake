#include <stdlib.h>

#include "Object.h"
#include "HashCode.h"
#include "LinkedList.h"

typedef struct{
    int size;
    struct Object *array;
} Dictionary;

Dictionary CreateDictionary() {
    Dictionary dict = {};
    dict.size = 0;
    dict.array = malloc(sizeof(int) * dict.size);
    return dict;
}

void add(Dictionary *dictionary, struct Object key, struct Object value) {
    if (dictionary == NULL) {
        return;
    }
    int hash = hashCode(key);
    dictionary->array = realloc(dictionary->array, (dictionary->size + 1) * sizeof(int));
    dictionary->array[hash] = value;
}