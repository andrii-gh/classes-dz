#include <iostream>
#include "Array.h"
using namespace std;

int main() {
    Array<int> arr(3, 2);

    arr.Add(10);
    arr.Add(20);
    arr.Add(30);

    cout << "Array: ";
    for (int i = 0; i <= arr.GetUpperBound(); i++)
        cout << arr[i] << " ";
    cout << endl;

    arr.InsertAt(1, 99);
    cout << "After InsertAt(1,99): ";
    for (int i = 0; i <= arr.GetUpperBound(); i++)
        cout << arr[i] << " ";
    cout << endl;

    arr.RemoveAt(2);
    cout << "After RemoveAt(2): ";
    for (int i = 0; i <= arr.GetUpperBound(); i++)
        cout << arr[i] << " ";
    cout << endl;

    cout << "Size: " << arr.GetSize() << endl;
    cout << "IsEmpty: " << (arr.IsEmpty() ? "Yes" : "No") << endl;

    arr.FreeExtra();
    cout << "Size after FreeExtra: " << arr.GetSize() << endl;


}
