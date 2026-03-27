#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Color
{
    int r = 255;
    int g = 255;
    int b = 255;
};

struct Shape
{
    int id = 0;
    string type;
    double x = 0.0;
    double y = 0.0;
    double width = 0.0;
    double height = 0.0;
    Color color;
    bool selected = false;
};

class ShapeModel
{
public:
    vector<Shape> shapes;
    int nextId = 1;

    void seedData()
    {
        shapes.push_back({nextId++, "Rectangle", 10, 10, 100, 50, {255, 0, 0}, false});
        shapes.push_back({nextId++, "Circle", 30, 15, 25, 25, {0, 255, 0}, false});
        shapes.push_back({nextId++, "Rectangle", 250, 30, 120, 60, {0, 0, 255}, false});
    }

    Shape* getSelectedShape()
    {
        for (auto& s : shapes)
        {
            if (s.selected)
                return &s;
        }
        return nullptr;
    }

    const Shape* getSelectedShape() const {
        for (const auto& s : shapes) {
            if (s.selected) {
                return &s;
            }
        }
        return nullptr;
    }

    double computeArea(const Shape& s) const
    {
        if (s.type == "Rectangle"){
            return s.width * s.height;
        }
        if (s.type == "Circle"){
            double radius = s.width / 2; 
            return 3.14159265358979323846 * radius * radius;
        }
        return 0.0;
    }

    int clampColor(int value) 
    {
        if (value < 0) return 0;
        if (value > 255) return 255;
        return value;
    }
};
