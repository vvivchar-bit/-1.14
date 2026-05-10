#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>
using namespace std;

enum ShapeType {
    Circle,
    Rectangle
};

struct Shape {
    ShapeType type;
    double firstValue;
    double secondValue;
};

double calculateArea(const Shape& shape) {
    switch (shape.type) {
    case Circle:
        if (shape.firstValue <= 0) {
            throw invalid_argument("Circle radius must be greater than zero.");
        }
        return 3.14159 * shape.firstValue * shape.firstValue;

    case Rectangle:
        if (shape.firstValue <= 0 || shape.secondValue <= 0) {
            throw invalid_argument("Rectangle sides must be greater than zero.");
        }
        return shape.firstValue * shape.secondValue;

    default:
        throw invalid_argument("Unknown shape type.");
    }
}

void printInfo(const Shape& shape) {
    switch (shape.type) {
    case Circle:
        cout << "Shape type: Circle" << endl;
        cout << "Radius: " << shape.firstValue << endl;
        break;

    case Rectangle:
        cout << "Shape type: Rectangle" << endl;
        cout << "Width: " << shape.firstValue << endl;
        cout << "Height: " << shape.secondValue << endl;
        break;

    default:
        throw invalid_argument("Unknown shape type.");
    }
}

void drawShape(const Shape& shape) {
    switch (shape.type) {
    case Circle:
        cout << "Drawing circle..." << endl;
        break;

    case Rectangle:
        cout << "Drawing rectangle..." << endl;
        break;

    default:
        throw invalid_argument("Unknown shape type.");
    }
}

int main() {
    int choice;
    Shape shape;

    cout << "Choose shape:" << endl;
    cout << "1 - Circle" << endl;
    cout << "2 - Rectangle" << endl;
    cout << "Your choice: ";
    cin >> choice;

    try {
        if (choice == 1) {
            shape.type = Circle;

            cout << "Enter circle radius: ";
            cin >> shape.firstValue;

            shape.secondValue = 0;
        }
        else if (choice == 2) {
            shape.type = Rectangle;

            cout << "Enter rectangle width: ";
            cin >> shape.firstValue;

            cout << "Enter rectangle height: ";
            cin >> shape.secondValue;
        }
        else {
            throw invalid_argument("Incorrect shape choice.");
        }

        cout << endl;
        printInfo(shape);

        cout << "Area: " << calculateArea(shape) << endl;

        drawShape(shape);
    }
    catch (const exception& error) {
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
