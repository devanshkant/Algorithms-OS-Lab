#include<iostream>
#include<fstream>
using namespace std;
int n;
int *arr;
int *temp;
void merge(int left, int mid, int right){
    int i = left, k = left;
    int j = mid + 1;

    while(i <= mid and j <= right)
        temp[k++] = (arr[i] <= arr[j])? arr[i++] : arr[j++];

    while(i <= mid) 
        temp[k++] = arr[i++];
    while(j <= right)
        temp[k++] = arr[j++];

    // copy back
    for(int x = left; x <= right; ++x){
        arr[x] = temp[x];
    }
}
void mergeSort(int left, int right){
    // base case
    if(left >= right)
        return;
    int mid = left + (right - left)/2;
    mergeSort(left, mid);
    mergeSort(mid + 1, right);
    merge(left, mid, right);
}
int main(){
    ifstream fin("input.txt");
    fin >> n;
    arr = new int[n];
    temp = new int[n](); // temporary array as a buffer
    for(int i = 0; i < n; ++i){
        fin >> arr[i];
    }
    cout << "Original Array\n";
    for(int i = 0; i < n; ++i)
        cout << arr[i] << ' ';
    mergeSort(0, n - 1);
    cout << "\nSorted Array\n";
    for(int i = 0; i < n; ++i)
        cout << arr[i] << ' ';
    return 0;
}