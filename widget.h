#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QEvent>
#include <QKeyEvent>
#include <QTextEdit>
#include <QDebug>
#include <QProcess>
#include <QTreeView>


class Widget : public QWidget
{
    Q_OBJECT
    QTextEdit *edit;
    QTextEdit *terminal;
    QProcess *run;
    QTreeView *tree;

public:
    Widget(QWidget* parent=nullptr) ;   
    ~Widget();

private slots:
    void run_file();
    void save_file();
    void open_file();
    void show_out();    
    void hide_terminal();
    void get_stdin();
    void hide_tree();

private:
    void keyPressEvent(QKeyEvent *event) override;
    bool event(QEvent* event) override;
};
#endif