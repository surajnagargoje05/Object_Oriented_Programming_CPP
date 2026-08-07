#include <iostream>
using namespace std;

template <typename DataType>


DataType add(DataType a, DataType b){
    return a+b;
}

template <typename T>

void print(T value)
{
    cout << value << endl;
}

int main(){

    cout << add(1, 2) << endl;
    cout << add(1.3, 4.5) << endl;
    print(10);
    print(20.5);
    print('A');
    print("Hello");
    return 0;
}