#ifndef SORT_H
#define SORT_H

// Выделяет память и заполняет массив размера n числами в диапазоне [mnval, mxval].
// mod: 0 - по возрастанию, 1 - по убыванию, другое - случайно.
int* fill(int mnval, int mxval, int n, int mod);

// 1. Гномья сортировка (перебор со сбросом индекса i = -1)
void sort_simple(int *mas, int n);

// 2. Сортировка обменом в обратном проходе с break
void sort_exchange(int *mas, int n);

// 3. Сортировка вставками
void sort_insertion(int *mas, int n);

// 4. Сортировка выбором максимума
void sort_selection(int *mas, int n);

// 5. Сортировка слиянием с вспомогательным массивом aux
void sort_merge(int *mas, int n);

#endif