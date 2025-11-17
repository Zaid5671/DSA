#include <stdio.h>
#include <stdlib.h>

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    }

void maxHeapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
        }

    if (right < n && arr[right] > arr[largest]) {
        largest = right;
        }

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        maxHeapify(arr, n, largest);
        }
    }

void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
        }
    }

int extractMax(int arr[], int* n) {
    if (*n <= 0) {
        printf("Heap is empty.\n");
        return -1;
        }

    int maxVal = arr[0];

    arr[0] = arr[*n - 1];
    (*n)--;

    maxHeapify(arr, *n, 0);

    return maxVal;
    }

void heapSortAscending(int arr[], int n) {
    buildMaxHeap(arr, n);

    printf("Sorting in ascending order:\n");
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        maxHeapify(arr, i, 0);
        }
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

    buildMaxHeap(heapArr, heapSize);
    printArray(heapArr, heapSize, "After building Max-Heap");

    printf("\n--- Extracting Max ---\n");
    int maxVal = extractMax(heapArr, &heapSize);
    printf("Extracted Max: %d\n", maxVal);
    printArray(heapArr, heapSize, "Heap after extraction");

    printf("\n--- Heap Sort (Ascending) ---\n");
    int* sortArr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) sortArr[i] = arr[i];

    heapSortAscending(sortArr, n);
    printArray(sortArr, n, "Sorted Array");

    free(heapArr);
    free(sortArr);

    return 0;
    }