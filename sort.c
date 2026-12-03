#include <stdlib.h>
#include "sort.h"

int* fill(int mnval, int mxval, int n, int mod) {
    int i, gap = 0, cntV = mxval - mnval + 1;
    int *mas = (int*)malloc(n * sizeof(int));

    if (mas == NULL) return NULL;

    if (n > cntV) gap = n - cntV;

    for (i = 0; i < n; i++) {
        if (mod == 0) {
            int val = mnval + i - gap;
            if (val < mnval) val = mnval;
            if (val > mxval) val = mxval;
            mas[i] = val;
        } else if (mod == 1) {
            int val = mxval - i + gap;
            if (val < mnval) val = mnval;
            if (val > mxval) val = mxval;
            mas[i] = val;
        } else {
            mas[i] = mnval + rand() % cntV;
        }
    }
    return mas;
}

void sort_simple(int *mas, int n) {
    int i, perem;
    for (i = 0; i < n - 1; i++) {
        if (mas[i] > mas[i + 1]) {
            perem = mas[i];
            mas[i] = mas[i + 1];
            mas[i + 1] = perem;
            i = -1;
        }
    }
}

void sort_exchange(int *mas, int n) {
    int temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j != 0; j--) {
            if (mas[j] < mas[j - 1]) {
                temp = mas[j];
                mas[j] = mas[j - 1];
                mas[j - 1] = temp;
            }
            else break;
        }
    }
}

void sort_insertion(int *mas, int n) {
    int temp;
    for (int i = 1; i < n; i++) {
        temp = mas[i];
        int j = i - 1;

        while (j >= 0 && mas[j] > temp) {
            mas[j + 1] = mas[j];
            j--;
        }
        mas[j + 1] = temp;
    }
}

void sort_selection(int *mas, int n) {
    int i, j, temp, max_idx;
    for (i = n - 1; i > 0; i--) {
        max_idx = 0;
        for (j = 1; j <= i; j++) {
            if (mas[j] > mas[max_idx]) {
                max_idx = j;
            }
        }
        temp = mas[i];
        mas[i] = mas[max_idx];
        mas[max_idx] = temp;
    }
}

static void merge_sort_rec(int *a, int *c, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    merge_sort_rec(a, c, left, mid);
    merge_sort_rec(a, c, mid + 1, right);

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            c[k] = a[i];
            i++;
        } else {
            c[k] = a[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        c[k] = a[i];
        i++;
        k++;
    }

    while (j <= right) {
        c[k] = a[j];
        j++;
        k++;
    }

    for (int b = left; b <= right; b++) {
        a[b] = c[b];
    }
}

void sort_merge(int *mas, int n) {
    if (mas == NULL || n <= 1) {
        return;
    }

    int *aux = (int*)malloc(n * sizeof(int));
    if (aux == NULL) {
        return;
    }

    merge_sort_rec(mas, aux, 0, n - 1);
    free(aux);
}