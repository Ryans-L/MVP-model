#include "./Components/model.cpp"
#include "./Components/view.cpp"
#include "./Components/presenter.cpp"

int main() {
    ShapeModel model;
    ShapeView view;
    ShapePresenter presenter(model, view);
    presenter.run();
    return 0;
}