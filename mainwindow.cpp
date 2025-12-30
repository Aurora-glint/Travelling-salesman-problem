#include "mainwindow.h"
#include "qgraphicsitem.h"
#include "ui_mainwindow.h"
#include "qgraphicsscene.h"
#include <QElapsedTimer>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // 初始化绘图场景（绑定 UI 中的 QGraphicsView 控件）
    m_scene = new QGraphicsScene(this);
    // 设置场景范围（与 QGraphicsView 大小一致，避免超出显示）
    m_scene->setSceneRect(0, 0, 600, 400);  // 适配 600x400 大小的视图
    ui->graphicsView->setScene(m_scene);    // 绑定场景到视图
    // 禁用滚动条（避免城市点靠近边缘时出现滚动条）
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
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
        distanceMatrix[i].resize(cityNum);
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
    if(ui->lineEdit_pointnumber->text()!= ""){
        pointnum = ui->lineEdit_pointnumber->text().toInt();
        std::cout << "已使用固定城市数：" << pointnum << std::endl;
    }
    else{
        std::cout << "已使用随机城市数：" << pointnum << std::endl;
    }

    // 生成随机点，并绘制
    pair = generateRandomUndirectedGraphWithId(pointnum);

    // 绘制城市点
    drawCities(pair.first);


}


// 核心函数：绘制带编号的城市点
void MainWindow::drawCities(const QVector<CityInfo>& cityList)
{
    clearScene();  // 绘制前清空之前的内容（支持重新生成）

    // 遍历所有城市，创建节点和编号
    for (const auto& city : cityList) {
        // 1. 创建城市圆形节点（半径 8px，蓝色填充，黑色边框）
        QGraphicsEllipseItem *node = new QGraphicsEllipseItem(city.pos.x() - 8, city.pos.y() - 8, 16, 16);
        node->setBrush(Qt::blue);    // 填充色：蓝色
        node->setPen(QPen(Qt::black));     // 边框色：黑色
        m_scene->addItem(node);      // 添加到场景
        m_cityNodes.append(node);    // 存入容器（便于后续清空）

        // 2. 创建城市编号文本（节点上方，黑色粗体）
        QGraphicsTextItem *label = new QGraphicsTextItem(QString::number(city.id));
        QFont font("Arial", 10, QFont::Bold);  // 字体：Arial，10号，粗体
        label->setFont(font);
        label->setDefaultTextColor(Qt::black);  // 文本色：黑色
        // 文本位置：节点上方居中（避免遮挡节点）
        label->setPos(
            city.pos.x() - 4,  // 文本 x 偏移（居中）
            city.pos.y() - 25  // 文本 y 偏移（节点上方 17px）
            );
        m_scene->addItem(label);      // 添加到场景
        m_cityLabels.append(label);    // 存入容器（便于后续清空）
    }
}

// 动态规划算法求解TSP
QVector<CityInfo> MainWindow::solveTSPByDP(const QVector<CityInfo>& cities,
                                          const QVector<QVector<double>>& distMatrix)
{
    int n = cities.size();
    if (n <= 1) return cities;

    // 检查城市数量，DP算法适用于小规模问题（n <= 20）
    if (n > 20) {
        qDebug() << "警告：城市数量" << n << "过大，DP算法可能运行缓慢！";
        // 可以在这里回退到启发式算法，这里先简单返回第一个城市
        return QVector<CityInfo>() << cities.first();
    }

    QElapsedTimer timer;
    timer.start();

    // 状态数量：2^n
    int stateSize = 1 << n;

    // DP表：dp[mask][v] 表示从起点0出发，经过mask中的城市，最后到达v的最短路径长度
    QVector<QVector<double>> dp(stateSize, QVector<double>(n, std::numeric_limits<double>::max()));
    QVector<QVector<int>> parent(stateSize, QVector<int>(n, -1));

    // 初始化：从起点0出发，只访问了起点自身，到达起点0的距离为0
    dp[1][0] = 0;  // 状态1（二进制000...001）表示只访问了城市0

    // 状态转移
    for (int mask = 1; mask < stateSize; mask++) {
        for (int v = 0; v < n; v++) {
            // 如果当前状态不可达，跳过
            if (dp[mask][v] == std::numeric_limits<double>::max()) continue;

            // 尝试从v走到未访问的城市u
            for (int u = 0; u < n; u++) {
                // 检查城市u是否已经在mask中
                if (mask & (1 << u)) continue;

                int newMask = mask | (1 << u);
                double newDist = dp[mask][v] + distMatrix[v][u];

                if (newDist < dp[newMask][u]) {
                    dp[newMask][u] = newDist;
                    parent[newMask][u] = v;
                }
            }
        }
    }

    // 找到最短哈密顿回路（最后回到起点0）
    double minDist = std::numeric_limits<double>::max();
    int lastCity = -1;
    int finalMask = stateSize - 1;  // 所有城市都访问过了（111...111）

    for (int v = 1; v < n; v++) {
        double finalDist = dp[finalMask][v] + distMatrix[v][0];
        if (finalDist < minDist) {
            minDist = finalDist;
            lastCity = v;
        }
    }

    // 回溯构建路径
    QVector<int> pathIndices;
    int currentMask = finalMask;
    int currentCity = lastCity;

    // 反向回溯
    while (currentCity != 0) {
        pathIndices.prepend(currentCity);
        int prevCity = parent[currentMask][currentCity];
        currentMask = currentMask ^ (1 << currentCity);
        currentCity = prevCity;
    }

    // 添加起点（城市0）
    pathIndices.prepend(0);
    // 为了形成回路，再添加一次起点
    pathIndices.append(0);

    // 转换为CityInfo路径
    QVector<CityInfo> result;
    for (int idx : pathIndices) {
        result.append(cities[idx]);
    }
    // 显示在UI上
    ui->textBrowser_length->setText(QString::number(minDist, 'f', 2));
    ui->textBrowser_time->setText(QString::number(timer.elapsed()) + " ms");
    //测试用输出
    qDebug() << "DP算法用时：" << timer.elapsed() << "ms";
    qDebug() << "最短路径长度：" << minDist;
    qDebug() << "路径节点数：" << result.size();

    QString pathStr;
    for (const auto& city : result) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);

    return result;
}

