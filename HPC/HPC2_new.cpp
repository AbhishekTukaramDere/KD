#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

// -------- Print --------
void printArray(const vector<int>& arr) {
    for (int x : arr) cout << x << " ";
    cout << endl;
}

// -------- Sequential Bubble --------
void bubbleSeq(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
}

// -------- Parallel Bubble (Odd-Even) --------
void bubblePar(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n; i++) {
        int start = i % 2;

        #pragma omp parallel for
        for (int j = start; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// -------- Merge --------
void merge(vector<int>& arr, int l, int m, int r) {
    vector<int> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r)
        temp.push_back(arr[i] < arr[j] ? arr[i++] : arr[j++]);

    while (i <= m) temp.push_back(arr[i++]);
    while (j <= r) temp.push_back(arr[j++]);

    for (int k = 0; k < temp.size(); k++)
        arr[l + k] = temp[k];
}

// -------- Sequential Merge Sort --------
void mergeSeq(vector<int>& arr, int l, int r) {
    if (l >= r) return;

    int m = (l + r) / 2;
    mergeSeq(arr, l, m);
    mergeSeq(arr, m + 1, r);
    merge(arr, l, m, r);
}

// -------- Parallel Merge Sort --------
void mergePar(vector<int>& arr, int l, int r, int depth = 0) {
    if (l >= r) return;

    int m = (l + r) / 2;

    // limit thread creation
    if (depth < 3) {
        #pragma omp parallel sections
        {
            #pragma omp section
            mergePar(arr, l, m, depth + 1);

            #pragma omp section
            mergePar(arr, m + 1, r, depth + 1);
        }
    } else {
        mergePar(arr, l, m, depth + 1);
        mergePar(arr, m + 1, r, depth + 1);
    }

    merge(arr, l, m, r);
}

// -------- Main --------
int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    vector<int> temp;

    cout << "\nOriginal Array:\n";
    printArray(arr);

    // Bubble Sequential
    temp = arr;
    double start = omp_get_wtime();
    bubbleSeq(temp);
    double end = omp_get_wtime();

    cout << "\nSequential Bubble Sort:\n";
    printArray(temp);
    cout << "Time: " << end - start << " sec\n";

    // Bubble Parallel
    temp = arr;
    start = omp_get_wtime();
    bubblePar(temp);
    end = omp_get_wtime();

    cout << "\nParallel Bubble Sort:\n";
    printArray(temp);
    cout << "Time: " << end - start << " sec\n";

    // Merge Sequential
    temp = arr;
    start = omp_get_wtime();
    mergeSeq(temp, 0, n - 1);
    end = omp_get_wtime();

    cout << "\nSequential Merge Sort:\n";
    printArray(temp);
    cout << "Time: " << end - start << " sec\n";

    // Merge Parallel
    temp = arr;
    start = omp_get_wtime();
    mergePar(temp, 0, n - 1);
    end = omp_get_wtime();

    cout << "\nParallel Merge Sort:\n";
    printArray(temp);
    cout << "Time: " << end - start << " sec\n";

    return 0;
}