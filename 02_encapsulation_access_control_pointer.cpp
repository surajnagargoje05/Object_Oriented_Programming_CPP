/*
    File Name: 02_encapsulation_access_control_pointer.cpp

    How to Compile:
        g++ 02_encapsulation_access_control_pointer.cpp -o encapsulation_pointer

    How to Execute:
        ./encapsulation_pointer

    Concepts:
    - Encapsulation: Encapsulation means bundling data (variables) and methods (functions)
                     into a single unit (class) and restricting direct access to the 
                    internal state.
    - Access Control: Using private, protected, public to restrict access.
    - Getters/Setters: Controlled access to private members.
    - Invariants: Rules to keep object state valid.
*/

#include <iostream>
using namespace std;

class Person{
    private:
        string p_Name;
        int p_Age;
    
    public:
        Person(string name, int age){
            setName(name);
            setAge(age);
        }

        void setName(string const &name){
            p_Name = name;
        }
         
        void setAge(int const &age){
            if(age < 0){
                cout << "Invalid age entered " << endl;
            }
            else{
                p_Age = age;
            }
        }

        string getName() const{
            return p_Name;
        }

        int getAge() const{
            return p_Age;
        }

        void display() const{
            cout << "Person Name : " << p_Name << "\t" << "Person age : " << p_Age << endl;
        } 


};
int main(){
    Person *person_ptr = new Person("Suraj", 26);
    person_ptr->display();

    person_ptr->setAge(40);
    person_ptr->display();

    person_ptr->setName("");
    person_ptr->display();

    delete person_ptr;
    person_ptr = nullptr;
    
    return 0;
}