// 实现 clearScene，释放所有图形项内存（避免泄漏）

void MainWindow::clearScene()
{
    // 1. 释放所有图形项内存
    qDeleteAll(m_cityNodes);
    qDeleteAll(m_cityLabels);
    qDeleteAll(m_pathLines);  // 清除路径线段

    // 2. 清空容器
    m_cityNodes.clear();
    m_cityLabels.clear();
    m_pathLines.clear();  // 清空路径容器

    // 3. 清空场景
    if (m_scene) {
        m_scene->clear();
    }
}
void MainWindow::on_search_button1_clicked(bool checked)
{
    // 使用DP算法求解最短路径
    if (pair.first.size() <= 15) {  // 限制城市数量，避免DP算法过慢
        result_path = solveTSPByDP(pair.first, pair.second);
        drawPath(result_path);
    } else {
        qDebug() << "城市数量过多，跳过DP算法计算";
        // 清空结果路径
        result_path.clear();
        // 清空UI显示
        ui->textBrowser_length->clear();
        ui->textBrowser_time->clear();
        ui->textBrowser_path->clear();
    }

    // 在文本框中显示城市坐标
    QString pointsStr;
    for (const auto& city : pair.first) {
        pointsStr += QString("城市%1: (%2, %3)\n")
                         .arg(city.id)
                         .arg(city.pos.x(), 0, 'f', 1)
                         .arg(city.pos.y(), 0, 'f', 1);
    }
    ui->textBrowser__points->setText(pointsStr);
    for(auto i :result_path){
        std::cout<<"id: "<<i.id<<" "<<"Point("<<i.pos.x()<<","<<i.pos.y()<<")"<<std::endl;
    }
}

// 绘制最短路径
void MainWindow::drawPath(const QVector<CityInfo>& path)
{
    // 清除之前的路径（如果有）
    qDeleteAll(m_pathLines);
    m_pathLines.clear();

    // 路径至少需要2个点才能绘制线段
    if (path.size() < 2) return;

    // 遍历路径中的连续点，绘制线段
    for (int i = 0; i < path.size() - 1; ++i) {
        const CityInfo& from = path[i];
        const CityInfo& to = path[i + 1];

        // 创建线段（使用城市中心坐标）
        QGraphicsLineItem* line = new QGraphicsLineItem(
            from.pos.x(), from.pos.y(),
            to.pos.x(), to.pos.y()
            );

        // 设置线段样式（红色粗线，便于区分）
        QPen pen(Qt::red, 2, Qt::SolidLine);
        line->setPen(pen);

        // 添加到场景并管理生命周期
        m_scene->addItem(line);
        m_pathLines.append(line);
        // 停顿 0.5 秒（500 毫秒），不阻塞 UI，且当前绘图内容实时显示
        QEventLoop loop;  // 局部事件循环
        QTimer::singleShot(500, &loop, &QEventLoop::quit);  // 延时后退出循环
        loop.exec();  // 执行循环，期间处理 UI 刷新事件
    }
}

