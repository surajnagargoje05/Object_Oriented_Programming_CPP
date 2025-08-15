/*
    File Name: 08_static_members_functions.cpp

    How to Compile:
        g++ 08_static_members_functions.cpp -o static_demo -std=c++17

    How to Execute:
        ./static_demo

    Concepts:

    Static Member Variables:
    - Belongs to the class, not individual objects.
    - Shared among all instances.
    - Lifetime: entire program (like a global variable).
    - Must be defined outside the class with one definition to avoid ODR (One Definition Rule) violations.
    Example:
        struct C {
            static int count; // shared among all objects
        };
        int C::count = 0; // define it outside

    Static Member Functions:
    - Can access only static members of the class.
    - Cannot access non-static members directly (no 'this' pointer).
    - Often used for utility functions or functions acting on class-level data.

    Pitfalls:
    1. ODR Violations
        - Defining static variables in multiple translation units (multiple .cpp files) causes linker errors.
    2. Hidden dependencies
        - Static globals can create unexpected dependencies, making code harder to test/maintain.
    3. Thread-safety
        - Static data is shared; modifying it from multiple threads requires synchronization.
*/

#include <iostream>
using namespace std;
class User{
    private:
        string userName;
    
    public:
        // Static member variable: shared among all User objects
        static int activeUsers;

        User(string name) : userName(name) {
            ++activeUsers; // increment count when a new user logs in
            cout << userName << " logged in. Active users: " << activeUsers << endl;
        }

        ~User(){
            --activeUsers; // decrement count when a user logs out
            cout << userName << " logged out. Active users: " << activeUsers << endl;
        }

        void showUsername() const {
            cout << "Username: " << userName << endl;
        }
        // Static function: shows active users (no object needed)
        static void showActiveUsers() {
            cout << "[Static] Total active users: " << activeUsers << endl;
        }
};

int User::activeUsers = 0;

int main(){
    User u1("Alice");
    User u2("Bob");

    User::showActiveUsers();
    
    // Dynamically logging in another user
    User* u3 = new User("Charlie");
    User::showActiveUsers();

     User* u4 = new User("Suraj");
    User::showActiveUsers();

    // Logging out dynamic user
    delete u3;
    delete u4;
    User::showActiveUsers();


    return 0;
}