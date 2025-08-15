/*
    File Name: 06_const_correctness.cpp

    How to Compile:
        g++ 06_const_correctness.cpp -o const_correctness

    How to Execute:
        ./const_correctness

    Concepts:
    - Const Correctness: Ensuring that functions, variables, and objects that should not modify data are clearly marked as `const`.

    - Key Aspects:
        * const objects: Cannot modify their data members (except mutable ones).
        * const data members: Must be initialized in the constructor initializer list; cannot be modified later.
        * const member functions: Promise not to modify the object; can be called on const objects.
        * const parameters: Marking parameters as `const` ensures they cannot be modified inside the function.
        * const return values: Prevent modification of the returned object/value.
        * pass-by-const-reference: Avoids copies and ensures data is not modified.

    - How to set const member variables:
        * They must be initialized in the constructor initializer list.
        * Once set in the constructor, they cannot be changed later — not even in setters.

    - Pitfalls Addressed:
        * Missing const on read-only methods → Can't call them on const objects.
        * Passing large objects by value → Extra copies and performance loss.
        * Forgetting to initialize const data members in the constructor initializer list → Compilation errors.
        * Returning non-const references from getters → allows modification of private data.

    - Output Trace:
        * Demonstrates behavior of const objects, const member functions, const parameters, and pass-by-const-reference.
*/

#include <iostream>
#include <string>
using namespace std;

class Book{
    private:
        const string isbn;  // Const data member: must be initialized in constructor
        string title;
        int pages;
    
    public:
        /*
            Constructor with initializer list:
            - Const members must be set here.
            - Cannot assign const members inside constructor body.
        */
       Book(const string &book_isbn, const string &book_title, int book_pages)
            : isbn(book_isbn){
                title = book_title;
                pages = book_pages;
        }

        /*
            Const member function:
            - Cannot modify *this object's* non-mutable members.
            - Can be called on const objects.
        */
       string getIsbn() const{  // Return const reference to avoid copy & modification
        return isbn;    
       }

        const string& getTitle() const {
            return title;
        }

        int getPages() const {
            return pages;
        }

        /*
            Non-const member function:
            - Can modify members.
            - Cannot be called on const objects.
        */
       void setTitle(const string &book_title){
            title = book_title;
       }

       void setPages(int book_pages){
            pages = book_pages;
       }
        /*
            Const member function:
            - Safe to call on const objects.
            - Cannot modify members here.
        */
        void display() const {
            cout << "ISBN: " << isbn << ", Title: " << title << ", Pages: " << pages << endl;
        }

};

/*
    Function taking a const reference:
    - Avoids copy.
    - Prevents modification of passed object.
*/
void printBookInfo(const Book& b) {
    cout << "[From printBookInfo] ISBN: " << b.getIsbn()
         << ", Title: " << b.getTitle() << endl;
}

/*
    Function returning const reference:
    - Prevents caller from modifying the original object.
*/
const Book& getBookByReference(const Book& b) {
    return b;
}

int main(){
    Book b1("978-0132350884", "Clean Code", 464);
    b1.display(); //  Works — non-const object can call both const & non-const methods

    const Book b2("978-0321125217", "Domain-Driven Design", 560);
    b2.display(); //  Works — can only call const methods

    printBookInfo(b1); // Pass non-const object as const ref
    printBookInfo(b2); // Pass const object as const ref

     // b2.setTitle("New Title"); //  Error — can't call non-const method on const object

    // Example of const return reference usage:
    const Book& refBook = getBookByReference(b1);
    refBook.display();
    // refBook.setTitle("Hack"); //  Error — refBook is const

    return 0;
}