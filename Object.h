#include <stdbool.h>
#include "LinkedList.h"
#include "Dictionary.h"

enum Type {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_BOOL,
    TYPE_CHAR,
    TYPE_DICTIONARY,
    TYPE_LINKED_LIST,
    TYPE_NULL,
};

typedef struct Object {
    enum Type Type;
    void *value;
};

int GetTypeSize(struct Object object) {
    if (object.Type == TYPE_INT) {
        return sizeof(int);
    }
    if (object.Type == TYPE_FLOAT) {
        return sizeof(float);
    }
    if (object.Type == TYPE_DOUBLE) {
        return sizeof(double);
    }
    if (object.Type == TYPE_BOOL) {
        return sizeof(bool);
    }
    if (object.Type == TYPE_CHAR) {
        return sizeof(char);
    }
    if (object.Type == TYPE_DICTIONARY) {
        return sizeof(struct Dictionary);
    }
    if (object.Type == TYPE_LINKED_LIST) {
        return sizeof(struct LinkedList);
    }
    if (object.Type == TYPE_NULL) {
        return 0;
    }
    return 0;
}