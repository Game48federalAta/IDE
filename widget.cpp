#include "widget.h"
#include <QTextEdit>
#include <QMenu>
#include <QMenuBar>
#include <QTextStream>
#include <fstream>
#include <QFile>
#include <QFileDialog>
#include <QStringList>
#include <QPalette>
#include <QColor>
#include <QObject>
#include <QProcess>
 #include <QLatin1String> 
#include <cstdlib>
#include <QTreeView>
#include <QSplitter>
#include <QShortcut>
#include <QFileSystemModel>
#include <stdlib.h>
#include <stdio.h>
#include <QFont>
#include <QByteArray>
#include <QTextCodec>
#include <unistd.h>

constexpr int CODE_SPACE_WIDTH = 1320;
constexpr int CODE_SPACE_HEIGHT = 720;

bool clocked=false;
bool view_tree=true;

int range=20;

QString file_path=nullptr;
QString language =nullptr;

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


    QAction *close_tree= new QAction;
    close_tree->setShortcut(Qt::CTRL | Qt::Key_B);
    connect(close_tree,SIGNAL(triggered()),this,SLOT(hide_tree()));

    QAction *enter=new QAction;
    enter->setShortcut(Qt::CTRL | Qt::Key_F);
    connect(enter,SIGNAL(triggered()),this,SLOT(get_stdin()));
    this->addAction(enter);



    QAction* text = new QAction;
    text->setShortcut(Qt::CTRL | Qt::Key_W);
    
    QAction* size = new QAction;
    size->setShortcut(Qt::CTRL | Qt::Key_M);

    connect(text,SIGNAL(triggered()),this, SLOT(set_text_size()));
    connect(size,SIGNAL(triggered()),this, SLOT(set_font_size()));
    connect(open,SIGNAL(triggered()),this,SLOT(open_file()));

    QMenu *file=new QMenu(this);
    file->setTitle("&File");
    file->addAction(open);

    QMenu *debug=new QMenu(this);
    debug->setTitle("&Debug");



    terminal=new QTextEdit(this);

    terminal->setGeometry(600,730,1340,300);    
    terminal->setAutoFillBackground(true);
    


    QAction *open_dir=new QAction;
    open_dir->setShortcut(Qt::CTRL |Qt::Key_T);


    connect(open_dir,SIGNAL(triggered()),this,SLOT(open_dir()));

    model = new QFileSystemModel();   
    model->setRootPath(QDir::currentPath());

    tree = new QTreeView(this);
    tree->setModel(model);
    tree->setGeometry(0,40,580,960);
    tree->setHeaderHidden(true);
    tree->show();

    connect(tree,SIGNAL(clicked(QModelIndex)),this,SLOT(show_tree(QModelIndex)));

    this->addAction(text);
    this->addAction(close_terminal);
    this->addAction(size);
    menuBar->addMenu(debug);    
    menuBar->addMenu(run);
    menuBar->addMenu(file);

    this->addAction(open_dir);

    this->addAction(close_tree);    
    terminal->show();
    menuBar->show();
    edit->show();

}
Widget::~Widget()
{

}

void Widget::find_language(const QString &source)
{
    if(source.endsWith(".cpp") ||source.endsWith(".cc") )
    {
        language="cpp";
    }else if(source.endsWith(".py")){
        language ="python";
    }
    else if(source.endsWith(".c")){
        language ="c";
    }
}

