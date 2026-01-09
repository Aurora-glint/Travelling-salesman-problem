#ifndef CITYGRAPH_H
#define CITYGRAPH_H

#include <QVector>
#include <QPointF>
#include <QString>
#include <QDebug>
#include <cmath>
#include <limits>
#include <QRandomGenerator>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>

//城市对象
struct CityInfo {
    int id;
    QPointF pos;

    CityInfo() : id(0) {}
    CityInfo(int id, const QPointF& pos) : id(id), pos(pos) {}
};

class CityGraph {
public:
    CityGraph();
    CityGraph(const CityGraph& other);  // 添加拷贝构造函数
    CityGraph& operator=(const CityGraph& other);  // 添加赋值运算符

    // 生成随机图
    bool generateRandomGraph(int cityNum, int maxX = 800, int maxY = 800);

    // 从文件加载
    bool loadFromFile(const QString& filePath);

    // 获取数据
    const QVector<CityInfo>& cities() const { return m_cities; }
    const QVector<QVector<double>>& distanceMatrix() const { return m_distanceMatrix; }
    int cityCount() const { return m_cities.size(); }

    // 清空数据
    void clear();

    // 检查是否为空
    bool isEmpty() const { return m_cities.isEmpty(); }

private:
    void calculateDistanceMatrix();

    QVector<CityInfo> m_cities;
    QVector<QVector<double>> m_distanceMatrix;
};

#endif // CITYGRAPH_H
