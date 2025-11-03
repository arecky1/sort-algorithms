# Project1-PAA

## 📖 Project Description
This C++ program compares the **performance of various sorting algorithms**, including:
- **Merge Sort**
- **Quick Sort**
- **Heap Sort**
- **IntroSort**

For each algorithm, the program measures:
- **Execution time** (in nanoseconds)
- **Number of operations performed**

The goal is to analyze and compare the efficiency of sorting algorithms depending on the input size and the initial order of elements.

---

## ⚙️ Code Overview
The file `Projekt1-PAA.cpp` contains the following components:

### 🔹 Sorting Algorithms Implemented
- **MergeSort** – classic recursive version using a helper `merge` function.  
- **QuickSort** – with pivot selection based on the median of three elements (start, middle, end).  
- **HeapSort** – heap-based sorting with a `heapify` function.  
- **IntroSort** – a hybrid algorithm combining QuickSort and HeapSort; switches to HeapSort when recursion depth exceeds a threshold.  

Each algorithm includes a version that counts operations (`opCount`) to analyze computational complexity.

### 🔹 Testing Functions
- `mergeTests(int size, double percent)`  
- `quickTests(int size, double percent)`  
- `introsortTests(int size, double percent)`  

Each test:
1. Creates an array of random numbers.
2. Optionally pre-sorts part of the array (to simulate partially ordered input).
3. Runs the sorting algorithm 100 times and calculates the average execution time and number of operations.

### 🔹 `main()` Function
Runs tests for the **IntroSort** algorithm for different input sizes:
```
100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000
```
Each test uses a reversed array to simulate the worst-case scenario.

---

## 🧪 Example Output
```
REVERSED 

Average time for 100 elements (Introsort): 12345 ns
Average number of operations: 678
...
```

---

## ▶️ Running the Program
### Compilation:
```bash
g++ Projekt1-PAA.cpp -o project1
```
### Execution:
```bash
./project1
```

---

## 💡 Conclusion
This project demonstrates and compares the complexity and performance of popular sorting algorithms for different input sizes and configurations. It can be useful for empirical and asymptotic analysis in algorithm design and analysis courses.
