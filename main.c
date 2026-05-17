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
int main()
{
    printf("Hello World!\n");
    return 0;
}
