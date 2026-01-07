#include "mainwindow.h"
#include "qgraphicsitem.h"
#include "ui_mainwindow.h"
#include "qgraphicsscene.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // 初始化绘图场景（绑定 UI 中的 QGraphicsView 控件）
    m_scene = new QGraphicsScene(this);
    // 设置场景范围（与 QGraphicsView 大小一致，避免超出显示）
    m_scene->setSceneRect(0, 0, 855, 855);  // 适配 855x855大小的视图
    ui->graphicsView->setScene(m_scene);    // 绑定场景到视图
    // 禁用滚动条（避免城市点靠近边缘时出现滚动条）
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    largeCities = false;
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 随机生成带权无向图（含城市编号、坐标、距离矩阵）
// 参数：cityNum-城市数量，maxX/maxY-坐标最大值（适配绘图区域）
// 返回：pair<城市信息列表（编号+坐标）, 对称距离矩阵>
// 兼容高版本Qt的带编号随机无向图生成函数
QPair<QVector<CityInfo>, QVector<QVector<double>>> MainWindow::generateRandomUndirectedGraphWithId(int cityNum, int maxX = 800, int maxY = 800)
{
    QVector<CityInfo> cityList;  //声明城市坐标点
    QVector<QVector<double>> distanceMatrix;  // 声明邻接矩阵

    // 1. 校验城市数量（3~500个，避免无效数据）
    cityNum = qBound(3, cityNum, 500);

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
            distanceMatrix[j][i] = dist;  // 无向图可以对称赋值
        }
    }
    largeCities = false;
    return qMakePair(cityList, distanceMatrix);
}


void MainWindow::on_generate_map_clicked(bool checked)
{

    QRandomGenerator* rg =QRandomGenerator::global();
    int pointnum = rg->bounded(5,50);
    if(ui->lineEdit_pointnumber->text()!= ""){
        pointnum = ui->lineEdit_pointnumber->text().toInt();
        std::cout << "已使用固定城市数：" << pointnum << std::endl;
    }//文本框若指定数量，使用该固定数，否则使用已生成的随机数
    else{
        std::cout << "已使用随机城市数：" << pointnum << std::endl;
    }

    // 生成随机点
    pair = generateRandomUndirectedGraphWithId(pointnum);

    // 绘制城市点
    drawCities(pair.first);

    // 在文本框中显示城市坐标
    QString pointsStr;
    for (const auto& city : pair.first) {
        pointsStr += QString("城市%1: (%2, %3)\n")
                         .arg(city.id)
                         .arg(city.pos.x(), 0, 'f', 1)
                         .arg(city.pos.y(), 0, 'f', 1);
    }
    ui->textBrowser_points->setText(pointsStr);
    for(auto i :result_path){
        std::cout<<"id: "<<i.id<<" "<<"Point("<<i.pos.x()<<","<<i.pos.y()<<")"<<std::endl;
    }
}


// 核心函数：绘制带编号的城市点
void MainWindow::drawCities(const QVector<CityInfo>& cityList)
{
    clearScene();  // 绘制前清空之前的内容以便重新生成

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
        QFont font("Arial", 9, QFont::Bold);  // 字体：Arial，9号，粗体
        label->setFont(font);
        label->setDefaultTextColor(Qt::black);  // 文本色：黑色
        // 文本位置：节点上方居中（避免遮挡节点）
        label->setPos(
            city.pos.x() - 4,  // 文本 x 偏移（居中）
            city.pos.y() - 25  // 文本 y 偏移（节点上方 25-8=17 px）
            );
        m_scene->addItem(label);      // 添加到场景
        m_cityLabels.append(label);    // 存入容器（便于后续清空）
    }
}

