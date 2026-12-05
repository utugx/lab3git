#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sort.h"

static void print_mas(int *mas, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", mas[i]);
    }
    printf("\n");
}

int main(void) {
    int mnval, mxval, n, mod, choice;

    printf("Enter array parameters:\n");
    printf("  mnval - minimum element value\n");
    printf("  mxval - maximum element value\n");
    printf("  n     - array size (number of elements > 0)\n");
    printf("  mod   - fill mode (0 - ascending, 1 - descending, other - random)\n");
    printf("Enter mnval mxval n mod: ");

    if (scanf("%d %d %d %d", &mnval, &mxval, &n, &mod) != 4 || n <= 0) {
        printf("Invalid array parameters.\n");
        return 0;
    }

    if (mnval > mxval) {
        int perem = mnval;
        mnval = mxval;
        mxval = perem;
    }

    srand(time(NULL));

    int *mas = fill(mnval, mxval, n, mod);
    if (mas == NULL) {
        printf("Memory allocation error.\n");
        return 0;
    }

    printf("Initial array: ");
    print_mas(mas, n);

    printf("Choose sorting algorithm:\n");
    printf("1 - sort_simple (simple sort with index reset)\n");
    printf("2 - sort_exchange (exchange sort in reverse pass)\n");
    printf("3 - sort_insertion (insertion sort)\n");
    printf("4 - sort_selection (selection sort by maximum)\n");
    printf("5 - sort_merge (merge sort)\n");
    printf("Your choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid sort choice input.\n");
        free(mas);
        return 0;
    }

    if (choice == 1) {
        sort_simple(mas, n);
    } else if (choice == 2) {
        sort_exchange(mas, n);
    } else if (choice == 3) {
        sort_insertion(mas, n);
    } else if (choice == 4) {
        sort_selection(mas, n);
    } else if (choice == 5) {
        sort_merge(mas, n);
    } else {
        printf("Unknown sort algorithm number.\n");
        free(mas);
        return 0;
    }

    printf("Sorted array: ");
    print_mas(mas, n);

    free(mas);
    return 0;
}

/*

ТЕСТИРОВАНИЕ:

1 10 10 2
1 -> 7 2 10 4 1 8 4 9 3 6 -> 1 2 3 4 4 6 7 8 9 10 (рандом 1..10, 1 сорт)

1 10 10 2
2 -> рандом 1..10 -> по возр (2 сорт)

1 10 10 2
3 -> рандом 1..10 -> по возр (3 сорт)

1 10 10 2
4 -> рандом 1..10 -> по возр (4 сорт)

1 10 10 2
5 -> рандом 1..10 -> по возр (5 сорт)

1 5 6 0
1 -> 1 2 3 4 5 6 -> 1 2 3 4 5 6 (возр, 1 сорт)

1 5 6 0
2 -> 1 2 3 4 5 6 -> 1 2 3 4 5 6 (возр, 2 сорт)

-5 2 8 0
3 -> -5 -4 -3 -2 -1 0 1 2 -> -5 -4 -3 -2 -1 0 1 2 (возр с нулем и минусами, 3 сорт)

1 5 6 0
4 -> 1 2 3 4 5 6 -> 1 2 3 4 5 6 (возр, 4 сорт)

1 5 6 0
5 -> 1 2 3 4 5 6 -> 1 2 3 4 5 6 (возр, 5 сорт)

1 5 6 1
1 -> 6 5 4 3 2 1 -> 1 2 3 4 5 6 (убыв, 1 сорт)

1 5 6 1
2 -> 6 5 4 3 2 1 -> 1 2 3 4 5 6 (убыв, 2 сорт)

-5 2 8 1
3 -> 2 1 0 -1 -2 -3 -4 -5 -> -5 -4 -3 -2 -1 0 1 2 (убыв с минусами, 3 сорт)

0 5 6 1
4 -> 5 4 3 2 1 0 -> 0 1 2 3 4 5 (убыв, 4 сорт)

-10 1 12 1
5 -> 1 0 -1 -2 -3 -4 -5 -6 -7 -8 -9 -10 -> -10..-9..-8..-7..-6..-5..-4..-3..-2..-1..0..1 (убыв, 5 сорт)

5 5 1 2
1 -> 5 -> 5 (n=1, 1 сорт)

5 5 1 2
2 -> 5 -> 5 (n=1, 2 сорт)

5 5 1 2
3 -> 5 -> 5 (n=1, 3 сорт)

5 5 1 2
4 -> 5 -> 5 (n=1, 4 сорт)

-10 10 1 0
5 -> -10 -> -10 (n=1, 5 сорт)

1 10 2 2
3 -> 2 числа [1..10] -> по возр (n=2, 3 сорт)

1 10 2 1
4 -> 2 числа -> по возр (n=2, убыв, 4 сорт)

1 10 0 2 -> Invalid array parameters. (n=0)

1 10 -1 2 -> Invalid array parameters. (n=-1)

1 10 -5 2 -> Invalid array parameters. (n=-5)

7 7 6 2
1 -> 7 7 7 7 7 7 -> 7 7 7 7 7 7 (все 7, 1 сорт)

7 7 6 2
2 -> 7 7 7 7 7 7 -> 7 7 7 7 7 7 (все 7, 2 сорт)

7 7 6 2
3 -> 7 7 7 7 7 7 -> 7 7 7 7 7 7 (все 7, 3 сорт)

7 7 6 2
4 -> 7 7 7 7 7 7 -> 7 7 7 7 7 7 (все 7, 4 сорт)

7 7 6 2
5 -> 7 7 7 7 7 7 -> 7 7 7 7 7 7 (все 7, 5 сорт)

-25 -5 8 2
3 -> рандом -25..-5 -> по возр (только минусы, 3 сорт)

-25 -5 8 2
4 -> рандом -25..-5 -> по возр (только минусы, 4 сорт)

20 -10 7 2
1 -> рандом -10..20 -> по возр (обмен границ mnval > mxval, 1 сорт)

20 -10 7 2
5 -> рандом -10..20 -> по возр (обмен границ mnval > mxval, 5 сорт)

-5 5 6 -1
1 -> рандом -5..5 -> по возр (mod=-1, 1 сорт)

1 100 9 99
3 -> рандом 1..100 -> по возр (mod=99, 3 сорт)

1 10 5 2
0 -> Unknown sort algorithm number. (выбор 0)

1 10 5 2
6 -> Unknown sort algorithm number. (выбор 6)

1 10 5 2
-3 -> Unknown sort algorithm number. (выбор -3)

1 10 5 2
abc -> Invalid sort choice input. (буквы в выборе)

a b c d -> Invalid array parameters. (буквы в параметрах)

1 10 -> Invalid array parameters. (неполный ввод)

1 10 2000000000 2 -> Memory allocation error. (ошибка выделения памяти при большом n)

2147483640 2147483647 5 0
*/