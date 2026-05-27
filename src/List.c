#include "List.h"

void initList(List* list, char* listName){
    list->head = NULL;
    list->tail = NULL;
    list->cant_items = 0;
    list->name = listName;
    list->current = NULL;
    list->currentIdx =-1;
}

void pushList(List* list, void* item){
    NodoItem* newNodo = (NodoItem*)malloc(sizeof(NodoItem));
    newNodo->item = item;
    newNodo->next = NULL;
    newNodo->prev = list->tail;
    if(newNodo->prev != NULL)
        newNodo->prev->next = newNodo;
    list->tail = newNodo;   
    if(list->head == NULL){
        list->head = newNodo;    
    }
    list->cant_items++;
}

void* popList(List* list){
    if(list == NULL || list->tail == NULL){
        return NULL;
    }

    NodoItem* oldTail = list->tail;
    void* returnItem = oldTail->item;

    list->tail = oldTail->prev;

    if(list->tail != NULL){
        list->tail->next = NULL;
    }else{
        list->head = NULL;
    }

    free(oldTail);
    list->cant_items--;

    return returnItem;
}

void* dequeue(List* list){
    if(list == NULL || list->head == NULL){
        return NULL;
    }

    NodoItem* oldHead = list->head;
    void* returnItem = oldHead->item;

    list->head = oldHead->next;

    if(list->head != NULL){
        list->head->prev = NULL;
    }else{
        list->tail = NULL;
    }

    free(oldHead);
    list->cant_items--;

    return returnItem;
}

void* popIn(List* list, int idx){
    if(list == NULL || idx >= list->cant_items || idx < 0){
        return NULL;
    }

    NodoItem* current = list->head;

    for(int i = 0; i < idx; i++){
        current = current->next;
    }

    void* returnItem = current->item;

    if(current == list->head){
        list->head = current->next;
    }

    if(current == list->tail){
        list->tail = current->prev;
    }

    if(current->prev != NULL){
        current->prev->next = current->next;
    }

    if(current->next != NULL){
        current->next->prev = current->prev;
    }

    free(current);
    list->cant_items--;

    list->current = NULL;
    list->currentIdx = -1;

    return returnItem;
}

int isEmpty(List list){
    return list.cant_items == 0;
}

int inList(List list, void* item){
    NodoItem* current = list.head;
    while(current != NULL){
        if(current->item == item){
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void* itemOf(List list, int idx){
    if(idx >= list.cant_items || idx < 0){
        return NULL;
    }
    NodoItem* current = list.head;
    for(int i = 0; i < idx; i++){
        current = current->next;
    }
    return current->item;
}

int indexOf(List list, void* item){
    int idx = 0;
    NodoItem* current = list.head;
    while(current != NULL){
        if(current->item == item){
            return idx;
        }
        current = current->next;
        idx++;
    }
    return -1;
}

int pushItemIn(List* list, void* item, int idx, int freeMemory){
    NodoItem* current = list->head;

    if(idx >= list->cant_items || idx < 0){
        return -1;
    }
    for(int i = 0; i < idx; i++){
        current = current->next;
    }

    if(current == NULL)return -1;

    if(freeMemory)
        free(current->item);
    current->item = item;

    return 1;
}

void destroyList(List* list, int freeItems){
    NodoItem* current = list->head;

    while(current != NULL){
        NodoItem* next = current->next;

        if(freeItems && current->item != NULL){
            free(current->item);
        }

        free(current);
        current = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    list->currentIdx = -1;
    list->cant_items = 0;
}

void* nextItem(List* list){
    if(list->current == NULL){
        list->current = list->head;
        list->currentIdx = 0;
    }else{
        list->current = list->current->next;
        list->currentIdx++;
    }

    if(list->current == NULL){
        return NULL;
    }

    return list->current->item;
}
