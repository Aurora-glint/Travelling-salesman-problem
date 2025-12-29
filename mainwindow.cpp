#include "mainwindow.h"
#include "ui_mainwindow.h"

// 结构体：绑定城市编号与坐标（编号从1开始）
struct CityInfo {
    int id;         // 城市编号（1,2,3,...）
    QPointF pos;    // 城市坐标（x,y）
};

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

// 随机生成带权无向图（含城市编号、坐标、距离矩阵）
// 参数：cityNum-城市数量，maxX/maxY-坐标最大值（适配绘图区域）
// 返回：pair<城市信息列表（编号+坐标）, 对称距离矩阵>
// 兼容高版本Qt的带编号随机无向图生成函数
QPair<QVector<CityInfo>, QVector<QVector<double>>> generateRandomUndirectedGraphWithId(int cityNum, int maxX = 600, int maxY = 400)
{
    QVector<CityInfo> cityList;
    QVector<QVector<double>> distanceMatrix;  // 先声明，不直接初始化

    // 1. 校验城市数量（3~50个，避免无效数据）
    cityNum = qBound(3, cityNum, 50);

    // 2. 随机生成城市（编号+坐标）
    QRandomGenerator* rg = QRandomGenerator::global();
    for (int i = 0; i < cityNum; ++i) {
        CityInfo city;
        city.id = i + 1;  // 编号从1开始
        city.pos.setX(rg->bounded(50, maxX - 50));  // 避开边界
        city.pos.setY(rg->bounded(50, maxY - 50));
        cityList.append(city);
    }

    // 3. 初始化距离矩阵（兼容高版本Qt：分两步，先扩行，再逐行扩列）
    distanceMatrix.resize(cityNum);  // 第一步：扩展矩阵为 cityNum 行
    for (int i = 0; i < cityNum; ++i) {
        // 第二步：每行扩展为 cityNum 列，并用 0.0 初始化
        distanceMatrix[i].resize(cityNum, 0.0);
    }

    // 4. 计算对称距离矩阵（欧几里得距离，无向图特性）
    for (int i = 0; i < cityNum; ++i) {
        for (int j = i + 1; j < cityNum; ++j) {
            double dx = cityList[i].pos.x() - cityList[j].pos.x();
            double dy = cityList[i].pos.y() - cityList[j].pos.y();
            double dist = sqrt(dx*dx + dy*dy);
            distanceMatrix[i][j] = dist;
            distanceMatrix[j][i] = dist;  // 无向图对称赋值
        }
    }

    return qMakePair(cityList, distanceMatrix);
}

void MainWindow::on_generate_map_clicked(bool checked)
{
    QRandomGenerator* rg =QRandomGenerator::global();
    int pointnum = rg->bounded(5,50);
    if(ui->lineEdit_pointnumber->text()!=""){
        pointnum = ui->lineEdit_pointnumber->text().toInt();
        std::cout<<pointnum<<std::endl;

    }
    else{
        std::cout<<"已使用随机城市数： "+ pointnum<<std::endl;
    }
    //TODO:生成随机点，并绘制
}

