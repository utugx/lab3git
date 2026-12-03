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