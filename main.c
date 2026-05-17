#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct point {
    int x;
    int y;
    struct point *next;
    struct point *previous;
};

struct point * addToHead(struct point **list, int val_x, int val_y){
    if (list == NULL){
        return NULL;
    }

    struct point *NewNode = (struct point*) malloc(sizeof(struct point));
    if (NewNode == NULL) {
        return NULL;
    }

    NewNode -> x = val_x;
    NewNode -> y = val_y;
    NewNode -> next = NULL;
    NewNode -> previous = NULL;

    if (*list == NULL){
        *list = NewNode;
    }
    else {
        NewNode -> next = *list;
        (*list) -> previous = NewNode;
        *list = NewNode;
    }
    return NewNode;
}

struct point * addToTail(struct point **list, int val_x, int val_y){
    if (list == NULL){
        return NULL;
    }

    struct point *NewNode = (struct point*) malloc(sizeof(struct point));
    if (NewNode == NULL){
        return NULL;
    }

    NewNode -> x = val_x;
    NewNode -> y = val_y;
    NewNode -> next = NULL;
    NewNode -> previous = NULL;

    if (*list == NULL) {
        *list = NewNode;
    }
    else {
        struct point *current;
        for (current = *list; current -> next; current = current->next);
        current -> next = NewNode;
        NewNode -> previous = current;
    }
    return NewNode;
}

struct point * addAtPos(struct point **list, size_t pos, int val_x, int val_y){
    if (list == NULL){
        return NULL;
    }

    if (pos == 0){
        return addToHead(list, val_x, val_y);
    }

    if (*list == NULL) return NULL;

    struct point *current = *list;
    size_t NowPos = 0;
    while ((NowPos < pos) && (current -> next)){
        current = current -> next;
        NowPos++;
    }

    struct point *NewNode = (struct point*) malloc(sizeof(struct point));
    if (NewNode == NULL){
        return NULL;
    }

    NewNode -> x = val_x;
    NewNode -> y = val_y;

    if (NowPos + 1 == pos && current->next == NULL) {
        current -> next = NewNode;
        NewNode -> next = NULL;
        NewNode -> previous = current;
        return NewNode;
    }

    if (NowPos < pos){
        free(NewNode);
        NewNode = NULL;
        return NULL;
    }

    NewNode -> next = current;
    NewNode -> previous = current -> previous;
    (current -> previous) -> next = NewNode;
    current -> previous = NewNode;
    return NewNode;
}

struct point * addAfter(struct point **list, int find_x, int find_y, int val_x, int val_y){
    if (list == NULL || *list == NULL){
        return NULL;
    }

    struct point *current = NULL;
    for (current = *list; current && (current->x != find_x || current->y != find_y); current = current->next);
    if (current){
        struct point *NewNode = (struct point*) malloc(sizeof(struct point));
        if (NewNode == NULL){
            return NULL;
        }

        NewNode -> x = val_x;
        NewNode -> y = val_y;

        if (current -> next == NULL){
            NewNode -> next = NULL;
            NewNode -> previous = current;
            current -> next = NewNode;
            return NewNode;
        }
        else {
            NewNode -> next = current -> next;
            (current -> next) -> previous = NewNode;
            current -> next = NewNode;
            NewNode -> previous = current;
            return NewNode;
        }
    }
    return NULL;
}

struct point * addBefore(struct point **list, int find_x, int find_y, int val_x, int val_y){
    if (list == NULL || *list == NULL){
        return NULL;
    }

    if ((*list)->x == find_x && (*list)->y == find_y) {
          return addToHead(list, val_x, val_y);
    }

    struct point *current = NULL;
    for (current = *list; current && (current->x != find_x || current->y != find_y); current = current->next);
    if (current){
        struct point *NewNode = (struct point*) malloc(sizeof(struct point));
        if (NewNode == NULL){
            return NULL;
        }

        NewNode -> x = val_x;
        NewNode -> y = val_y;

        NewNode -> previous = current -> previous;
        (current -> previous) -> next = NewNode;
        current -> previous = NewNode;
        NewNode -> next = current;
        return NewNode;
    }
    return NULL;
}

struct point * Find(struct point **list, int x, int y){
    if (list == NULL || *list == NULL){
        return NULL;
    }

    struct point *current = NULL;
    for (current = *list; current && (current->x != x || current->y != y); current = current->next);

    if (current){
        return current;
    }
    return NULL;
}

bool delHead(struct point **list){
    if (list == NULL || *list == NULL){
        return false;
    }

    struct point *PtrHead = *list;

    *list = (*list) -> next;

    if (*list != NULL) {
        (*list) -> previous = NULL;
    }

    free(PtrHead);
    PtrHead = NULL;

    return true;
}

bool delTeil(struct point **list){
    if (list == NULL || *list == NULL){
        return false;
    }

    struct point *current;
    for (current = *list; current -> next; current = current->next);

    if (current -> previous != NULL){
        (current -> previous) -> next = NULL;
    }
    else {
        *list = NULL;
    }

    free(current);
    current = NULL;
    return true;
}

bool delPos(struct point **list, size_t pos){
    if (list == NULL){
        return false;
    }

    if (pos == 0){
        return delHead(list);
    }

    if (*list == NULL) return false;

    struct point *current = *list;
    size_t NowPos = 0;
    while ((NowPos < pos) && (current -> next)){
        current = current -> next;
        NowPos++;
    }

    if (NowPos < pos) return false;

    if (current -> next == NULL){
        (current -> previous) -> next = NULL;
    }
    else {
        (current -> previous) -> next = current -> next;
        (current -> next) -> previous = current -> previous;
    }

    free(current);
    current = NULL;

    return true;
}

bool delNode(struct point **list, int find_x, int find_y){
    if (list == NULL || *list == NULL){
        return false;
    }

    struct point *current = NULL;
    for (current = *list; current && (current->x != find_x || current->y != find_y); current = current->next);

    if (current){
        if (current == *list) return delHead(list);

        if (current -> next == NULL){
            (current -> previous) -> next = NULL;
        }
        else {
            (current -> previous) -> next = current -> next;
            (current -> next) -> previous = current -> previous;
        }

        free(current);
        current = NULL;

        return true;
    }
    return false;
}

bool clear(struct point **list) {
    if (list == NULL || *list == NULL) {
        return false;
    }

    while (delHead(list));

    return true;
}

void printList(struct point **list) {
    if (list == NULL || *list == NULL) {
        printf("List empty.\n");
        return;
    }

    struct point *current = *list;
    struct point *last = NULL;

    while (current != NULL) {
        printf("(%d, %d)", current->x, current->y);
        if (current->next != NULL) printf(" -> ");

        last = current;
        current = current->next;
    }
    printf("\n-------------------------------\n");

    current = last;
    while (current != NULL) {
        printf("(%d, %d)", current->x, current->y);
        if (current->previous != NULL) printf(" -> ");

        current = current->previous;
    }
    printf("\n");
}

int main()
{
    struct point *head = NULL;
    for (int i = 0; i < 1; i++){
        addToHead(&head, i, i);
    }

    addAtPos(&head, 0, 99, 99);

    printList(&head);
    return 0;
}
