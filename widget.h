#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QEvent>
#include <QKeyEvent>
#include <QTextEdit>
#include <QDebug>

class Widget : public QWidget
{
    Q_OBJECT
    QTextEdit *edit;
    QTextEdit *terminal;

public:
    Widget(QWidget* parent=nullptr) ;   
    ~Widget();

private slots:
    void run_file();
    void save_file();
    void open_file();

private:
    void keyPressEvent(QKeyEvent *event) override;
    bool event(QEvent* event) override;
};
#endif