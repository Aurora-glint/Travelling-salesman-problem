#ifndef TSPSOLVER_H
#define TSPSOLVER_H

#include "citygraph.h"
#include <QElapsedTimer>
#include <QVector>
#include <QDebug>
#include <QMap>
#include <QPair>

struct TSPResult {
    QVector<CityInfo> path;
    double length;
    qint64 timeMs;
    QString algorithmName;
    QString errorMessage;

    TSPResult() : length(0.0), timeMs(0) {}
    bool isValid() const { return !path.isEmpty(); }
};

class TSPSolver {
public:
    virtual ~TSPSolver() {}
    virtual TSPResult solve(const CityGraph& graph) = 0;
    virtual QString name() const = 0;
    virtual bool supportsCityCount(int count) const = 0;

protected:
    void validateInput(const CityGraph& graph, TSPResult& result);
};

// 动态规划算法
class DPSolver : public TSPSolver {
public:
    DPSolver(int maxCities = 20);

    TSPResult solve(const CityGraph& graph) override;
    QString name() const override { return "动态规划算法"; }
    bool supportsCityCount(int count) const override { return count <= m_maxCities; }

private:
    int m_maxCities;
};

// 蚁群算法
class ACOSolver : public TSPSolver {
public:
    ACOSolver(int antCount = 50, int maxIterations = 100);

    TSPResult solve(const CityGraph& graph) override;
    QString name() const override { return "蚁群算法"; }
    bool supportsCityCount(int count) const override { return count <= 700; }

private:
    int m_antCount;
    int m_maxIterations;
    double m_alpha = 1.0;
    double m_beta = 2.0;
    double m_evaporation = 0.5;
    double m_Q = 100.0;
};

// Christofides算法
class ChristofidesSolver : public TSPSolver {
public:
    ChristofidesSolver();

    TSPResult solve(const CityGraph& graph) override;
    QString name() const override { return "Christofides算法"; }
    bool supportsCityCount(int count) const override { return count <= 9999; }
};

// 禁忌搜索算法
class TabuSearchSolver : public TSPSolver {
public:
    TabuSearchSolver(int maxIterations = 1000, int tabuTenure = 20);

    TSPResult solve(const CityGraph& graph) override;
    QString name() const override { return "禁忌搜索算法"; }
    bool supportsCityCount(int count) const override { return count <= 600; }

private:
    int m_maxIterations;
    int m_tabuTenure;
};

// 模拟退火算法
class SimulatedAnnealingSolver : public TSPSolver {
public:
    SimulatedAnnealingSolver(double initialTemp = 1000.0, double coolingRate = 0.995);

    TSPResult solve(const CityGraph& graph) override;
    QString name() const override { return "模拟退火算法"; }
    bool supportsCityCount(int count) const override { return count <= 7000; }

private:
    double m_initialTemperature;
    double m_coolingRate;
};

// 遗传算法
class GeneticAlgorithmSolver : public TSPSolver {
public:
    GeneticAlgorithmSolver(int populationSize = 100, int maxGenerations = 500);

    TSPResult solve(const CityGraph& graph) override;
    QString name() const override { return "遗传算法"; }
    bool supportsCityCount(int count) const override { return count <= 600; }

private:
    int m_populationSize;
    int m_maxGenerations;
    double m_crossoverRate = 0.8;
    double m_mutationRate = 0.2;
    int m_tournamentSize = 5;
};

#endif // TSPSOLVER_H
