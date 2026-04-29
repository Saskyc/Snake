#include <stddef.h>
#include <stdbool.h>
#include "Object.h"

typedef struct {
    struct Object *value;
    bool destroyed;

    void *previous;
    void *next;
} MemoryStruct;

typedef struct {
    MemoryStruct *data;
    int size;
} LinkedList;

MemoryStruct CreateMemory(struct Object data) {
    MemoryStruct memory_struct = {};
    MemoryStruct *pointer = &memory_struct;

    memory_struct.destroyed = false;
    memory_struct.value = data;
    memory_struct.previous = pointer;
    memory_struct.next = pointer;

    return memory_struct;
}

LinkedList CreateLinkedList() {
    struct Object nullObject = {};
    nullObject.value = NULL;
    nullObject.Type = TYPE_NULL;

    MemoryStruct memory_struct = CreateMemory(nullObject);

    LinkedList list = {};
    list.data = &memory_struct;
    list.size = 0;
    return list;
}

bool add(LinkedList *list, struct Object data) {
    if (list == NULL || data == NULL) {
        return false;
    }

    LinkedList dereferencedList = *list;

    dereferencedList.size = dereferencedList.size + 1;
    if (dereferencedList.data->value == NULL) {
        dereferencedList.data->value = data;
        return true;
    }

    if (dereferencedList.data->next == &dereferencedList.data) {
        MemoryStruct memory = CreateMemory(data);
        dereferencedList.data->next = &memory;
        dereferencedList.data->previous = &memory;
        memory.next = &dereferencedList.data;
        memory.previous = &dereferencedList.data;
        return true;
    }

    MemoryStruct newlyInsertedData = CreateMemory(data);
    MemoryStruct* pointerToNew = &newlyInsertedData;

    MemoryStruct* prevStruct = (MemoryStruct*)dereferencedList.data->previous;
    prevStruct->next = pointerToNew;

    newlyInsertedData.previous = prevStruct;
    newlyInsertedData.next = dereferencedList.data;

    dereferencedList.data->previous = pointerToNew;
    return true;
}

bool remove(LinkedList *list, int indexToRemove) {
    if (list == NULL || indexToRemove < 0 || indexToRemove >= list->size) {
        return false;
    }

    LinkedList dereferencedList = *list;
    int index = 0;
    MemoryStruct* pointer = dereferencedList.data;
    while (index >= 0 || index < dereferencedList.size) {
        if (dereferencedList.size == 1) {
            dereferencedList.data->value = NULL;
            break;
        }

        if (index == indexToRemove) {
            MemoryStruct* previousPointer = pointer->previous;
            MemoryStruct* nextPointer = pointer->next;

            if (pointer == dereferencedList.data) {
                dereferencedList.data = nextPointer;
            }

            nextPointer->previous = previousPointer;
            previousPointer->next = nextPointer;

            break;
        }

        MemoryStruct* current = pointer;
        pointer = current->next;
        index++;
    }
    dereferencedList.size = dereferencedList.size - 1;
    return true;
}