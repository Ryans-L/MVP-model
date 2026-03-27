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

class ShapePresenter {
public:
    ShapePresenter(ShapeModel& m, ShapeView& v) : model(m), view(v) {}

    void run() {
        model.seedData();

        while (running) {
            view.clearScreen();
            view.drawHeader(lastMessage);
            view.drawShapes(model.shapes);
            view.drawMenu();
            handleMenuChoice();
        }
    }
private:
    ShapeModel& model;
    ShapeView& view;
    bool running = true;
    string lastMessage = "Welcome to Shape Manager!";
    
    void handleMenuChoice() {
        int choice = view.readInt("Enter choice: ");

        switch (choice) {
            case 1:
                addShape("Rectangle");
                break;
            case 2:
                addShape("Circle");
                break;
            case 3:
                selectShape();
                break;
            case 4:
                moveSelectedShape();
                break;
            case 5:
                resizeSelectedShape();
                break;
            case 6:
                recolorSelectedShape();
                break;
            case 7:
                deleteSelectedShape();
                break;
            case 8:
                showStatistics();
                break;
            case 9:
                saveToFile();
                break;
            case 10:
                loadFromFile();
                break;
            case 11:
                sortShapesByArea();
                break;
            case 12:
                searchByType();
                break;
            case 13:
                clearAllShapes();
                break;
            case 14:
                running = false;
                lastMessage = "Exiting program";
                break;
            default:
                lastMessage = "Invalid menu choice";
                view.pause();
                break;
        }
    }

    void addShape(const string& type)
    {
        double x = view.readDouble("Enter X position: ");
        double y = view.readDouble("Enter Y position: ");
        double w = view.readDouble("Enter width: ");
        double h = view.readDouble("Enter height: ");
        
        if (w <= 0 || h <= 0) {
            lastMessage = "Width and height must be positive";
            view.pause();
            return;
        }

        int r = view.readInt("Enter color R (0-255): ");
        int g = view.readInt("Enter color G (0-255): ");
        int b = view.readInt("Enter color B (0-255): ");

        r = model.clampColor(r);
        g = model.clampColor(g);
        b = model.clampColor(b);

        for (auto& s : model.shapes) {
            s.selected = false;
        }

        Shape s;
        s.id = model.nextId++;
        s.type = type;
        s.x = x;
        s.y = y;
        s.width = w;
        s.height = h;
        s.color = {r, g, b};
        s.selected = true;

        if (type == "Circle") {
            s.height = s.width;
        }

        model.shapes.push_back(s);
        lastMessage = type + " added and selected";
        view.pause();
    }
    
    void selectShape() {
        if (model.shapes.empty()) {
            lastMessage = "No shapes available to select";
            view.pause();
            return;
        }

        int id = view.readInt("Enter shape ID to select: ");
        bool found = false;

        for (auto& s : model.shapes) {
            s.selected = false;
            if (s.id == id) {
                s.selected = true;
                found = true;
            }
        }

        lastMessage = found ? "Shape selected" : "Shape ID not found";
        view.pause();
    }

    void moveSelectedShape() {
        Shape* s = model.getSelectedShape();
        if (!s) {
            lastMessage = "No selected shape to move";
            view.pause();
            return;
        }

        double dx = view.readDouble("Enter delta x: ");
        double dy = view.readDouble("Enter delta y: ");

        s->x += dx;
        s->y += dy;

        ostringstream msg;
        msg << "Moved shape " << s->id << " to (" << s->x << ", " << s->y << ")";
        lastMessage = msg.str();
        view.pause();
    }

    void resizeSelectedShape() {
        Shape* s = model.getSelectedShape();
        if (!s) {
            lastMessage = "No selected shape to resize";
            view.pause();
            return;
        }

        double newW = view.readDouble("Enter new width: ");
        double newH = view.readDouble("Enter new height: ");

        if (newW <= 0 || newH <= 0) {
            lastMessage = "Width and height must be positive";
            view.pause();
            return;
        }

        s->width = newW;
        s->height = (s->type == "Circle") ? newW : newH;

        lastMessage = "Selected shape resized";
        view.pause();
    }

    void recolorSelectedShape() {
        Shape* s = model.getSelectedShape();
        if (!s) {
            lastMessage = "No selected shape to recolor";
            view.pause();
            return;
        }

        int r = view.readInt("Enter new R (0-255): ");
        int g = view.readInt("Enter new G (0-255): ");
        int b = view.readInt("Enter new B (0-255): ");

        s->color.r = model.clampColor(r);
        s->color.g = model.clampColor(g);
        s->color.b = model.clampColor(b);

        lastMessage = "Selected shape color updated";
        view.pause();
    }

     void deleteSelectedShape() {
        auto it = remove_if(model.shapes.begin(), model.shapes.end(), [](const Shape& s) {
            return s.selected;
        });

        if (it == model.shapes.end()) {
            lastMessage = "No selected shape to delete";
            view.pause();
            return;
        }

        model.shapes.erase(it, model.shapes.end());

        if (!model.shapes.empty()) {
            model.shapes.front().selected = true;
        }

        lastMessage = "Selected shape deleted";
        view.pause();
    }

