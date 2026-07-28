#include <catch2/catch_session.hpp>

#include <QApplication>
#include <cstdlib>
#include <iostream>

// Several chart classes derive from QWidget and require a QApplication to
// exist before any of them are constructed. Default to the offscreen
// platform plugin so the suite runs headless (e.g. in CI); a real
// QT_QPA_PLATFORM set by the caller is left untouched.
int main(int argc, char* argv[]) {
    std::cout << "Hello, World!" << std::endl;
    setenv("QT_QPA_PLATFORM", "offscreen", 0);

    QApplication app(argc, argv);
    return Catch::Session().run(argc, argv);
}
