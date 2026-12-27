#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QEvent>
#include <QKeyEvent>
#include <QTextEdit>
#include <QDebug>
#include <QProcess>
#include <QTreeView>
#include <QFileSystemModel>
#include <QStringDecoder>
#include <QModelIndex>


class Widget : public QWidget
{
    Q_OBJECT
    QTextEdit *edit=nullptr;
    QTextEdit *terminal=nullptr;
    QProcess *run=nullptr;
    QFileSystemModel *model=nullptr;
    QTreeView *tree=nullptr;
    QProcess *a=nullptr;


public:
    Widget(QWidget* parent=nullptr) ;   
    ~Widget();

private slots:
    void run_file();
    void save_file();
    void open_file();
    void set_font_size();
    void open_dir();
    void show_tree(const QModelIndex &index);       
    void show_out();    
    void find_language(const QString &source);
    void hide_terminal();
    void show_();
    void set_text_size();
    void get_stdin();
    void hide_tree();

private:
    void keyPressEvent(QKeyEvent *event) override;
    bool event(QEvent* event) override;
};
#endif