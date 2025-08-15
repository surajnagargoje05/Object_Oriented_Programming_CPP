/*
    File Name: 07_references_pointers_ownership.cpp

    How to Compile:
        g++ 07_references_pointers_ownership.cpp -o refs_ptrs_ownership -std=c++17

    How to Execute:
        ./refs_ptrs_ownership

    Concepts:
    - Pass-by-value, pass-by-reference, pass-by-pointer
    - Raw pointers (non-owning)
    - Smart pointers (owning)
    - Object slicing, dangling references
    - How modifications behave in each passing style
*/

#include <iostream>
#include <memory> // for smart pointers
#include <string>
using namespace std;

class Base{
    protected:
        string name;
    
    public:
        Base(){
            name = "defaultString";
        }

        Base(const string &n){
            name = n;
        }

        virtual void show() const{
            cout << "Class: Base, Name: " << name << endl;
        }

        void setName(const string &n){
            name = n;
        }

        virtual ~Base() = default;

};

class Derived : public Base{
    public:
        Derived() : Base("DerivedObject"){}

        Derived(const string &n) : Base(n){}

        void show() const override{
            cout << "Class: Derived, Name: " << name << endl;
        }
};

void passByValue(Base b){
    cout << "[passByValue - Before Change] ";
    b.show();

    b.setName("ChangedInValue");
    cout << "[passByValue - After Change] ";
    b.show();
}

void passByReference(Base &b){
    cout << "[passByReference - Before Change] ";
    b.show();

    b.setName("ChangedInValue");
    cout << "[passByReference - After Change] ";
    b.show();
}

void passByPointer(Base *b){
    if (b) {
        cout << "[passByPointer - Before Change] ";
        b->show();

        b->setName("ChangedInPointer");
        cout << "[passByPointer - After Change] ";
        b->show();
    } else {
        cout << "[passByPointer] Null pointer received" << endl;
    }
}

int main(){

    Derived d("OriginalName");

    cout << "\n--- Pass-by-Value ---" << endl;
    passByValue(d);
    cout << "[main] After passByValue: ";
    d.show(); // unchanged

    cout << "\n--- Pass-by-Reference ---" << endl;
    passByReference(d);
    cout << "[main] After passByReference: ";
    d.show(); // changed
    
    cout << "\n--- Pass-by-Pointer ---" << endl;
    passByPointer(&d);
    cout << "[main] After passByPointer: ";
    d.show(); // changed

    cout << "\n=== Raw Pointer (Non-owning) ===" << endl;
    Base *rawPtr = &d;
    rawPtr->setName("ChangedViaRawPointer");
    rawPtr->show();    // changes reflect in original

    cout << "\n=== Smart Pointer (Owning) ===" << endl;
    unique_ptr<Base> uptr = make_unique<Derived>("SmartPtrObject");
    uptr->show(); // owns object
    uptr->setName("ChangedInSmartPtr");
    uptr->show();
    return 0;
}