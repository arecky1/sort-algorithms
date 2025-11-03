#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <cmath>

using namespace std;
using namespace std::chrono;

template <typename T>
void merge(T A[], int left, int mid, int right, long long& opCount) {
    // Alokacja tablicy pomocniczej
    T* c = new T[right - left + 1];
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        opCount++;
        if (A[i] < A[j]) {
            c[k++] = A[i++];
            opCount++;
        }
        else {
            c[k++] = A[j++];
            opCount++;
        }
    }

    while (i <= mid) {
        c[k++] = A[i++];
        opCount++;
    }

    while (j <= right) {
        c[k++] = A[j++];
        opCount++;
    }

    for (int l = 0; l < k; ++l) {
        A[left + l] = c[l];
        opCount++;
    }

    // Zwolnienie pamięci
    delete[] c;
}

template <typename T>
void mergeSort(T arr[], int left, int right, long long& opCount) {

    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid, opCount);
        mergeSort(arr, mid + 1, right, opCount);
        merge(arr, left, mid, right, opCount);
    }
}

template <typename T>
void merge(T A[], int left, int mid, int right) {
    int size = right - left + 1;
    T* c = new T[size];
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (A[i] < A[j]) {
            c[k++] = A[i++];
        }
        else {
            c[k++] = A[j++];
        }
    }

    while (i <= mid) {
        c[k++] = A[i++];
    }

    while (j <= right) {
        c[k++] = A[j++];
    }

    for (int l = 0; l < k; ++l) {
        A[left + l] = c[l];
    }

    delete[] c; // zwolnienie pamięci
}


template <typename T>
void mergeSort(T arr[], int left, int right) {
   
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }

}

template <typename T>
void reversedMergeSort(T arr[], int left, int right) {
    
    mergeSort(arr, left, right);

    for (int i = 0; i < right/2; ++i) {
        T temp = arr[right - i];
        arr[right - i] = arr[i];
        arr[i] = temp;
    }

}

void mergeTests(int size, double percent) {
    long long sumOpCount = 0;
    long long sumTime = 0;
    srand(time(0));

    for (int i = 0; i < 100; i++) {
       
        int* array = new int[size];
        for (int k = 0; k < size; ++k) {
            array[k] = rand() % size + 1;
        }

        // Wstępne sortowanie 99.7%
       // mergeSort(array, 0, percent * (size - 1));

        reversedMergeSort(array, 0, size - 1);

        // Pomiar liczby operacji i czasu sortowania
        long long opCount = 0;
        auto t1 = high_resolution_clock::now();
        mergeSort(array, 0, size - 1, opCount);
        auto t2 = high_resolution_clock::now();
        long long time = duration_cast<nanoseconds>(t2 - t1).count();

        sumOpCount += opCount;
        sumTime += time;

        delete[] array;
    }

    cout << "Sredni czas dla " << size << " elementow: (mergesort) " << sumTime / 100 << " ns" << endl;
    cout << "Srednia liczba operacji: " << sumOpCount / 100 << endl;
}

int median(int a, int b, int c) {
    int result = 0;

    if ((a <= b && b <= c) || (c <= b && b <= a)) {
        result = b;
    }
    else if ((b <= a && a <= c) || (c <= a && a <= b)) {
        result = a;
    }
    else {
        result = c;
    }

    return result;
}