void Widget::show_tree(const QModelIndex &index)
{   
    QString path = model->filePath(index);
    file_path = path;
    QFile file(path);
    find_language(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream in(&file);
   
    QString source = in.readAll();
    
    edit->setPlainText(source);

}

void Widget::set_text_size()
{
    QFont font = this->edit->font(); font. setPointSize(range+1); this->edit->setFont(font);
    range+=1;
}

void Widget::set_font_size()
{
    QFont font = this->edit->font(); font. setPointSize(range-1); this->edit->setFont(font);
    range-=1;
}

void Widget::get_stdin()
{
    //run->waitForReadyRead();
    //QString output(terminal->toPlainText());
    //const char* msg = output.toStdString().c_str();

    // Write the data
    //run->write(myChar,sizeof(myChar));
    //run->waitForBytesWritten();
    //run->closeWriteChannel();

    // Wait for finished
    //run->waitForFinished();


    //write(STDIN_FILENO,(void*)msg,sizeof(msg));
    //read(STDIN_FILENO,(void*)msg,sizeof(msg));

    QString stdin(terminal->toPlainText());
    const char* data = stdin.toStdString().c_str();
    run->write(data,sizeof(data));
    run->waitForBytesWritten();
    run->closeWriteChannel();
    run->readChannel();
    terminal->setText(run->readAllStandardOutput());

}

void Widget::hide_terminal()
{
    if(clocked == true){
        terminal->show();
        edit->setGeometry(600,0,CODE_SPACE_WIDTH ,CODE_SPACE_HEIGHT);
        clocked=false;
    }else{
        terminal->hide();
        edit->setGeometry(600,0,CODE_SPACE_WIDTH ,CODE_SPACE_HEIGHT  + 300);

        clocked=true;
    }
}


void Widget::hide_tree()
{
    if(view_tree == true){
        tree->hide();
        edit->setGeometry(0,0,CODE_SPACE_WIDTH +580 ,CODE_SPACE_HEIGHT);
        terminal->setGeometry(0,730,1340+580,300);
        view_tree=false;
    }else{
        tree->show();
        edit->setGeometry(600,0,CODE_SPACE_WIDTH ,CODE_SPACE_HEIGHT);
        terminal->setGeometry(600,730,1340,300);
        view_tree=true;
    }
}

void Widget::run_file()
{

    if(language == "cpp")
    {
        qDebug()<<"language cpp";
    

        QStringList arguments;
        arguments << "-o" << "output1"<< file_path;


        QProcess *first=new QProcess(this);
        
        
        first->setProcessChannelMode(QProcess::MergedChannels);
        first->setProgram("g++");
        first->start("g++",arguments);


        run = new QProcess(this);
        
        run->setProcessChannelMode(QProcess::MergedChannels );
        connect(run,&QProcess::readyRead,this,&Widget::show_out);
        run->start("./output1");

    }else if(language =="python")
    {
       qDebug()<<"language python";
    

        QStringList arguments;
        arguments  << file_path;
        qDebug()<<file_path;

        a=new QProcess(this);
        
        
        a->setProcessChannelMode(QProcess::MergedChannels);
        connect(a,&QProcess::readyRead,this,&Widget::show_);
        a->start("python",arguments);
        qDebug()<<a->readAll().data();
        terminal->append(a->readAllStandardError());
        terminal->setText(a->readAllStandardOutput());
    }
    else if(language =="c")
    {
        qDebug()<<"language c";
    

        QStringList arguments;
        arguments << "-o" << "output1"<< file_path;


        QProcess *first=new QProcess(this);
        
        
        first->setProcessChannelMode(QProcess::MergedChannels);
        first->setProgram("gcc");
        first->start("gcc",arguments);


        run = new QProcess(this);
        
        run->setProcessChannelMode(QProcess::MergedChannels );
        connect(run,&QProcess::readyRead,this,&Widget::show_out);
        run->start("./output1");
    }
    //system("g++ -o output1 outputany.cc");
    //system("./output1");
    
}
void Widget::show_ ()
{
    terminal->append(a->readAllStandardError());
    terminal->setText(a->readAll().data());
}

void Widget::show_out(){
    terminal->append(run->readAllStandardError());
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
    file_path=selected_file.at(0);
    find_language(selected_file.at(0));

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream in(&file);
   
    QString source = in.readAll();
    
    edit->setPlainText(source);
    
}

void Widget::open_dir()
{
    /*QString dir = QFileDialog::getExistingDirectory(this, tr("Open Directory"),
                                                "/home",
                                                QFileDialog::ShowDirsOnly
                                                | QFileDialog::DontResolveSymlinks);

*/
    QFileSystemModel *model = new QFileSystemModel(this);   

    QFileDialog *dir=new QFileDialog;
    dir->setFileMode(QFileDialog::Directory);
    dir->setOption(QFileDialog::ShowDirsOnly, false);

    QStringList selected_file;

    if(dir->exec()){
        selected_file=dir->selectedFiles();
    }
    model->setRootPath(selected_file.at(0));
    qDebug()<<selected_file.at(0);
    tree->setModel(model);
    tree->setRootIndex(model->index(selected_file.at(0)));

    
}

void Widget::save_file(){
    auto source = edit->toPlainText();
    QFile path(file_path);
    QString filename=path.fileName();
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