void MainWindow::draw_manyCities(const QVector<CityInfo>& cityList)
{
    clearScene();  // 绘制前清空之前的内容以便重新生成

    // 遍历所有城市，创建节点和编号
    for (const auto& city : cityList) {
        // 1. 创建城市圆形节点（半径 2px，红色填充，黑色边框）
        QGraphicsEllipseItem *node = new QGraphicsEllipseItem(city.pos.x() - 2, city.pos.y() - 2, 4, 4);
        node->setBrush(Qt::red);    // 填充色：红色
        node->setPen(QPen(Qt::black));     // 边框色：黑色
        m_scene->addItem(node);      // 添加到场景
        m_cityNodes.append(node);    // 存入容器（便于后续清空）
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
        //return QVector<CityInfo>() << cities.first();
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
// 蚁群算法求解TSP
QVector<CityInfo> MainWindow::solveTSPByACO(const QVector<CityInfo>& cities,
                                           const QVector<QVector<double>>& distMatrix)
{
    int n = cities.size();
    if (n <= 1) return cities;

    QElapsedTimer timer;
    timer.start();

    // 算法参数
    int antCount = 50;                  // 蚂蚁数量
    int maxIterations = 100;            // 最大迭代次数
    double alpha = 1.0;                 // 信息素重要程度
    double beta = 2.0;                  // 启发信息重要程度
    double evaporation = 0.5;           // 信息素挥发率
    double Q = 100.0;                   // 信息素增加强度系数

    // 初始化信息素矩阵
    QVector<QVector<double>> pheromone(n, QVector<double>(n, 1.0));

    // 初始化启发信息（距离的倒数）
    QVector<QVector<double>> heuristic(n, QVector<double>(n, 0.0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                heuristic[i][j] = 1.0 / distMatrix[i][j];
            }
        }
    }

    QVector<CityInfo> bestPath;
    double bestLength = std::numeric_limits<double>::max();

    // 主循环
    for (int iter = 0; iter < maxIterations; iter++) {
        QVector<QVector<CityInfo>> antPaths(antCount);
        QVector<double> antLengths(antCount, 0.0);

        // 每只蚂蚁构建路径
        for (int ant = 0; ant < antCount; ant++) {
            QVector<bool> visited(n, false);
            QVector<int> path;

            // 随机选择起点
            int current = rand() % n;
            path.append(current);
            visited[current] = true;

            // 构建完整路径
            while (path.size() < n) {
                // 计算选择下一个城市的概率
                QVector<double> probabilities(n, 0.0);
                double sum = 0.0;

                for (int next = 0; next < n; next++) {
                    if (!visited[next]) {
                        double tau = pow(pheromone[current][next], alpha);
                        double eta = pow(heuristic[current][next], beta);
                        probabilities[next] = tau * eta;
                        sum += probabilities[next];
                    }
                }

                // 轮盘赌选择下一个城市
                double r = (double)rand() / RAND_MAX * sum;
                double cumulative = 0.0;
                int nextCity = -1;

                for (int next = 0; next < n; next++) {
                    if (!visited[next]) {
                        cumulative += probabilities[next];
                        if (cumulative >= r) {
                            nextCity = next;
                            break;
                        }
                    }
                }

                // 如果没选到，选择第一个未访问的城市
                if (nextCity == -1) {
                    for (int next = 0; next < n; next++) {
                        if (!visited[next]) {
                            nextCity = next;
                            break;
                        }
                    }
                }

                path.append(nextCity);
                visited[nextCity] = true;
                antLengths[ant] += distMatrix[current][nextCity];
                current = nextCity;
            }

            // 回到起点
            antLengths[ant] += distMatrix[path.last()][path.first()];

            // 保存路径
            for (int idx : path) {
                antPaths[ant].append(cities[idx]);
            }
            // 添加起点形成闭合回路
            antPaths[ant].append(cities[path.first()]);
        }

        // 更新信息素（挥发）
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                pheromone[i][j] *= (1.0 - evaporation);
            }
        }

        // 更新信息素（蚂蚁释放）
        for (int ant = 0; ant < antCount; ant++) {
            double delta = Q / antLengths[ant];
            QVector<int> pathIndices;
            for (const auto& city : antPaths[ant]) {
                pathIndices.append(city.id - 1); // 转换为0-based索引
            }

            for (int i = 0; i < pathIndices.size() - 1; i++) {
                int from = pathIndices[i];
                int to = pathIndices[i + 1];
                pheromone[from][to] += delta;
                pheromone[to][from] += delta; // 无向图
            }
        }

        // 更新最优解
        for (int ant = 0; ant < antCount; ant++) {
            if (antLengths[ant] < bestLength) {
                bestLength = antLengths[ant];
                bestPath = antPaths[ant];
            }
        }

        qDebug() << "ACO迭代" << iter + 1 << "，当前最优长度：" << bestLength;
    }

    // 显示结果
    qDebug() << "ACO算法用时：" << timer.elapsed() << "ms";
    qDebug() << "最短路径长度：" << bestLength;

    ui->textBrowser_length->setText(QString::number(bestLength, 'f', 2));
    ui->textBrowser_time->setText(QString::number(timer.elapsed()) + " ms");

    QString pathStr;
    for (const auto& city : bestPath) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);

    return bestPath;
}

