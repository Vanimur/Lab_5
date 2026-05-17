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
        printf("List empty.\n\n");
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
    printf("\n\n");
}

int main()
{
    struct point *head = NULL;
    // for (int i = 0; i < 1; i++){
    //     addToHead(&head, i, i);
    // }

    // addAtPos(&head, 0, 99, 99);

    // printList(&head);

    printf("Empty Add:\n");
    addToHead(&head, 1, 11);
    printList(&head);
    clear(&head);

    printf("Basic list:\n");
    addToTail(&head, 20, 20);
    addToHead(&head, 10, 10);
    addToTail(&head, 30, 30);
    printList(&head);

    printf("Add to Pos:\n");
    addAtPos(&head, 0, 5, 5); // начало
    addAtPos(&head, 2, 15, 15); // середина
    addAtPos(&head, 5, 40, 40); // хвост
    addAtPos(&head, 100, 999, 999); // несуществующая
    printList(&head);

    printf("Add after:\n");
    addAfter(&head, 5, 5, 7, 7);   // после первого
    addAfter(&head, 15, 15, 17, 17); // посередине
    addAfter(&head, 40, 40, 45, 45); // хвост
    printList(&head);

    printf("Add Before:\n");
    addBefore(&head, 5, 5, 3, 3);   // перед первым
    addBefore(&head, 17, 17, 16, 16); // посередине
    printList(&head);

    printf("Find:\n");
    struct point *found = Find(&head, 17, 17);
    if (found != NULL) printf("Find: (%d, %d)\n", found->x, found->y);
    if (Find(&head, 999, 999) == NULL) printf("Not found\n\n\n");

    printf("=====DELETE=====\n");
    delHead(&head);
    delTeil(&head);
    printList(&head);

    printf("Del Pos (first):\n");
    delPos(&head, 0);
    printList(&head);

    printf("Del Pos (middle):\n");
    delPos(&head, 3);
    printList(&head);

    printf("Del Pos (teil):\n");
    delPos(&head, 6);
    printList(&head);

    if (delPos(&head, 100) == false) printf("Non-existent delele: Correct\n\n");

    printf("Del Node (first):\n");
    delNode(&head, 7, 7);
    printList(&head);

    printf("Del Node (middle):\n");
    delNode(&head, 15, 15);
    printList(&head);

    printf("Del Node (teil):\n");
    delNode(&head, 30, 30);
    printList(&head);

    if (delNode(&head, 999, 999) == false) printf("Non-existent delele: Correct\n\n");

    printf("Clear List:\n");
    clear(&head);
    printList(&head);

    addToHead(&head, 100, 100);
    printList(&head);

    delTeil(&head);
    printf("Del One Teil:\n");
    printList(&head);

    addToHead(&head, 200, 200);
    delHead(&head);
    printf("Del One Head:\n");
    printList(&head);

    return 0;
}
