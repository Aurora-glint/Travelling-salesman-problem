#include "citygraph.h"

CityGraph::CityGraph() {}

// 拷贝构造函数
CityGraph::CityGraph(const CityGraph& other) {
    m_cities = other.m_cities;
    m_distanceMatrix = other.m_distanceMatrix;
}

// 赋值运算符
CityGraph& CityGraph::operator=(const CityGraph& other) {
    if (this != &other) {
        m_cities = other.m_cities;
        m_distanceMatrix = other.m_distanceMatrix;
    }
    return *this;
}

//参数：城市数
bool CityGraph::generateRandomGraph(int cityNum, int maxX, int maxY) {
    clear();

    // 校验城市数量
    if (cityNum < 3 || cityNum > 500) {
        qDebug() << "城市数量应在3-500之间";
        return false;
    }

    QRandomGenerator* rg = QRandomGenerator::global();
    for (int i = 0; i < cityNum; ++i) {
        CityInfo city;
        city.id = i + 1;
        city.pos.setX(rg->bounded(50, maxX - 50));//将生成的随机数化归到50.max-50的范围内，设置成城市坐标
        city.pos.setY(rg->bounded(50, maxY - 50));
        m_cities.append(city);
    }

    calculateDistanceMatrix();
    return true;
}

bool CityGraph::loadFromFile(const QString& filePath) {
    clear();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << filePath;
        return false;
    }

    QTextStream in(&file);
    bool startReadingCoords = false;
    int autoCityId = 1;
    //已打开数据集文件
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        if (line.toUpper() == "NODE_COORD_SECTION") {
            startReadingCoords = true;
            continue;
        }//到达数据部分
        if (line.toUpper() == "EOF") break;//到达结尾
        if (!startReadingCoords) continue;//未到达数据部分继续遍历

        QRegularExpression re("\\s+");
        QStringList parts = line.split(re, Qt::SkipEmptyParts);//每一个part是一行切分过的字符串
        CityInfo city;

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
            qDebug() << "无效行格式:" << line;
            continue;
        }
        m_cities.append(city);
    }

    file.close();

    if (m_cities.isEmpty()) {
        qDebug() << "未找到有效城市数据";
        return false;
    }

    // 坐标缩放
    double minX = std::numeric_limits<double>::max();
    double maxX = std::numeric_limits<double>::lowest();
    double minY = std::numeric_limits<double>::max();
    double maxY = std::numeric_limits<double>::lowest();

    for (const auto& city : m_cities) {
        minX = qMin(minX, city.pos.x());
        maxX = qMax(maxX, city.pos.x());
        minY = qMin(minY, city.pos.y());
        maxY = qMax(maxY, city.pos.y());
    }//找出给出坐标的最大值最小值

    double rangeX = qMax(maxX - minX, 1.0);
    double rangeY = qMax(maxY - minY, 1.0);
    //找出x、y宽度
    double scaleX = 800.0 / rangeX;
    double scaleY = 800.0 / rangeY;
    double unifiedScale = qMin(scaleX, scaleY); // 统一缩放因子，选择较小的缩放因子，以保证等比例缩放

    //获得比例系数
    for (auto& city : m_cities) {
        double scaledX = 50 + (city.pos.x() - minX) * unifiedScale;//预留50像素防止绘制到边缘
        double scaledY = 50 + (city.pos.y() - minY) * unifiedScale;
        city.pos.setX(scaledX);
        city.pos.setY(scaledY);
    }

    calculateDistanceMatrix();//计算邻接矩阵
    return true;
}

void CityGraph::calculateDistanceMatrix() {
    int n = m_cities.size();
    m_distanceMatrix.resize(n);

    for (int i = 0; i < n; ++i) {
        m_distanceMatrix[i].resize(n);
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                m_distanceMatrix[i][j] = 0.0;
            } else {
                double dx = m_cities[i].pos.x() - m_cities[j].pos.x();
                double dy = m_cities[i].pos.y() - m_cities[j].pos.y();
                m_distanceMatrix[i][j] = sqrt(dx*dx + dy*dy);
            }
        }
    }
}

void CityGraph::clear() {
    m_cities.clear();
    m_distanceMatrix.clear();
}