// Christofides算法求解TSP（近似算法）
QVector<CityInfo> MainWindow::solveTSPByChristofides(const QVector<CityInfo>& cities,
                                                    const QVector<QVector<double>>& distMatrix)
{
    int n = cities.size();
    if (n <= 1) return cities;

    QElapsedTimer timer;
    timer.start();

    // 步骤1: 构建最小生成树（Prim算法）
    QVector<bool> inTree(n, false);
    QVector<double> minDist(n, std::numeric_limits<double>::max());
    QVector<int> parent(n, -1);

    minDist[0] = 0;

    for (int i = 0; i < n - 1; i++) {
        // 找到不在树中且距离最小的顶点
        int u = -1;
        double minVal = std::numeric_limits<double>::max();

        for (int v = 0; v < n; v++) {
            if (!inTree[v] && minDist[v] < minVal) {
                minVal = minDist[v];
                u = v;
            }
        }

        if (u == -1) break;
        inTree[u] = true;

        // 更新相邻顶点的最小距离
        for (int v = 0; v < n; v++) {
            if (!inTree[v] && distMatrix[u][v] < minDist[v]) {
                minDist[v] = distMatrix[u][v];
                parent[v] = u;
            }
        }
    }

    // 步骤2: 找到所有度数为奇数的顶点
    QVector<int> degree(n, 0);
    for (int i = 1; i < n; i++) {
        degree[i]++;
        degree[parent[i]]++;
    }

    QVector<int> oddVertices;
    for (int i = 0; i < n; i++) {
        if (degree[i] % 2 == 1) {
            oddVertices.append(i);
        }
    }

    // 步骤3: 在奇数度顶点之间构建最小权完美匹配（简化版：贪心匹配）
    QVector<bool> matched(n, false);
    QVector<QPair<int, int>> matching;

    while (true) {
        // 找到未匹配的顶点
        QVector<int> unmatched;
        for (int v : oddVertices) {
            if (!matched[v]) {
                unmatched.append(v);
            }
        }

        if (unmatched.isEmpty()) break;

        // 贪心选择最短边
        double minEdge = std::numeric_limits<double>::max();
        int u1 = -1, u2 = -1;

        for (int i = 0; i < unmatched.size(); i++) {
            for (int j = i + 1; j < unmatched.size(); j++) {
                int a = unmatched[i];
                int b = unmatched[j];
                if (distMatrix[a][b] < minEdge) {
                    minEdge = distMatrix[a][b];
                    u1 = a;
                    u2 = b;
                }
            }
        }

        if (u1 != -1 && u2 != -1) {
            matching.append(qMakePair(u1, u2));
            matched[u1] = true;
            matched[u2] = true;
        } else {
            break;
        }
    }

    // 步骤4: 将MST和匹配合并，形成欧拉图
    // 构建邻接表
    QVector<QVector<int>> adjacency(n);
    for (int i = 1; i < n; i++) {
        int p = parent[i];
        if (p != -1) {
            adjacency[i].append(p);
            adjacency[p].append(i);
        }
    }

    for (const auto& match : matching) {
        adjacency[match.first].append(match.second);
        adjacency[match.second].append(match.first);
    }

    // 步骤5: 找到欧拉回路（Hierholzer算法）
    QVector<int> eulerCircuit;
    QVector<int> stack;
    stack.append(0);

    while (!stack.isEmpty()) {
        int v = stack.last();
        if (!adjacency[v].isEmpty()) {
            int u = adjacency[v].last();
            adjacency[v].pop_back();
            // 移除反向边
            for (int i = 0; i < adjacency[u].size(); i++) {
                if (adjacency[u][i] == v) {
                    adjacency[u].remove(i);
                    break;
                }
            }
            stack.append(u);
        } else {
            eulerCircuit.append(v);
            stack.pop_back();
        }
    }

    // 步骤6: 将欧拉回路转换为哈密顿回路（跳过重复顶点）
    QVector<bool> visited(n, false);
    QVector<int> hamiltonianPath;

    for (int v : eulerCircuit) {
        if (!visited[v]) {
            hamiltonianPath.append(v);
            visited[v] = true;
        }
    }

    // 添加起点形成闭合回路
    hamiltonianPath.append(hamiltonianPath.first());

    // 计算路径长度
    double totalLength = 0.0;
    for (int i = 0; i < hamiltonianPath.size() - 1; i++) {
        int from = hamiltonianPath[i];
        int to = hamiltonianPath[i + 1];
        totalLength += distMatrix[from][to];
    }

    // 转换为CityInfo路径
    QVector<CityInfo> result;
    for (int idx : hamiltonianPath) {
        result.append(cities[idx]);
    }

    qDebug() << "Christofides算法用时：" << timer.elapsed() << "ms";
    qDebug() << "近似路径长度：" << totalLength;

    ui->textBrowser_length->setText(QString::number(totalLength, 'f', 2));
    ui->textBrowser_time->setText(QString::number(timer.elapsed()) + " ms");

    QString pathStr;
    for (const auto& city : result) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);

    return result;
}