int partition(int array[], int start, int end) {

        int a = array[start];
        int b = array[(start + end) / 2];
        int c = array[end];
        int pivot = median(a, b, c);

        int pivotIndex = start;
        if (array[(start + end) / 2] == pivot) {
            pivotIndex = (start + end) / 2;
        }
        else if (array[end] == pivot) {
            pivotIndex = end;
        }

        if (pivotIndex != end) {
            int tmp = array[pivotIndex];
            array[pivotIndex] = array[end];
            array[end] = tmp;
        }

        int i = start - 1;

        for (int j = start; j <= end - 1; j++) {
            if (array[j] < pivot) {
                i++;
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }

        i++;

        int temp = array[i];
        array[i] = array[end];
        array[end] = temp;

        return i;
    }

 void quickSort(int array[], int start, int end) {

        if (end <= start) return;

        int pivot = partition(array, start, end);

        quickSort(array, start, pivot - 1);
        quickSort(array, pivot + 1, end);
   
    }

 long long int partition(int array[], int start, int end, long long& opCount) {

     opCount++;
     int a = array[start];
     int b = array[(start + end) / 2];
     int c = array[end];
     int pivot = median(a, b, c);
     opCount++;

     int pivotIndex = start;
     if (array[(start + end) / 2] == pivot) {
         pivotIndex = (start + end) / 2;
     }
     else if (array[end] == pivot) {
         pivotIndex = end;
     }

     if (pivotIndex != end) {
         opCount++;
         int tmp = array[pivotIndex];
         opCount++;
         array[pivotIndex] = array[end];
         opCount++;
         array[end] = tmp;
         opCount++;
     }

     int i = start - 1;

     for (int j = start; j <= end - 1; j++) {
         opCount++;

         if (array[j] < pivot) {
             opCount++;
             i++;
             opCount++;
             int temp = array[i];
             opCount++;
             array[i] = array[j];
             opCount++;
             array[j] = temp;
         }
     }
     opCount++;
     i++;

     opCount++;
     int temp = array[i];
     opCount++;
     array[i] = array[end];
     opCount++;
     array[end] = temp;
     opCount++;
     return i;
 }

void quickSort(int array[], int start, int end, long long& opCount) {

     if (end <= start) return ;

     int pivot = partition(array, start, end, opCount);

     quickSort(array, start, pivot - 1, opCount);
     quickSort(array, pivot + 1, end, opCount);
   
 }
    
 void quickTests(int size, double percent) {
     long long sumOpCount = 0;
     long long sumTime = 0;
     srand(time(0));

     for (int i = 0; i < 100; i++) {

         int* array = new int[size];

         for (int k = 0; k < size; ++k) {
             array[k] = rand() % size + 1;
         }
         
     // Wstępne sortowanie 99.7%
     quickSort(array, 0, percent * (size - 1));

   //  reversedMergeSort(array, 0, size - 1);

     // Pomiar liczby operacji i czasu sortowania
     long long opCount = 0;
     auto t1 = high_resolution_clock::now();
     quickSort(array, 0, size - 1, opCount);
     auto t2 = high_resolution_clock::now();
     long long time = duration_cast<nanoseconds>(t2 - t1).count();

     sumOpCount += opCount;
     sumTime += time;

     delete[] array;
     }

     cout << "Sredni czas dla " << size << " elementow: (quicksort) " << sumTime / 100 << " ns" << endl;
     cout << "Srednia liczba operacji: " << sumOpCount / 100 << endl;

 }

 

 template <typename T>
 void heapify(T arr[], int n, int i, long long& opCount) {
     int largest = i;
     int left = 2 * i + 1;
     int right = 2 * i + 2;

     if (left < n && arr[left] > arr[largest]) largest = left;
     opCount++;

     if (right < n && arr[right] > arr[largest]) largest = right;
     opCount++;

     if (largest != i) {
         T temp = arr[i];
         arr[i] = arr[largest];
         arr[largest] = temp;
         opCount += 3;
         heapify(arr, n, largest, opCount);
     }
 }

 template <typename T>
 void heapSort(T arr[], int n, long long& opCount) {
     for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i, opCount);
     for (int i = n - 1; i >= 0; i--) {
         T temp = arr[0];
         arr[0] = arr[i];
         arr[i] = temp;
         opCount += 3;
         heapify(arr, i, 0, opCount);
         opCount += 3;
     }
 }


 template <typename T>
 void introsortUtil(T arr[], int begin, int end, int depthLimit, long long& opCount) {
     if (begin < end) {
         int size = end - begin + 1;
         if (depthLimit == 0) {
             heapSort(arr + begin, size, opCount);
             return;
         }
         int pivot = partition(arr, begin, end, opCount);
         introsortUtil(arr, begin, pivot - 1, depthLimit - 1, opCount);
         introsortUtil(arr, pivot + 1, end, depthLimit - 1, opCount);
     }
 }

 template <typename T>
 void introsort(T arr[], int n, long long& opCount) {
     int depthLimit = 2 * log2(n);
     introsortUtil(arr, 0, n - 1, depthLimit, opCount);
 }

 void introsortTests(int size, double percent) {
     long long sumOpCount = 0;
     long long sumTime = 0;
     srand(time(0));

     for (int i = 0; i < 1; i++) {
         int* array = new int[size];
         for (int k = 0; k < size; ++k) array[k] = rand() % size + 1;

         long long tmpOps = 0;
        // introsort(array, (percent * size), tmpOps);
         reversedMergeSort(array, 0, size - 1);

         

         // Pomiar czasu i operacji
         long long opCount = 0;
         auto t1 = high_resolution_clock::now();
         introsort(array, size, opCount);
         auto t2 = high_resolution_clock::now();
         long long time = duration_cast<nanoseconds>(t2 - t1).count();

         sumOpCount += opCount;
         sumTime += time;

         delete[] array;
     }

     cout << "Sredni czas dla " << size << " elementow (Introsort): " << sumTime / 100 << " ns" << endl;
     cout << "Srednia liczba operacji: " << sumOpCount / 100 << endl;
 }

    
 int main() {

     cout << "ODWROTNIE " << endl << endl;

     introsortTests(100, 0);
     introsortTests(500, 0);
     introsortTests(1000, 0);
     introsortTests(5000, 0);
     introsortTests(10000, 0);
     introsortTests(50000, 0);
     introsortTests(100000, 0);
     introsortTests(500000, 0);
     introsortTests(1000000, 0);
    
  
     return 0;
  }
