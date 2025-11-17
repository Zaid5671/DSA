#include <stdio.h>
#include <stdlib.h>

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    }

void minHeapify(int arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] < arr[smallest]) {
        smallest = left;
        }

    if (right < n && arr[right] < arr[smallest]) {
        smallest = right;
        }

    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        minHeapify(arr, n, smallest);
        }
    }

void buildMinHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        minHeapify(arr, n, i);
        }
    }

int extractMin(int arr[], int* n) {
    if (*n <= 0) {
        printf("Heap is empty.\n");
        return -1;
        }

    int minVal = arr[0];

    arr[0] = arr[*n - 1];
    (*n)--;

    minHeapify(arr, *n, 0);

    return minVal;
    }

void heapSortDescending(int arr[], int n) {
    buildMinHeap(arr, n);

    int* sortedArr = (int*)malloc(n * sizeof(int));
    int originalSize = n;

    printf("Sorting in descending order:\n");
    for (int i = 0; i < originalSize; i++) {
        sortedArr[i] = extractMin(arr, &n);
        printf("Extracted %d\n", sortedArr[i]);
        }

    for (int i = 0; i < originalSize; i++) {
        arr[i] = sortedArr[i];
        }
    free(sortedArr);
    }

void printArray(int arr[], int n, char* title) {
    printf("%s: ", title);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
        }
    printf("\n");
    }

int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int n = sizeof(arr) / sizeof(arr[0]);

    int* heapArr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) heapArr[i] = arr[i];
    int heapSize = n;

    printArray(heapArr, heapSize, "Original Array");

    buildMinHeap(heapArr, heapSize);
    printArray(heapArr, heapSize, "After building Min-Heap");

    printf("\n--- Extracting Min ---\n");
    int minVal = extractMin(heapArr, &heapSize);
    printf("Extracted Min: %d\n", minVal);
    printArray(heapArr, heapSize, "Heap after extraction");

    printf("\n--- Heap Sort (Descending) ---\n");
    int* sortArr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) sortArr[i] = arr[i];

    heapSortDescending(sortArr, n);
    printArray(sortArr, n, "Sorted Array");

    free(heapArr);
    free(sortArr);

    return 0;
    }