// 禁忌搜索算法求解TSP
QVector<CityInfo> MainWindow::solveTSPByTabuSearch(const QVector<CityInfo>& cities,
                                                  const QVector<QVector<double>>& distMatrix)
{
    int n = cities.size();
    if (n <= 1) return cities;

    QElapsedTimer timer;
    timer.start();

    // 算法参数
    int maxIterations = 1000;           // 最大迭代次数
    int tabuTenure = 20;                // 禁忌长度
    int maxStagnation = 100;            // 最大停滞迭代次数

    // 生成初始解（随机排列）
    QVector<int> currentSolution(n);
    for (int i = 0; i < n; i++) {
        currentSolution[i] = i;
    }

    // 随机打乱
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(currentSolution[i], currentSolution[j]);
    }

    // 计算初始路径长度
    auto calculateLength = [&](const QVector<int>& solution) {
        double length = 0.0;
        for (int i = 0; i < n - 1; i++) {
            length += distMatrix[solution[i]][solution[i + 1]];
        }
        length += distMatrix[solution[n - 1]][solution[0]]; // 回到起点
        return length;
    };

    double currentLength = calculateLength(currentSolution);
    QVector<int> bestSolution = currentSolution;
    double bestLength = currentLength;

    // 禁忌表：记录交换操作及其禁忌期限
    QMap<QPair<int, int>, int> tabuList;

    int stagnationCount = 0;

    // 主循环
    for (int iter = 0; iter < maxIterations; iter++) {
        // 生成邻域解（2-opt交换）
        double bestNeighborLength = std::numeric_limits<double>::max();
        QVector<int> bestNeighborSolution;
        QPair<int, int> bestSwap;

        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                // 检查禁忌状态
                QPair<int, int> swapKey = qMakePair(i, j);
                bool isTabu = tabuList.contains(swapKey) &&
                              (iter - tabuList[swapKey] < tabuTenure);

                // 生成邻域解（2-opt交换）
                QVector<int> neighborSolution = currentSolution;

                // 反转i和j之间的序列
                int left = i, right = j;
                while (left < right) {
                    std::swap(neighborSolution[left], neighborSolution[right]);
                    left++;
                    right--;
                }

                double neighborLength = calculateLength(neighborSolution);

                // 藐视准则：如果比历史最优解好，即使禁忌也接受
                bool isAspiration = neighborLength < bestLength;

                if ((!isTabu || isAspiration) && neighborLength < bestNeighborLength) {
                    bestNeighborLength = neighborLength;
                    bestNeighborSolution = neighborSolution;
                    bestSwap = swapKey;
                }
            }
        }

        // 更新当前解
        if (!bestNeighborSolution.isEmpty()) {
            currentSolution = bestNeighborSolution;
            currentLength = bestNeighborLength;

            // 更新禁忌表
            tabuList[bestSwap] = iter;

            // 更新最优解
            if (currentLength < bestLength) {
                bestSolution = currentSolution;
                bestLength = currentLength;
                stagnationCount = 0;
            } else {
                stagnationCount++;
            }
        }

        // 检查停滞
        if (stagnationCount >= maxStagnation) {
            // 多样化策略：随机扰动
            int perturbationSize = n / 4;
            for (int k = 0; k < perturbationSize; k++) {
                int i = rand() % n;
                int j = rand() % n;
                std::swap(currentSolution[i], currentSolution[j]);
            }
            currentLength = calculateLength(currentSolution);
            stagnationCount = 0;
        }

        // 定期清理禁忌表
        if (iter % 100 == 0) {
            QList<QPair<int, int>> keys = tabuList.keys();
            for (const auto& key : keys) {
                if (iter - tabuList[key] >= tabuTenure * 2) {
                    tabuList.remove(key);
                }
            }
        }

        if (iter % 100 == 0) {
            qDebug() << "禁忌搜索迭代" << iter << "，当前最优长度：" << bestLength;
        }
    }

    // 添加起点形成闭合回路
    bestSolution.append(bestSolution.first());

    // 转换为CityInfo路径
    QVector<CityInfo> result;
    for (int idx : bestSolution) {
        result.append(cities[idx]);
    }

    qDebug() << "禁忌搜索算法用时：" << timer.elapsed() << "ms";
    qDebug() << "最优路径长度：" << bestLength;

    ui->textBrowser_length->setText(QString::number(bestLength, 'f', 2));
    ui->textBrowser_time->setText(QString::number(timer.elapsed()) + " ms");

    QString pathStr;
    for (const auto& city : result) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);

    return result;
}

