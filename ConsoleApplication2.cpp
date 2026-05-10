#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
using namespace std;

class Circle;
class Rectangle;

class ShapeVisitor {
public:
    virtual void visit(Circle& circle) = 0;
    virtual void visit(Rectangle& rectangle) = 0;
    virtual ~ShapeVisitor() = default;
};

class Shape {
public:
    virtual void accept(ShapeVisitor& visitor) = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double value) {
        if (value <= 0) {
            throw invalid_argument("Circle radius must be greater than zero.");
        }

        radius = value;
    }

    double getRadius() const {
        return radius;
    }

    void accept(ShapeVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double rectangleWidth, double rectangleHeight) {
        if (rectangleWidth <= 0 || rectangleHeight <= 0) {
            throw invalid_argument("Rectangle sides must be greater than zero.");
        }

        width = rectangleWidth;
        height = rectangleHeight;
    }

    double getWidth() const {
        return width;
    }

    double getHeight() const {
        return height;
    }

    void accept(ShapeVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class AreaVisitor : public ShapeVisitor {
public:
    void visit(Circle& circle) override {
        double area = 3.14159 * circle.getRadius() * circle.getRadius();
        cout << "Circle area: " << area << endl;
    }

    void visit(Rectangle& rectangle) override {
        double area = rectangle.getWidth() * rectangle.getHeight();
        cout << "Rectangle area: " << area << endl;
    }
};

class DrawVisitor : public ShapeVisitor {
public:
    void visit(Circle& circle) override {
        cout << "Drawing circle with radius " << circle.getRadius() << endl;
    }

    void visit(Rectangle& rectangle) override {
        cout << "Drawing rectangle "
            << rectangle.getWidth()
            << " x "
            << rectangle.getHeight()
            << endl;
    }
};

int main() {
    double radius;
    double width;
    double height;

    cout << "Enter circle radius: ";
    cin >> radius;

    cout << "Enter rectangle width: ";
    cin >> width;

    cout << "Enter rectangle height: ";
    cin >> height;

    try {
        vector<unique_ptr<Shape>> shapes;

        shapes.push_back(make_unique<Circle>(radius));
        shapes.push_back(make_unique<Rectangle>(width, height));

        AreaVisitor areaVisitor;
        DrawVisitor drawVisitor;

        cout << endl;
        cout << "Area operation:" << endl;

        for (auto& shape : shapes) {
            shape->accept(areaVisitor);
        }

        cout << endl;
        cout << "Draw operation:" << endl;

        for (auto& shape : shapes) {
            shape->accept(drawVisitor);
        }
    }
    catch (const exception& error) {
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
