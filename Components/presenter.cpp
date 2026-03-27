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

class ShapePresenter
{
private:
    ShapeModel& model;
    ShapeView& view;
    bool running = true;
    string lastMessage = "Welcome to Shape Manager!";

public:
    ShapePresenter(ShapeModel& m, ShapeView& v) : model(m), view(v) {}

    void run()
    {
        model.seedData();

        while (running)
        {
            view.clearScreen();
            view.drawHeader(lastMessage);
            view.drawShapes(model.shapes);
            view.drawMenu();
            handleMenuChoice();
        }
    }

    void handleMenuChoice()
    {
        int choice = view.readInt("Enter choice: ");

        switch (choice)
        {
            case 1: addRectangle(); break;
            case 2: addCircle(); break;
            case 3: selectShapeById(); break;
            case 4: moveSelectedShape(); break;
            case 5: resizeSelectedShape(); break;
            case 6: changeSelectedShapeColor(); break;
            case 7: deleteSelectedShape(); break;
            case 8: showShapeStatistics(); break;
            case 9: saveShapesToFile(); break;
            case 10: loadShapesFromFile(); break;
            case 11: sortShapesByArea(); break;
            case 12: searchShapesByType(); break;
            case 13: clearAllShapes(); break;
            case 14:
                running = false;
                lastMessage = "Goodbye!";
                break;
            default:
                lastMessage = "Invalid choice.";
                view.pause();
                break;
        }
    }

    void addRectangle()
    {
        Shape s;
        s.id = model.nextId++;
        s.type = "Rectangle";
        s.x = view.readDouble("Enter x: ");
        s.y = view.readDouble("Enter y: ");
        s.width = view.readDouble("Enter width: ");
        s.height = view.readDouble("Enter height: ");
        s.color.r = model.clampColor(view.readInt("Enter red (0-255): "));
        s.color.g = model.clampColor(view.readInt("Enter green (0-255): "));
        s.color.b = model.clampColor(view.readInt("Enter blue (0-255): "));
        s.selected = false;

        model.shapes.push_back(s);
        lastMessage = "Rectangle added.";
        view.pause();
    }

    void addCircle()
    {
        Shape s;
        s.id = model.nextId++;
        s.type = "Circle";
        s.x = view.readDouble("Enter x: ");
        s.y = view.readDouble("Enter y: ");
        s.width = view.readDouble("Enter diameter: ");
        s.height = s.width;
        s.color.r = model.clampColor(view.readInt("Enter red (0-255): "));
        s.color.g = model.clampColor(view.readInt("Enter green (0-255): "));
        s.color.b = model.clampColor(view.readInt("Enter blue (0-255): "));
        s.selected = false;

        model.shapes.push_back(s);
        lastMessage = "Circle added.";
        view.pause();
    }

    void selectShapeById()
    {
        int id = view.readInt("Enter shape ID to select: ");
        bool found = false;

        for (auto& s : model.shapes)
        {
            if (s.id == id)
            {
                s.selected = true;
                found = true;
            }
            else
            {
                s.selected = false;
            }
        }

        lastMessage = found ? "Shape selected." : "Shape not found.";
        view.pause();
    }

    void moveSelectedShape()
    {
        Shape* s = model.getSelectedShape();
        if (!s)
        {
            lastMessage = "No shape selected.";
            view.pause();
            return;
        }

        double dx = view.readDouble("Enter delta x: ");
        double dy = view.readDouble("Enter delta y: ");
        s->x += dx;
        s->y += dy;

        lastMessage = "Selected shape moved.";
        view.pause();
    }

    void resizeSelectedShape()
    {
        Shape* s = model.getSelectedShape();
        if (!s)
        {
            lastMessage = "No shape selected.";
            view.pause();
            return;
        }

        double w = view.readDouble("Enter new width: ");
        double h = view.readDouble("Enter new height: ");

        s->width = w;
        if (s->type == "Circle")
            s->height = w;
        else
            s->height = h;

        lastMessage = "Selected shape resized.";
        view.pause();
    }

    void changeSelectedShapeColor()
    {
        Shape* s = model.getSelectedShape();
        if (!s)
        {
            lastMessage = "No shape selected.";
            view.pause();
            return;
        }

        s->color.r = model.clampColor(view.readInt("Enter red (0-255): "));
        s->color.g = model.clampColor(view.readInt("Enter green (0-255): "));
        s->color.b = model.clampColor(view.readInt("Enter blue (0-255): "));

        lastMessage = "Selected shape color changed.";
        view.pause();
    }

    void deleteSelectedShape()
    {
        auto it = remove_if(model.shapes.begin(), model.shapes.end(),
            [](const Shape& s) { return s.selected; });

        if (it != model.shapes.end())
        {
            model.shapes.erase(it, model.shapes.end());
            lastMessage = "Selected shape deleted.";
        }
        else
        {
            lastMessage = "No shape selected.";
        }

        view.pause();
    }

    void showShapeStatistics()
    {
        int rectangleCount = 0;
        int circleCount = 0;
        double totalArea = 0.0;

        for (const auto& s : model.shapes)
        {
            if (s.type == "Rectangle") rectangleCount++;
            if (s.type == "Circle") circleCount++;
            totalArea += model.computeArea(s);
        }

        cout << "\nShape Statistics\n";
        cout << "----------------\n";
        cout << "Total shapes: " << model.shapes.size() << "\n";
        cout << "Rectangles: " << rectangleCount << "\n";
        cout << "Circles: " << circleCount << "\n";
        cout << "Total area: " << totalArea << "\n";

        lastMessage = "Displayed statistics.";
        view.pause();
    }

    void saveShapesToFile()
    {
        string filename = view.readString("Enter filename to save: ");
        if (model.saveToFile(filename))
            lastMessage = "Shapes saved successfully.";
        else
            lastMessage = "Failed to save shapes.";

        view.pause();
    }

    void loadShapesFromFile()
    {
        string filename = view.readString("Enter filename to load: ");
        if (model.loadFromFile(filename))
            lastMessage = "Shapes loaded successfully.";
        else
            lastMessage = "Failed to load shapes.";

        view.pause();
    }

    void sortShapesByArea()
    {
        sort(model.shapes.begin(), model.shapes.end(),
            [this](const Shape& a, const Shape& b)
            {
                return model.computeArea(a) < model.computeArea(b);
            });

        lastMessage = "Shapes sorted by area.";
        view.pause();
    }

    void searchShapesByType()
    {
        string type = view.readString("Enter shape type to search: ");
        string searchType = type;
        transform(searchType.begin(), searchType.end(), searchType.begin(), ::tolower);

        cout << "\nMatching Shapes:\n";
        bool found = false;

        for (const auto& s : model.shapes)
        {
            string currentType = s.type;
            transform(currentType.begin(), currentType.end(), currentType.begin(), ::tolower);

            if (currentType.find(searchType) != string::npos)
            {
                cout << "ID: " << s.id << ", Type: " << s.type
                     << ", Position: (" << s.x << ", " << s.y << ")\n";
                found = true;
            }
        }

        if (!found)
        {
            cout << "No matching shapes found.\n";
        }

        lastMessage = "Search completed.";
        view.pause();
    }

    void clearAllShapes()
    {
        model.shapes.clear();
        lastMessage = "All shapes cleared.";
        view.pause();
    }
};