// 模拟退火算法求解TSP
QVector<CityInfo> MainWindow::solveTSPBySimulatedAnnealing(const QVector<CityInfo>& cities,
                                                          const QVector<QVector<double>>& distMatrix)
{
    int n = cities.size();
    if (n <= 1) return cities;

    QElapsedTimer timer;
    timer.start();

    // 算法参数
    double initialTemperature = 1000.0;  // 初始温度
    double finalTemperature = 1e-8;      // 终止温度
    double coolingRate = 0.995;          // 冷却速率
    int movesPerTemp = 100;              // 每个温度下的移动次数

    // 生成初始解（随机排列）
    QVector<int> currentSolution(n);
    for (int i = 0; i < n; i++) {
        currentSolution[i] = i;
    }

    // 随机打乱
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(currentSolution[i], currentSolution[j]);
    }

    // 计算路径长度
    auto calculateLength = [&](const QVector<int>& solution) {
        double length = 0.0;
        for (int i = 0; i < n - 1; i++) {
            length += distMatrix[solution[i]][solution[i + 1]];
        }
        length += distMatrix[solution[n - 1]][solution[0]]; // 回到起点
        return length;
    };

    double currentLength = calculateLength(currentSolution);
    QVector<int> bestSolution = currentSolution;
    double bestLength = currentLength;

    double temperature = initialTemperature;
    int iteration = 0;

    // 主循环
    while (temperature > finalTemperature) {
        for (int move = 0; move < movesPerTemp; move++) {
            // 生成邻域解（随机交换两个城市）
            QVector<int> neighborSolution = currentSolution;

            int i = rand() % n;
            int j = rand() % n;
            while (i == j) {
                j = rand() % n;
            }

            std::swap(neighborSolution[i], neighborSolution[j]);

            double neighborLength = calculateLength(neighborSolution);
            double delta = neighborLength - currentLength;

            // Metropolis准则
            if (delta < 0 || exp(-delta / temperature) > (double)rand() / RAND_MAX) {
                currentSolution = neighborSolution;
                currentLength = neighborLength;

                // 更新最优解
                if (currentLength < bestLength) {
                    bestSolution = currentSolution;
                    bestLength = currentLength;
                }
            }
        }

        // 降温
        temperature *= coolingRate;
        iteration++;

        if (iteration % 100 == 0) {
            qDebug() << "SA迭代" << iteration << "，温度：" << temperature
                     << "，当前最优长度：" << bestLength;
        }
    }

    // 添加起点形成闭合回路
    bestSolution.append(bestSolution.first());

    // 转换为CityInfo路径
    QVector<CityInfo> result;
    for (int idx : bestSolution) {
        result.append(cities[idx]);
    }

    qDebug() << "模拟退火算法用时：" << timer.elapsed() << "ms";
    qDebug() << "最优路径长度：" << bestLength;

    ui->textBrowser_length->setText(QString::number(bestLength, 'f', 2));
    ui->textBrowser_time->setText(QString::number(timer.elapsed()) + " ms");

    QString pathStr;
    for (const auto& city : result) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);

    return result;
}

