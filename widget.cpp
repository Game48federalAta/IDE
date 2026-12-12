#include "widget.h"
#include <QTextEdit>
#include <QMenu>
#include <QMenuBar>
#include <fstream>
#include <QFile>
#include <cstdlib>


constexpr int CODE_SPACE_WIDTH = 1315;
constexpr int CODE_SPACE_HEIGHT = 1100;

Widget::Widget(QWidget *parent)
    :QWidget(parent)
{
    setWindowTitle("IDE");
    showMaximized();
    edit=new QTextEdit(this);

    edit->setGeometry(600,0,CODE_SPACE_WIDTH,CODE_SPACE_HEIGHT);
    setFocus();
    QMenuBar *menuBar = new QMenuBar(this);
    

    QMenu *run=new QMenu(this);
    run->setTitle("&Run");
    
    QAction *r = new QAction();
    r->setText("Run File");
    connect(r,SIGNAL(triggered()),this,SLOT(run_file()));

    QAction *save = new QAction();
    save->setText("Save File");
    connect(save,SIGNAL(triggered()),this,SLOT(save_file()));

    run->addAction(save);
    run->addAction(r);

    QMenu *file=new QMenu(this);
    file->setTitle("&File");

    QMenu *debug=new QMenu(this);
    debug->setTitle("&Debug");
    
    menuBar->addMenu(debug);    
    menuBar->addMenu(run);
    menuBar->addMenu(file);

    menuBar->show();
    edit->show();

}
Widget::~Widget()
{

}

void Widget::run_file()
{
    system("g++ -o output1 outputany.cc");
    system("./output1");

}
void Widget::save_file(){
    auto source = edit->toPlainText();
    QString filename="outputany.cc";
    QFile file;
    file.setFileName(filename);    

    if(file.open(QIODevice::WriteOnly|QIODevice::Text)){
        QTextStream stream(&file);
        stream << source;
    }else{
        qDebug("EERRO");
    }
    file.close();
}   

void Widget::keyPressEvent(QKeyEvent *event)
{
    qDebug() <<"pressed key "<<(char)event->key();
}
bool Widget::event(QEvent *event)
{
    if(event->type() == QEvent::KeyPress)
    {
        QKeyEvent *k_event=static_cast< QKeyEvent*>(event);

        if(k_event->key() == 'F')
        {
            exit(EXIT_FAILURE);
            return true;
        }
    }

    return QWidget::event(event);
}