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

int main()
{
    struct point *head = NULL;
    for (int i = 0; i < 10; i++){
        addToHead(&head, i, i);
    }

    struct point *ptrIx = NULL;//Объявили рабочую переменную
    ptrIx = head; // Устанавливаем ее на начала списка

    while (ptrIx){
        printf("point(%d,%d)\n", ptrIx->x, ptrIx->y);
        ptrIx = ptrIx->next;
    }
    return 0;
}