    void showStatistics(){
        view.clearScreen();
        view.drawHeader(lastMessage);

        int rectangles = 0;
        int circles = 0;
        double totalArea = 0.0;

        for (const auto& s : model.shapes) {
            if (s.type == "Rectangle") {
                rectangles++;
            } else if (s.type == "Circle") {
                circles++;
            }
            totalArea += model.computeArea(s);
        }

        cout << "Scene Statistics\n";
        cout << "----------------\n";
        cout << "Total shapes: " << model.shapes.size() << "\n";
        cout << "Rectangles : " << rectangles << "\n";
        cout << "Circles    : " << circles << "\n";
        cout << fixed << setprecision(2);
        cout << "Total area : " << totalArea << "\n";

        const Shape* selected = model.getSelectedShape();
        if (selected) {
            cout << "Selected ID: " << selected->id << "\n";
            cout << "Selected area: " << model.computeArea(*selected) << "\n";
        } else {
            cout << "Selected ID: none\n";
        }

        view.pause();
        lastMessage = "Displayed statistics";
    }

    void saveToFile() {
        string filename = view.readString("Enter filename to save: ");
        ofstream out(filename);

        if (!out) {
            lastMessage = "Failed to open file for saving";
            view.pause();
            return;
        }

        out << model.nextId << "\n";
        out << model.shapes.size() << "\n";

        for (const auto& s : model.shapes) {
            out << s.id << "|"
                << s.type << "|"
                << s.x << "|"
                << s.y << "|"
                << s.width << "|"
                << s.height << "|"
                << s.color.r << "|"
                << s.color.g << "|"
                << s.color.b << "|"
                << s.selected << "\n";
        }

        lastMessage = "Shapes saved to file";
        view.pause();
    }

    void loadFromFile() {
        string filename = view.readString("Enter filename to load: ");
        ifstream in(filename);

        if (!in) {
            lastMessage = "Failed to open file for loading";
            view.pause();
            return;
        }

        vector<Shape> loadedShapes;
        int loadedNextId = 1;
        size_t count = 0;

        string line;
        if (!getline(in, line)) {
            lastMessage = "Invalid file format";
            view.pause();
            return;
        }
        loadedNextId = stoi(line);

        if (!getline(in, line)) {
            lastMessage = "Invalid file format";
            view.pause();
            return;
        }
        count = static_cast<size_t>(stoul(line));

        for (size_t i = 0; i < count; ++i) {
            if (!getline(in, line)) {
                lastMessage = "Unexpected end of file";
                view.pause();
                return;
            }

            stringstream ss(line);
            vector<string> parts;
            string part;

            while (getline(ss, part, '|')) {
                parts.push_back(part);
            }

            if (parts.size() != 10) {
                lastMessage = "Corrupted shape record";
                view.pause();
                return;
            }

            Shape s;
            s.id = stoi(parts[0]);
            s.type = parts[1];
            s.x = stod(parts[2]);
            s.y = stod(parts[3]);
            s.width = stod(parts[4]);
            s.height = stod(parts[5]);
            s.color.r = stoi(parts[6]);
            s.color.g = stoi(parts[7]);
            s.color.b = stoi(parts[8]);
            s.selected = (parts[9] == "1");

            loadedShapes.push_back(s);
        }

        model.shapes = loadedShapes;
        model.nextId = loadedNextId;
        lastMessage = "Shapes loaded from file";
        view.pause();
    }

     void sortShapesByArea() {
        sort(model.shapes.begin(), model.shapes.end(), [this](const Shape& a, const Shape& b) {
            return model.computeArea(a) < model.computeArea(b);
        });

        lastMessage = "Shapes sorted by area";
        view.pause();
    }

     void searchByType() {
        view.clearScreen();
        view.drawHeader(lastMessage);

        string query = view.readString("Enter type to search for: ");
        for (char& c : query) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }

        cout << "\nSearch Results\n";
        cout << "--------------\n";

        int matches = 0;
        for (const auto& s : model.shapes) {
            string typeLower = s.type;
            for (char& c : typeLower) {
                c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
            }

            if (typeLower.find(query) != string::npos) {
                cout << "ID " << s.id << ": " << s.type
                     << " at (" << s.x << ", " << s.y << ")\n";
                matches++;
            }
        }

        if (matches == 0) {
            cout << "No shapes matched the search.\n";
        }

        view.pause();
        lastMessage = "Search complete";
    }

      void clearAllShapes() {
        string confirm = view.readString("Type YES to clear all shapes: ");
        if (confirm == "YES") {
            model.shapes.clear();
            lastMessage = "All shapes cleared";
        } else {
            lastMessage = "Clear operation canceled";
        }
        view.pause();
    }
};

