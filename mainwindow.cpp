#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{

    delete ui;
}

/*
void MainWindow::drawLine()
{
    QPoint point1(70,6);
    QLine line(50,50,-50,-50);
    QPen pen(Qt::red, 1);
    QString pointsInfo;
    int num;
    //生成随机数
    if(n == 0)
    {
        num=rand()%17+3;
        n = num;
    }
    else
        num = n;

    if (pointx) delete[] pointx;
    if (pointy) delete[] pointy;
    if (map) {
        for (int i = 0; i <= n; ++i)
            delete[] map[i];
        delete[] map;
    }
    if (bestx) delete[] bestx;

    // 分配新空间
    pointx = new double[num + 1];
    pointy = new double[num + 1];
    map = new int*[num + 1];
    for (int i = 0; i <= num; ++i)
        map[i] = new int[num + 1];
    bestx = new int[num + 1];

    int x[num+1];
    for(int i=1;i<=num;i++){
        x[i]=i;
    }
    for(int i=1;i<=num;i++){
        pointx[i]=rand()%300+(rand()%300)*10e-3;
        pointy[i]=rand()%200+(rand()%200)*10e-3;
    }

    for(int i = 1; i <= num; i++)
    {
        QGraphicsEllipseItem* ellipse = scene.addEllipse(pointx[i],pointy[i], 4, 4);
        QString coordinates = QString::number(i);
        QGraphicsTextItem* text = scene.addText(coordinates);
        text->setPos(pointx[i], pointy[i] - 15);
        pointsInfo.append(QString("Point %1: (%2, %3)\n").arg(i).arg(pointx[i]).arg(pointy[i]));

    }
    ui->textEdit->setText(pointsInfo);
}
*/



void MainWindow::on_generate_map_clicked(bool checked)
{
    //TODO:生成随机点，并绘制
}

