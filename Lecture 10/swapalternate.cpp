#include<iostream>
using namespace std;

void printArray(int arr[], int n){
   
   for(int i=0; i<n; i++){
       cout << arr[i] << " ";
   }cout << endl;
    

}

void swapAlternate(int arr[], int size){
    for(int i=0; i<size; i+=2){
        if(i+1 < size){
            swap(arr[i], arr[i+1]);
        }
    }
}

int main(){
    int even[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    int odd[5] = {11, 22, 33, 44, 55};

    cout << "Array before swapping (even): ";
    printArray(even, 8);
    swapAlternate(even, 8);
    cout << "Array after swapping (even): ";
    printArray(even, 8);

    cout << "Array before swapping (odd): ";
    printArray(odd, 5);
    swapAlternate(odd, 5);
    cout << "Array after swapping (odd): ";
    printArray(odd, 5);

    return 0;
}