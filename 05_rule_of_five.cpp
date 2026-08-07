/*
    File Name: 05_rule_of_five.cpp

    How to Compile:
        g++ 05_rule_of_five.cpp -o rule_of_five

    How to Execute:
        ./rule_of_five
*/

#include <iostream>
#include <cstring>
using namespace std;

class Employee{
    public:
        int *empId;
        string *empName;
        char *companyName;

        Employee(int id, const string &name, const char *company){
            empId = new int(id);
            empName = new string(name);
            companyName = new char[strlen(company) + 1];
            strcpy(companyName, company);
        }

        ~Employee(){
            delete empId;
            delete empName;
            delete[] companyName;
        }

        Employee(const Employee &other){
            empId = new int(*other.empId);
            empName = new string(*other.empName);
            companyName = new char[strlen(other.companyName) + 1];
            strcpy(companyName, other.companyName);
        }

        Employee& operator=(const Employee &other){
            if(this != &other){
                delete empId;
                delete  empName;
                delete[] companyName;

                empId = new int(*other.empId);
                empName = new string(*other.empName);
                companyName = new char[strlen(other.companyName) + 1];
                strcpy(companyName, other.companyName);
            }
            return *this;
        }

        Employee(Employee &&other){
            empId = other.empId;
            empName = other.empName;
            companyName = other.companyName;

            other.empId = nullptr;
            other.empName = nullptr;
            other.companyName = nullptr;

        }

        Employee& operator=(Employee &&other){
            if(this != &other){
                delete empName;
                delete empId;
                delete[] companyName;

                empId = other.empId;
                empName = other.empName;
                companyName = other.companyName;

                other.empId = nullptr;
                other.empName = nullptr;
                other.companyName = nullptr;
            }
            return *this;
        }

        void show(){
            cout << *empId << "  " << *empName << "   " << companyName << endl;
        }
};


int main(){

    Employee emp1(101, "Suraj", "unbox");
    emp1.show();
    
    Employee emp2 = emp1;
    emp2.show();

    Employee emp3(102, "Ganesh", "kpit");
    emp3.show();

    emp3 = emp2;
    emp3.show();

    Employee emp4 = std::move(emp1);
    emp4.show();
    
    return 0;
}