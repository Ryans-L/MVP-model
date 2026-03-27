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

    const Shape* getSelectedShape() const
    {
        for (const auto& s : shapes)
        {
            if (s.selected)
                return &s;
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

    bool saveToFile(const string& filename) const
    {
        ofstream out(filename);
        if (!out)
        {
            return false;
        }

        out << nextId << "\n";
        out << shapes.size() << "\n";

        for (const auto& s : shapes)
        {
            out << s.id << "\n";
            out << s.type << "\n";
            out << s.x << " " << s.y << " " << s.width << " " << s.height << "\n";
            out << s.color.r << " " << s.color.g << " " << s.color.b << "\n";
            out << s.selected << "\n";
        }

        return true;
    }

    bool loadFromFile(const string& filename)
    {
        ifstream in(filename);
        if (!in)
        {
            return false;
        }

        vector<Shape> loadedShapes;
        int loadedNextId;
        size_t count;

        if (!(in >> loadedNextId))
        {
            return false;
        }

        if (!(in >> count))
        {
            return false;
        }

        in.ignore(numeric_limits<streamsize>::max(), '\n');

        for (size_t i = 0; i < count; ++i)
        {
            Shape s;

            if (!(in >> s.id))
            {
                return false;
            }
            in.ignore(numeric_limits<streamsize>::max(), '\n');

            getline(in, s.type);

            if (!(in >> s.x >> s.y >> s.width >> s.height))
            {
                return false;
            }

            if (!(in >> s.color.r >> s.color.g >> s.color.b))
            {
                return false;
            }

            if (!(in >> s.selected))
            {
                return false;
            }

            in.ignore(numeric_limits<streamsize>::max(), '\n');
            loadedShapes.push_back(s);
        }

        shapes = loadedShapes;
        nextId = loadedNextId;
        return true;
    }
};