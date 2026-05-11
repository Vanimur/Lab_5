#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

struct point {
    int x;
    int y;
    struct point *next;
};

bool addToHead(struct point **list, int x,int y)
{
 struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
if (PtrIx)
 {
PtrIx->x = x;
  PtrIx->y = y;
  PtrIx->next = NULL;

  if (*list == NULL)
   *list = PtrIx;
  else
  {
   PtrIx->next = *list;
   *list = PtrIx;
  }
 return true;
 }
return false;
}

struct point * addBeforeSpecific(struct point **list, int x, int y, int set_x, int set_y){
    if (*list == NULL || list == NULL) return NULL;

    if ((*list)->x == x && (*list)->y == y) {
            addToHead(list, set_x, set_y);
            return *list;
    }

    struct point *current = NULL;
    for (current = *list; current->next && ((current->next)->x != x || (current->next)->y != y); current = current->next);

    if (current){
        struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
        if (PtrIx == NULL) return NULL;
        PtrIx->x = set_x;
        PtrIx->y = set_y;
        PtrIx->next = current->next;
        current->next = PtrIx;
        return PtrIx;
    }
    return NULL;
}

int main()
{
    struct point *head = NULL;
    for (int i = 0; i < 10; i++){
        addToHead(&head, i, i);
    }

    addBeforeSpecific(&head, 5,5, 0, 0);

    struct point *ptrIx = NULL;//Объявили рабочую переменную
    ptrIx = head; // Устанавливаем ее на начала списка

    while (ptrIx){
        printf("point(%d,%d)\n", ptrIx->x, ptrIx->y);
        ptrIx = ptrIx->next;
    }
    return 0;
}
