// Source - https://stackoverflow.com/a/72251462
// Posted by 0x8ff
// Retrieved 2026-12-10, License - CC BY-SA 4.0

#include <QtWidgets/QDialog>
#include <QtWidgets/QApplication>
#include <QMainWindow>
#include <QTextEdit>
#include <QEvent>


#include "widget.h"

/*constexpr int CODE_SPACE_WIDTH = 1315;
constexpr int CODE_SPACE_HEIGHT = 1100;

class MyWindow : public QDialog {
public:
    MyWindow(QWidget* parent = nullptr);
};

MyWindow::MyWindow(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("IDE");
    showMaximized();
    QTextEdit *edit=new QTextEdit(this);
    edit->setGeometry(600,0,CODE_SPACE_WIDTH,CODE_SPACE_HEIGHT);
    edit->show();
    // Make widgets, etc...
}
*/

int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    Widget win;
    win.show();

    return app.exec();
}
