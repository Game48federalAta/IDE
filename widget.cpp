#include "widget.h"
#include <QTextEdit>
#include <QMenu>
#include <QMenuBar>
#include <fstream>
#include <QFile>
#include <QFileDialog>
#include <QStringList>
#include <QPalette>
#include <QColor>
#include <QObject>
#include <QProcess>
#include <cstdlib>
#include <QTreeView>
#include <QSplitter>
#include <QShortcut>
#include <QFileSystemModel>

constexpr int CODE_SPACE_WIDTH = 1320;
constexpr int CODE_SPACE_HEIGHT = 720;

bool clocked=false;

Widget::Widget(QWidget *parent)
    :QWidget(parent)
{
    setWindowTitle("IDE");
    edit=new QTextEdit(this);
    
    edit->setGeometry(600,0,CODE_SPACE_WIDTH,CODE_SPACE_HEIGHT);
    showMaximized();

    setFocus();
    QMenuBar *menuBar = new QMenuBar(this);
    

    QMenu *run=new QMenu(this);
    run->setTitle("&Run");
    
    QAction *r = new QAction();
    r->setText("Run File");
    r->setShortcut(Qt::CTRL | Qt::Key_Q);


    
    connect(r,SIGNAL(triggered()),this,SLOT(run_file()));

    QAction *save = new QAction();
    save->setText("Save File");
    save->setShortcut(Qt::CTRL | Qt::Key_S);


    connect(save,SIGNAL(triggered()),this,SLOT(save_file()));

    run->addAction(save);
    run->addAction(r);

    QAction *open = new QAction();
    open->setText("Open File");
    open->setShortcut(Qt::CTRL | Qt::Key_O);

    QAction *close_terminal= new QAction;
    close_terminal->setShortcut(Qt::CTRL | Qt::Key_N);
    connect(close_terminal,SIGNAL(triggered()),this,SLOT(hide_terminal()));


    connect(open,SIGNAL(triggered()),this,SLOT(open_file()));

    QMenu *file=new QMenu(this);
    file->setTitle("&File");
    file->addAction(open);

    QMenu *debug=new QMenu(this);
    debug->setTitle("&Debug");



    QColor*terminal_color=new QColor(255,0,255);
    terminal=new QTextEdit(this);

    terminal->setGeometry(600,730,1340,300);    
    terminal->setAutoFillBackground(true);
    

    QFileSystemModel *model = new QFileSystemModel();   
    model->setRootPath(QDir::currentPath());

    QTreeView *tree = new QTreeView(this);
    tree->setModel(model);
    tree->setGeometry(0,40,580,960);
    tree->setHeaderHidden(true);
    tree->show();


    this->addAction(close_terminal);
    menuBar->addMenu(debug);    
    menuBar->addMenu(run);
    menuBar->addMenu(file);

    terminal->show();
    menuBar->show();
    edit->show();

}
Widget::~Widget()
{

}

void Widget::hide_terminal()
{
    if(clocked == true){
        terminal->show();
        clocked=false;
    }else{
        terminal->hide();
        clocked=true;
    }
}

void Widget::run_file()
{

    QStringList arguments;
    arguments << "-o" << "output1"<< "outputany.cc";


    QProcess *first=new QProcess(this);
    
    
    first->setProcessChannelMode(QProcess::MergedChannels);
    first->setProgram("g++");
    first->start("g++",arguments);


    run = new QProcess(this);
    
    run->setProcessChannelMode(QProcess::MergedChannels );
    connect(run,&QProcess::readyRead,this,&Widget::show_out);
    run->start("./output1");


    //system("g++ -o output1 outputany.cc");
    //system("./output1");
    
}


void Widget::show_out(){
    terminal->setText(run->readAll().data());
}

void Widget::open_file()
{
    QFileDialog *dialog=new QFileDialog;
    QStringList selected_file;

    if(dialog->exec()){
        selected_file=dialog->selectedFiles();
    }
    QFile file(selected_file.at(0));

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream in(&file);
   
    QString source = in.readAll();
    
    edit->setPlainText(source);
    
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