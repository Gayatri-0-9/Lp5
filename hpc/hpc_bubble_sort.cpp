#include<iostream>
#include<omp.h>
#include<vector>
using namespace std;

void seq_bubble_sort(vector<int>& arr)
{
    for (int i = 0; i < arr.size();i++)
    {
        for (int j = 0; j < arr.size()-i; j++)
        {
            if(arr[j]>arr[j+1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void bubble_sort_odd_even(vector<int>& arr)
{
    bool isSorted = false;
    while(!isSorted)
    {
        isSorted = true;
        #pragma omp parallel for
        for (int i = 0; i < arr.size() - 1;i+=2)
        {
            if(arr[i]>arr[i+1])
            {
                swap(arr[i], arr[i + 1]);
                isSorted = false;
            }
        }

        #pragma omp parallel for
        for (int i = 1; i < arr.size() - 1;i+=2)
        {
            if(arr[i]>arr[i+1])
            {
                swap(arr[i], arr[i + 1]);
                isSorted = false;
            }
        }
    }
}

int main()
{
    int n = 1000;

    vector<int> arr;
    for(int i=0; i<n; i++){
        arr.push_back(rand() % n);
    }
    vector<int> arr1 = arr;

    double start, end;

    start = omp_get_wtime();
    seq_bubble_sort(arr);
    end = omp_get_wtime();
    cout << "Sequential bubble sort time: " << end - start <<" seconds"<< endl;

    start = omp_get_wtime();
    bubble_sort_odd_even(arr1);
    end = omp_get_wtime();
    cout << "Parallel bubble sort time: " << end - start <<" seconds"<< endl;
}