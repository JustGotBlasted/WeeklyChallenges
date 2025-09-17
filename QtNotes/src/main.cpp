#include "window_manager.h"
#include <QApplication>

int main(int argc, char **argv) {
  QApplication app(argc, argv);

  QWidget window;
  window.setFixedSize(500, 500);

  new WindowManager(&window);

  window.show();

  return app.exec();
}
