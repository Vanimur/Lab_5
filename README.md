# Lab 5: Линейный двусвязный список

## Постановка задачи
Реализация базовых операций при работе со списочными структурами, а именно линейным двусвязным списком.

## Структура данных
```c
struct point {
    int x;
    int y;
    struct point *next;
    struct point *previous;
};
```

## Реализованные функции
- `struct point* addToHead(struct point **list, int val_x, int val_y)`
- `struct point* addToTail(struct point **list, int val_x, int val_y)`
- `struct point* addAtPos(struct point **list, size_t pos, int val_x, int val_y)`
- `struct point* addAfter(struct point **list, int find_x, int find_y, int val_x, int val_y)`
- `struct point* addBefore(struct point **list, int find_x, int find_y, int val_x, int val_y)`
- `struct point* Find(struct point **list, int x, int y)`
- `bool delHead(struct point **list)`
- `bool delTail(struct point **list)`
- `bool delPos(struct point **list, size_t pos)`
- `bool delNode(struct point **list, int find_x, int find_y)`
- `bool clear(struct point **list)`
- `void printList(struct point **list)`

## Тестирование
> **Критерий успешного прохождения теста:** после выполнения операций вывод списка в прямом и обратном порядке совпадает.

1. **Добавление в пустой список и очистка.** `addToHead` создает первый узел `(1, 11)`. Функция `clear` успешно обнуляет список.
2. **Базовое построение списка.** Последовательный вызов `addToTail` и `addToHead`: `(10, 10) -> (20, 20) -> (30, 30)`.
3. **Вставка по индексу (`addAtPos`).** Вставка в начало (`pos = 0`), середину (`pos = 2`) и хвост (`pos = 5`). Попытка вставки `pos = 100` отклонена.
4. **Вставка ПОСЛЕ значения (`addAfter`).** Добавление новых точек после головы `(5, 5)`, из середины `(15, 15)` и после хвоста `(40, 40)`.
5. **Вставка ПЕРЕД значением (`addBefore`).** Добавление узла перед текущей головой и внутри списка.
6. **Поиск элемента (`Find`).** Узел `(17, 17)` успешно возвращает свой адрес. Поиск несуществующего `(999, 999)` безопасно возвращает `NULL`.
7. **Удаление границ списка (`delHead` / `delTail`).** Базовое удаление первого и последнего узлов — связи корректно обновляются.
8. **Удаление по индексу (`delPos`).** Удаление головы (`pos = 0`), середины (`pos = 3`) и хвоста (`pos = 6`). Удаление `pos = 100` возвращает `false`.
9. **Удаление по значению (`delNode`).** Поиск по координатам и удаление головы `(7, 7)`, середины `(15, 15)` и хвоста `(30, 30)`. Запрос несуществующей точки возвращает `false`.
10. **Полная очистка (`clear`).** Корректное освобождение памяти всех узлов.
11. **Работа с единственным элементом.** При удалении последнего узла указатель на голову списка корректно сбрасывается в `NULL`.