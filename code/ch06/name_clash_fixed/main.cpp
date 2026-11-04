// Полное имя = пространство имён + имя: map::draw, ui::draw.
namespace map { void draw(); }
namespace ui { void draw(); }

int main() {
    map::draw();
    ui::draw();
}
