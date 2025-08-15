/*
    File Name: 04_constructors_destructors.cpp

    How to Compile:
        g++ 04_constructors_destructors.cpp -o constructors

    How to Execute:
        ./constructors

    Concepts:
    - Constructors: Special member functions to initialize objects.
        * Default Constructor: No parameters, sets default values.
        * Parameterized Constructor: Accepts arguments to set initial state.
        * Copy Constructor: Creates a deep copy of another object.
        * Move Constructor: Transfers ownership of resources to avoid deep copies.
        * Explicit Constructor: Prevents unwanted implicit type conversions.
        * Delegating Constructor: Calls another constructor in the same class to reduce code duplication.

    - Destructor: Cleans up resources when an object’s lifetime ends.
        * Used to free dynamic memory, close files, release resources.

    - RAII (Resource Acquisition Is Initialization):
        * Acquire resources in constructor, release in destructor.
        * Ensures no memory/resource leaks.

    - Pitfalls Addressed:
        * Forgetting 'explicit' for single-argument constructors → unintended conversions.
        * Forgetting to release heap-allocated memory → memory leaks.
        * Copying objects with shallow copies of pointers → double deletion issues.
        * Missing noexcept in move constructor → may block optimizations.

    - Output Trace:
        * Each constructor and destructor prints a message so you can observe
          the order of calls and object lifecycle.
*/

#include <cstddef>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>
using namespace std;

class MyClass{
    public:
        string name;
        int *data;
    
    public:
        // Default Constructor
        MyClass(){
            name = "Default";
            data = new int(0);
            std::cout << "[Default Constructor] Created object with name = " << name << "\n";
        }

        // Paramaterised Constructor
        MyClass(const string &n, int val){
            name = n;
            data = new int(val);
            std::cout << "[Parameterized Constructor] Created object with name = " << name 
                  << " and data = " << *data << "\n";
        }

        // Deep Copy Constructor
        MyClass(const MyClass &other){
            name = other.name;
            data = new int (*other.data);
            std::cout << "[Copy Constructor] Copied object from name = " << other.name << "\n";
        }

        // Move Constructor
        MyClass(MyClass &&other){
            name = move(other.name);
            data = other.data;
            other.data = nullptr;
            cout << "[Move Constructor] Moved from " << name << "\n";
        }

        // Explicit Constructor
        explicit MyClass(int val){
            name = "IntName";
            data = new int(val);
            std::cout << "[Explicit Constructor] Created from int value = " << val << "\n";
        }

        // Deligating constructor
        MyClass(const string &n){
            MyClass(n, 100);     // delegates to parameterized constructor
            std::cout << "[Delegating Constructor] Name provided, default data = 42\n";
        }
        // Destructor
        ~MyClass(){
            delete data;
            data = nullptr;
            cout << "[Destructor] Destroying object: name = " << name
             << ", data = " << (data ? to_string(*data) : "null") << "\n";
        }

        void display() const {
        std::cout << "Object name = " << name 
                  << ", data = " << (data ? std::to_string(*data) : "null") << "\n";
        }
};

int main() {
    std::cout << "--- Default Constructor ---\n";
    MyClass obj1;
    obj1.display();

    std::cout << "\n--- Parameterized Constructor ---\n";
    MyClass obj2("Parameterized", 100);
    obj2.display();

    std::cout << "\n--- Copy Constructor ---\n";
    MyClass obj3 = obj2;
    obj3.display();

        std::cout << "\n--- Move Constructor ---\n";
    MyClass obj4 = std::move(obj2); // obj2 is now in a "moved-from" state
    obj4.display();

    std::cout << "\n--- Explicit Constructor ---\n";
    MyClass obj5(555);
    obj5.display();

    std::cout << "\n--- Delegating Constructor ---\n";
    MyClass obj6("Delegated");
    obj6.display();

    return 0;
}