// 遗传算法求解TSP
QVector<CityInfo> MainWindow::solveTSPByGeneticAlgorithm(const QVector<CityInfo>& cities,
                                                        const QVector<QVector<double>>& distMatrix)
{
    int n = cities.size();
    if (n <= 1) return cities;

    QElapsedTimer timer;
    timer.start();

    // 算法参数
    int populationSize = 100;            // 种群大小
    int maxGenerations = 500;            // 最大代数
    double crossoverRate = 0.8;          // 交叉概率
    double mutationRate = 0.2;           // 变异概率
    int tournamentSize = 5;              // 锦标赛选择的大小

    // 计算路径长度的适应度函数（路径越短，适应度越高）
    auto calculateFitness = [&](const QVector<int>& solution) {
        double length = 0.0;
        for (int i = 0; i < n - 1; i++) {
            length += distMatrix[solution[i]][solution[i + 1]];
        }
        length += distMatrix[solution[n - 1]][solution[0]]; // 回到起点
        return 1.0 / length;  // 路径越短，适应度越高
    };

    // 初始化种群
    QVector<QVector<int>> population(populationSize);
    QVector<double> fitness(populationSize);

    for (int i = 0; i < populationSize; i++) {
        // 生成随机排列
        QVector<int> individual(n);
        for (int j = 0; j < n; j++) {
            individual[j] = j;
        }

        // 随机打乱
        for (int j = n - 1; j > 0; j--) {
            int k = rand() % (j + 1);
            std::swap(individual[j], individual[k]);
        }

        population[i] = individual;
        fitness[i] = calculateFitness(individual);
    }

    // 锦标赛选择
    auto tournamentSelection = [&]() -> int {
        int best = rand() % populationSize;
        double bestFitness = fitness[best];

        for (int i = 1; i < tournamentSize; i++) {
            int candidate = rand() % populationSize;
            if (fitness[candidate] > bestFitness) {
                best = candidate;
                bestFitness = fitness[candidate];
            }
        }

        return best;
    };

    // 顺序交叉（OX）
    auto orderCrossover = [&](const QVector<int>& parent1, const QVector<int>& parent2) -> QVector<int> {
        QVector<int> child(n, -1);

        int start = rand() % n;
        int end = rand() % n;
        if (start > end) std::swap(start, end);

        // 复制父代1的片段
        for (int i = start; i <= end; i++) {
            child[i] = parent1[i];
        }

        // 从父代2填充剩余位置
        int childPos = (end + 1) % n;
        for (int i = 0; i < n; i++) {
            int gene = parent2[(end + 1 + i) % n];
            bool geneExists = false;

            // 检查基因是否已在子代中
            for (int j = start; j <= end; j++) {
                if (child[j] == gene) {
                    geneExists = true;
                    break;
                }
            }

            if (!geneExists) {
                child[childPos] = gene;
                childPos = (childPos + 1) % n;
                if (childPos == start) childPos = (end + 1) % n;
            }
        }

        return child;
    };

    // 交换变异
    auto swapMutation = [&](QVector<int>& individual) {
        if ((double)rand() / RAND_MAX < mutationRate) {
            int i = rand() % n;
            int j = rand() % n;
            while (i == j) {
                j = rand() % n;
            }
            std::swap(individual[i], individual[j]);
        }
    };

    // 保存最佳个体
    QVector<int> bestIndividual = population[0];
    double bestFitness = fitness[0];

    // 进化主循环
    for (int generation = 0; generation < maxGenerations; generation++) {
        QVector<QVector<int>> newPopulation(populationSize);

        // 精英保留：保留最佳个体
        newPopulation[0] = bestIndividual;

        // 生成新种群
        for (int i = 1; i < populationSize; i++) {
            // 选择
            int parent1Idx = tournamentSelection();
            int parent2Idx = tournamentSelection();

            const QVector<int>& parent1 = population[parent1Idx];
            const QVector<int>& parent2 = population[parent2Idx];

            QVector<int> child;

            // 交叉
            if ((double)rand() / RAND_MAX < crossoverRate) {
                child = orderCrossover(parent1, parent2);
            } else {
                // 随机选择一个父代
                child = (rand() % 2 == 0) ? parent1 : parent2;
            }

            // 变异
            swapMutation(child);

            newPopulation[i] = child;
        }

        // 更新种群
        population = newPopulation;

        // 计算新适应度
        for (int i = 0; i < populationSize; i++) {
            fitness[i] = calculateFitness(population[i]);

            // 更新最佳个体
            if (fitness[i] > bestFitness) {
                bestFitness = fitness[i];
                bestIndividual = population[i];
            }
        }

        if (generation % 50 == 0) {
            double bestLength = 1.0 / bestFitness;
            qDebug() << "GA代数" << generation << "，最优路径长度：" << bestLength;
        }
    }

    // 计算最佳路径长度
    double bestLength = 1.0 / bestFitness;

    // 添加起点形成闭合回路
    bestIndividual.append(bestIndividual.first());

    // 转换为CityInfo路径
    QVector<CityInfo> result;
    for (int idx : bestIndividual) {
        result.append(cities[idx]);
    }

    qDebug() << "遗传算法用时：" << timer.elapsed() << "ms";
    qDebug() << "最优路径长度：" << bestLength;

    ui->textBrowser_length->setText(QString::number(bestLength, 'f', 2));
    ui->textBrowser_time->setText(QString::number(timer.elapsed()) + " ms");

    QString pathStr;
    for (const auto& city : result) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);

    return result;
}

// 实现 clearScene，释放所有图形项内存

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
        QPen pen(Qt::red, 3, Qt::SolidLine);
        line->setPen(pen);

        // 添加到场景并管理生命周期
        m_scene->addItem(line);
        m_pathLines.append(line);
        // 停顿 ，不阻塞 UI，且当前绘图内容实时显示
        QEventLoop loop;  // 局部事件循环
        QTimer::singleShot(200, &loop, &QEventLoop::quit);  // 延时后退出循环
        loop.exec();  // 执行循环，期间处理 UI 刷新事件
    }
}


