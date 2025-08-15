/*
    File Name: 03_abstraction_interfaces.cpp

    How to Compile:
        g++ 03_abstraction_interfaces.cpp -o abstraction

    How to Execute:
        ./abstraction

    Concepts:
    - Abstraction: Showing only essential details, hiding implementation.
    - Interface in C++: Abstract class with pure virtual functions.
    - Polymorphism: Different implementations under the same interface.
    - Pitfall avoided: virtual destructor in interface.
*/

#include <iostream>
#include <memory> // for smart pointers
using namespace std;

class Shape{
    public:
        virtual void draw() const = 0;
        virtual double area() const = 0;

        virtual ~Shape() = default;
};

class Circle : public Shape{
    public:
        double radius;

        Circle(double r){
            radius = r;
        }

        void draw() const override{
            cout << "Drawing Circle " << endl;
        }

        double area() const override{
            return 3.14 * radius * radius;
        }
};

class Rectangle : public Shape{
    public:
        double lengh;
        double width;
        
        Rectangle(double l, double w){
            lengh = l;
            width = w;
        }

        void draw() const override{
            cout << "Drawing Rectangle " << endl;
        }

        double area() const override{
            return lengh * width;
        }
};

int main(){

    unique_ptr<Shape> shape1= make_unique<Circle>(9.0);
    unique_ptr<Shape> shape2= make_unique<Rectangle>(9.0, 8.0);

    // Polymorphic calls
    shape1->draw();
    cout << "Area: " << shape1->area() << endl;

    shape2->draw();
    cout << "Area: " << shape2->area() << endl;

    return 0;
}