#include<iostream>
#include<climits>
#include<omp.h>
using namespace std;

void minval(int arr[], int n){
    int min_value = INT_MAX;

    #pragma omp parallel for reduction(min : min_value)
    for(int i = 0; i < n; i++){
        if(arr[i] < min_value)
            min_value = arr[i];
    }

    cout << "Minimum Value is: " << min_value << endl;
}

void maxval(int arr[], int n){
    int max_value = INT_MIN;

    #pragma omp parallel for reduction(max : max_value)
    for(int i = 0; i < n; i++){
        if(arr[i] > max_value)
            max_value = arr[i];
    }

    cout << "Maximum Value is: " << max_value << endl;
}

void sumval(int arr[], int n){
    int sum_value = 0;

    #pragma omp parallel for reduction(+ : sum_value)
    for(int i = 0; i < n; i++){
        sum_value += arr[i];
    }

    cout << "Sum of elements: " << sum_value << endl;
}

void avgval(int arr[], int n){
    int sum_value = 0;

    #pragma omp parallel for reduction(+ : sum_value)
    for(int i = 0; i < n; i++){
        sum_value += arr[i];
    }

    double avg = (double)sum_value / n;

    cout << "Average of elements: " << avg << endl;
}

int main(){
    int n;
    cout << "Enter total number of elements: ";
    cin >> n;

    int *arr = new int[n];

    cout << "Enter elements: ";
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    minval(arr, n);
    maxval(arr, n);
    sumval(arr, n);
    avgval(arr, n);

    delete[] arr; 

    return 0;
}