// 绘制最短路径
void MainWindow::draw_manyPath(const QVector<CityInfo>& path)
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
        QPen pen(Qt::red, 3, Qt::SolidLine);
        line->setPen(pen);

        // 添加到场景并管理生命周期
        m_scene->addItem(line);
        m_pathLines.append(line);
        // 停顿 ，不阻塞 UI，且当前绘图内容实时显示
        QEventLoop loop;  // 局部事件循环
        QTimer::singleShot(10, &loop, &QEventLoop::quit);  // 延时后退出循环
        loop.exec();  // 执行循环，期间处理 UI 刷新事件
    }
}

void MainWindow::on_search_button1_clicked(bool checked)
{
    // 使用DP算法求解最短路径
    if (pair.first.size() <= 21) {  // 限制城市数量，避免DP算法过慢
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
}

void MainWindow::on_search_button2_clicked(bool checked)
{
    // 使用蚁群算法求解最短路径
    if (pair.first.size() <= 700) {  // 限制城市数量
        result_path = solveTSPByACO(pair.first, pair.second);
        if(largeCities == false)
            drawPath(result_path);
        else draw_manyPath(result_path);
    } else {
        qDebug() << "城市数量过多，跳过蚁群算法计算";
        // 清空结果路径
        result_path.clear();
        // 清空UI显示
        ui->textBrowser_length->clear();
        ui->textBrowser_time->clear();
        ui->textBrowser_path->clear();
    }
}



void MainWindow::on_search_button3_clicked(bool checked)
{
    // 使用Christofides算法求解最短路径
    if (pair.first.size() <= 9999) {  // 限制城市数量
        result_path = solveTSPByChristofides(pair.first, pair.second);
        if(largeCities == false)
            drawPath(result_path);
        else draw_manyPath(result_path);
    } else {
        qDebug() << "城市数量过多，跳过算法计算";
        // 清空结果路径
        result_path.clear();
        // 清空UI显示
        ui->textBrowser_length->clear();
        ui->textBrowser_time->clear();
        ui->textBrowser_path->clear();
    }
}


void MainWindow::on_search_button4_clicked(bool checked)
{
    // 使用TabuSearch算法求解最短路径
    if (pair.first.size() <= 600) {  // 限制城市数量
        result_path = solveTSPByTabuSearch(pair.first, pair.second);
        if(largeCities == false)
            drawPath(result_path);
        else draw_manyPath(result_path);
    } else {
        qDebug() << "城市数量过多，跳过算法计算";
        // 清空结果路径
        result_path.clear();
        // 清空UI显示
        ui->textBrowser_length->clear();
        ui->textBrowser_time->clear();
        ui->textBrowser_path->clear();
    }
}


void MainWindow::on_search_button5_clicked()
{
    // 使用SimulatedAnnealing算法求解最短路径
    if (pair.first.size() <= 7000) {  // 限制城市数量
        result_path = solveTSPBySimulatedAnnealing(pair.first, pair.second);
        if(largeCities == false)
            drawPath(result_path);
        else draw_manyPath(result_path);
    } else {
        qDebug() << "城市数量过多，跳过算法计算";
        // 清空结果路径
        result_path.clear();
        // 清空UI显示
        ui->textBrowser_length->clear();
        ui->textBrowser_time->clear();
        ui->textBrowser_path->clear();
    }
}


void MainWindow::on_search_button6_clicked(bool checked)
{
    // 使用遗传算法求解最短路径
    if (pair.first.size() <= 600) {  // 限制城市数量
        result_path = solveTSPByGeneticAlgorithm(pair.first, pair.second);
        if(largeCities == false)
            drawPath(result_path);
        else draw_manyPath(result_path);
    } else {
        qDebug() << "城市数量过多，跳过算法计算";
        // 清空结果路径
        result_path.clear();
        // 清空UI显示
        ui->textBrowser_length->clear();
        ui->textBrowser_time->clear();
        ui->textBrowser_path->clear();
    }
}

void MainWindow::on_delete_button_clicked(bool checked)
{
    // 绘制前清空之前的城市点
     clearScene();
    //清空生成的点和图
    pair.first.clear();
    pair.second.clear();
    // 清空结果路径
    result_path.clear();
    // 清除之前的路径
    qDeleteAll(m_pathLines);
    m_pathLines.clear();

    // 清空UI显示
    ui->textBrowser_length->clear();
    ui->textBrowser_time->clear();
    ui->textBrowser_path->clear();

    largeCities = false;
}

// 从VLSM TSP数据集加载城市并生成距离矩阵
QPair<QVector<CityInfo>, QVector<QVector<double>>> MainWindow::loadCitiesFromDataset(const QString& filePath)
{
    QVector<CityInfo> cityList;
    QVector<QVector<double>> distanceMatrix;

    // 打开文件
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "❌ 无法打开数据集文件：" << filePath;
        return qMakePair(cityList, distanceMatrix);
    }

    QTextStream in(&file);
    //in.setCodec("UTF-8"); // 适配中文/特殊字符（根据数据集编码调整）
    bool startReadingCoords = false; // 标记是否到坐标段（兼容标准TSP格式）
    int autoCityId = 1;              // 无ID时自动分配

    // 逐行解析
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        // 处理标准TSP文件头部
        if (line.toUpper() == "NODE_COORD_SECTION") {
            startReadingCoords = true;
            continue;
        }
        if (line.toUpper() == "EOF") break; // 结束标记
        if (!startReadingCoords) continue;  // 未到坐标段，跳过

        // 分割坐标（支持空格/制表符分隔）
        QRegularExpression re("\\s+");  // 匹配一个或多个空格/制表符
        QStringList parts = line.split(re, QString::SkipEmptyParts);
        CityInfo city;

        // 解析格式：1) id x y  2) x y（自动分配id）
        if (parts.size() >= 3) {
            city.id = parts[0].toInt();
            city.pos.setX(parts[1].toDouble());
            city.pos.setY(parts[2].toDouble());
            autoCityId = city.id + 1;
        } else if (parts.size() == 2) {
            city.id = autoCityId++;
            city.pos.setX(parts[0].toDouble());
            city.pos.setY(parts[1].toDouble());
        } else {
            qDebug() << "⚠️ 无效行格式：" << line;
            continue;
        }
        cityList.append(city);
    }
    file.close();

    // 空数据校验
    if (cityList.isEmpty()) {
        qDebug() << "❌ 数据集无有效城市信息";
        return qMakePair(cityList, distanceMatrix);
    }

    // ========== 坐标缩放：适配绘图区域 ==========
    double minX = std::numeric_limits<double>::max();
    double maxX = std::numeric_limits<double>::lowest();
    double minY = std::numeric_limits<double>::max();
    double maxY = std::numeric_limits<double>::lowest();

    // 找原始坐标极值
    for (const auto& city : cityList) {
        minX = qMin(minX, city.pos.x());
        maxX = qMax(maxX, city.pos.x());
        minY = qMin(minY, city.pos.y());
        maxY = qMax(maxY, city.pos.y());
    }

    // 避免除零（所有点坐标相同时）
    double rangeX = qMax(maxX - minX, 1.0);
    double rangeY = qMax(maxY - minY, 1.0);

    // 缩放至 50~850 (X轴)、50~850 (Y轴)（避开视图边缘）
    double scaleX = 800.0 / rangeX; // 550-50=500
    double scaleY = 800.0 / rangeY; // 350-50=300

    for (auto& city : cityList) {
        double scaledX = 50 + (city.pos.x() - minX) * scaleX;
        double scaledY = 50 + (city.pos.y() - minY) * scaleY;
        city.pos.setX(scaledX);
        city.pos.setY(scaledY);
    }

    // ========== 生成距离矩阵 ==========
    int n = cityList.size();
    distanceMatrix.resize(n);
    for (int i = 0; i < n; ++i) {
        distanceMatrix[i].resize(n);
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                distanceMatrix[i][j] = 0.0;
            } else {
                double dx = cityList[i].pos.x() - cityList[j].pos.x();
                double dy = cityList[i].pos.y() - cityList[j].pos.y();
                distanceMatrix[i][j] = sqrt(dx*dx + dy*dy);
            }
        }
    }
    largeCities = true;
    qDebug() << "✅ 成功加载数据集：" << cityList.size() << "个城市";
    return qMakePair(cityList, distanceMatrix);
}

// 加载数据集按钮的槽函数
void MainWindow::on_load_dataset_button_clicked(bool checked)
{
    // 打开文件选择对话框（默认路径指向vlsi_tsp）
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("选择TSP数据集文件"),
        "D:/Pull_github/Travelling-salesman-problem/vlsi_tsp", // 数据集根目录
        tr("TSP文件 (*.tsp *.txt);;所有文件 (*.*)")
        );

    if (filePath.isEmpty()) {
        qDebug() << "ℹ️ 未选择数据集文件";
        return;
    }

    // 加载数据集并更新全局pair
    pair = loadCitiesFromDataset(filePath);
    if (pair.first.isEmpty()) return;

    // 绘制城市 + 更新文本显示
    draw_manyCities(pair.first);
    QString pointsStr;
    for (const auto& city : pair.first) {
        pointsStr += QString("城市%1: (%2, %3)\n")
                         .arg(city.id)
                         .arg(city.pos.x(), 0, 'f', 1)
                         .arg(city.pos.y(), 0, 'f', 1);
    }
    ui->textBrowser_points->setText(pointsStr);
}

