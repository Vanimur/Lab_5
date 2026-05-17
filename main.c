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

struct point * addAtPos(struct point **list, size_t Pos, int val_x, int val_y){
    if (list == NULL){
        return NULL;
    }

    if (((*list == NULL) && (Pos == 0)) || (Pos == 0)){
        return addToHead(list, val_x, val_y);
    }

    if (*list == NULL) return NULL;

    struct point *current = *list;
    size_t NowPos = 0;
    while ((NowPos < Pos) && (current -> next)){
        current = current -> next;
        NowPos++;
    }

    if (NowPos < Pos) return NULL;

    struct point *NewNode = (struct point*) malloc(sizeof(struct point));
    if (NewNode == NULL){
        return NULL;
    }

    NewNode -> x = val_x;
    NewNode -> y = val_y;
    NewNode -> next = current;
    NewNode -> previous = current -> previous;
    (current -> previous) -> next = NewNode;
    current -> previous = NewNode;
    return NewNode;
}

int main()
{
    printf("Hello World!\n");
    return 0;
}
