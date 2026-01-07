#include "tspsolver.h"
#include <algorithm>
#include <limits>
#include <random>
#include <ctime>

// ==================== TSPSolver 基类 ====================
void TSPSolver::validateInput(const CityGraph& graph, TSPResult& result) {
    if (graph.cityCount() <= 1) {
        result.errorMessage = "城市数量太少";
    }
}

// ==================== DPSolver ====================
DPSolver::DPSolver(int maxCities) : m_maxCities(maxCities) {}

TSPResult DPSolver::solve(const CityGraph& graph) {
    TSPResult result;
    result.algorithmName = name();

    if (graph.cityCount() <= 1) {
        result.path = graph.cities();
        return result;
    }

    if (!supportsCityCount(graph.cityCount())) {
        result.errorMessage = QString("城市数量%1超过DP算法限制%2").arg(graph.cityCount()).arg(m_maxCities);
        return result;
    }

    QElapsedTimer timer;
    timer.start();

    const auto& cities = graph.cities();
    const auto& distMatrix = graph.distanceMatrix();
    int n = cities.size();

    // DP算法实现
    int stateSize = 1 << n;
    QVector<QVector<double>> dp(stateSize, QVector<double>(n, std::numeric_limits<double>::max()));
    QVector<QVector<int>> parent(stateSize, QVector<int>(n, -1));

    dp[1][0] = 0;

    for (int mask = 1; mask < stateSize; mask++) {
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] == std::numeric_limits<double>::max()) continue;

            for (int u = 0; u < n; u++) {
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

    double minDist = std::numeric_limits<double>::max();
    int lastCity = -1;
    int finalMask = stateSize - 1;

    for (int v = 1; v < n; v++) {
        double finalDist = dp[finalMask][v] + distMatrix[v][0];
        if (finalDist < minDist) {
            minDist = finalDist;
            lastCity = v;
        }
    }

    QVector<int> pathIndices;
    int currentMask = finalMask;
    int currentCity = lastCity;

    while (currentCity != 0) {
        pathIndices.prepend(currentCity);
        int prevCity = parent[currentMask][currentCity];
        currentMask = currentMask ^ (1 << currentCity);
        currentCity = prevCity;
    }

    pathIndices.prepend(0);
    pathIndices.append(0);

    for (int idx : pathIndices) {
        result.path.append(cities[idx]);
    }

    result.length = minDist;
    result.timeMs = timer.elapsed();

    qDebug() << "DP算法完成，耗时:" << result.timeMs << "ms";
    return result;
}

// ==================== ACOSolver ====================
ACOSolver::ACOSolver(int antCount, int maxIterations)
    : m_antCount(antCount), m_maxIterations(maxIterations) {}

TSPResult ACOSolver::solve(const CityGraph& graph) {
    TSPResult result;
    result.algorithmName = name();

    if (graph.cityCount() <= 1) {
        result.path = graph.cities();
        return result;
    }

    QElapsedTimer timer;
    timer.start();

    const auto& cities = graph.cities();
    const auto& distMatrix = graph.distanceMatrix();
    int n = cities.size();

    std::srand(std::time(nullptr));

    // 初始化信息素矩阵
    QVector<QVector<double>> pheromone(n, QVector<double>(n, 1.0));

    // 初始化启发信息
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

    for (int iter = 0; iter < m_maxIterations; iter++) {
        QVector<QVector<CityInfo>> antPaths(m_antCount);
        QVector<double> antLengths(m_antCount, 0.0);

        for (int ant = 0; ant < m_antCount; ant++) {
            QVector<bool> visited(n, false);
            QVector<int> path;

            int current = std::rand() % n;
            path.append(current);
            visited[current] = true;

            while (path.size() < n) {
                QVector<double> probabilities(n, 0.0);
                double sum = 0.0;

                for (int next = 0; next < n; next++) {
                    if (!visited[next]) {
                        double tau = std::pow(pheromone[current][next], m_alpha);
                        double eta = std::pow(heuristic[current][next], m_beta);
                        probabilities[next] = tau * eta;
                        sum += probabilities[next];
                    }
                }

                double r = (double)std::rand() / RAND_MAX * sum;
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

            antLengths[ant] += distMatrix[path.last()][path.first()];

            for (int idx : path) {
                antPaths[ant].append(cities[idx]);
            }
            antPaths[ant].append(cities[path.first()]);
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                pheromone[i][j] *= (1.0 - m_evaporation);
            }
        }

        for (int ant = 0; ant < m_antCount; ant++) {
            double delta = m_Q / antLengths[ant];
            QVector<int> pathIndices;
            for (const auto& city : antPaths[ant]) {
                pathIndices.append(city.id - 1);
            }

            for (int i = 0; i < pathIndices.size() - 1; i++) {
                int from = pathIndices[i];
                int to = pathIndices[i + 1];
                pheromone[from][to] += delta;
                pheromone[to][from] += delta;
            }
        }

        for (int ant = 0; ant < m_antCount; ant++) {
            if (antLengths[ant] < bestLength) {
                bestLength = antLengths[ant];
                bestPath = antPaths[ant];
            }
        }
    }

    result.path = bestPath;
    result.length = bestLength;
    result.timeMs = timer.elapsed();

    qDebug() << "ACO算法完成，耗时:" << result.timeMs << "ms";
    return result;
}

// ==================== ChristofidesSolver ====================
ChristofidesSolver::ChristofidesSolver() {}

TSPResult ChristofidesSolver::solve(const CityGraph& graph) {
    TSPResult result;
    result.algorithmName = name();

    if (graph.cityCount() <= 1) {
        result.path = graph.cities();
        return result;
    }

    QElapsedTimer timer;
    timer.start();

    const auto& cities = graph.cities();
    const auto& distMatrix = graph.distanceMatrix();
    int n = cities.size();

    // Prim算法构建最小生成树
    QVector<bool> inTree(n, false);
    QVector<double> minDist(n, std::numeric_limits<double>::max());
    QVector<int> parent(n, -1);

    minDist[0] = 0;

    for (int i = 0; i < n - 1; i++) {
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

        for (int v = 0; v < n; v++) {
            if (!inTree[v] && distMatrix[u][v] < minDist[v]) {
                minDist[v] = distMatrix[u][v];
                parent[v] = u;
            }
        }
    }

    // 找到奇数度顶点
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

    // 贪心匹配
    QVector<bool> matched(n, false);
    QVector<QPair<int, int>> matching;

    while (true) {
        QVector<int> unmatched;
        for (int v : oddVertices) {
            if (!matched[v]) {
                unmatched.append(v);
            }
        }

        if (unmatched.isEmpty()) break;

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

    // 构建欧拉回路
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

    QVector<int> eulerCircuit;
    QVector<int> stack;
    stack.append(0);

    while (!stack.isEmpty()) {
        int v = stack.last();
        if (!adjacency[v].isEmpty()) {
            int u = adjacency[v].last();
            adjacency[v].pop_back();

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

    // 转换为哈密顿回路
    QVector<bool> visited(n, false);
    QVector<int> hamiltonianPath;

    for (int v : eulerCircuit) {
        if (!visited[v]) {
            hamiltonianPath.append(v);
            visited[v] = true;
        }
    }

    hamiltonianPath.append(hamiltonianPath.first());

    double totalLength = 0.0;
    for (int i = 0; i < hamiltonianPath.size() - 1; i++) {
        int from = hamiltonianPath[i];
        int to = hamiltonianPath[i + 1];
        totalLength += distMatrix[from][to];
    }

    for (int idx : hamiltonianPath) {
        result.path.append(cities[idx]);
    }

    result.length = totalLength;
    result.timeMs = timer.elapsed();

    qDebug() << "Christofides算法完成，耗时:" << result.timeMs << "ms";
    return result;
}

// ==================== TabuSearchSolver ====================
TabuSearchSolver::TabuSearchSolver(int maxIterations, int tabuTenure)
    : m_maxIterations(maxIterations), m_tabuTenure(tabuTenure) {}

TSPResult TabuSearchSolver::solve(const CityGraph& graph) {
    TSPResult result;
    result.algorithmName = name();

    if (graph.cityCount() <= 1) {
        result.path = graph.cities();
        return result;
    }

    QElapsedTimer timer;
    timer.start();

    const auto& cities = graph.cities();
    const auto& distMatrix = graph.distanceMatrix();
    int n = cities.size();

    std::srand(std::time(nullptr));

    // 生成初始解
    QVector<int> currentSolution(n);
    for (int i = 0; i < n; i++) {
        currentSolution[i] = i;
    }

    for (int i = n - 1; i > 0; i--) {
        int j = std::rand() % (i + 1);
        std::swap(currentSolution[i], currentSolution[j]);
    }

    auto calculateLength = [&](const QVector<int>& solution) {
        double length = 0.0;
        for (int i = 0; i < n - 1; i++) {
            length += distMatrix[solution[i]][solution[i + 1]];
        }
        length += distMatrix[solution[n - 1]][solution[0]];
        return length;
    };

    double currentLength = calculateLength(currentSolution);
    QVector<int> bestSolution = currentSolution;
    double bestLength = currentLength;

    QMap<QPair<int, int>, int> tabuList;
    int stagnationCount = 0;

    for (int iter = 0; iter < m_maxIterations; iter++) {
        double bestNeighborLength = std::numeric_limits<double>::max();
        QVector<int> bestNeighborSolution;
        QPair<int, int> bestSwap;

        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                QPair<int, int> swapKey = qMakePair(i, j);
                bool isTabu = tabuList.contains(swapKey) &&
                              (iter - tabuList[swapKey] < m_tabuTenure);

                QVector<int> neighborSolution = currentSolution;
                int left = i, right = j;
                while (left < right) {
                    std::swap(neighborSolution[left], neighborSolution[right]);
                    left++;
                    right--;
                }

                double neighborLength = calculateLength(neighborSolution);
                bool isAspiration = neighborLength < bestLength;

                if ((!isTabu || isAspiration) && neighborLength < bestNeighborLength) {
                    bestNeighborLength = neighborLength;
                    bestNeighborSolution = neighborSolution;
                    bestSwap = swapKey;
                }
            }
        }

        if (!bestNeighborSolution.isEmpty()) {
            currentSolution = bestNeighborSolution;
            currentLength = bestNeighborLength;

            tabuList[bestSwap] = iter;

            if (currentLength < bestLength) {
                bestSolution = currentSolution;
                bestLength = currentLength;
                stagnationCount = 0;
            } else {
                stagnationCount++;
            }
        }

        if (stagnationCount >= 100) {
            int perturbationSize = n / 4;
            for (int k = 0; k < perturbationSize; k++) {
                int i = std::rand() % n;
                int j = std::rand() % n;
                std::swap(currentSolution[i], currentSolution[j]);
            }
            currentLength = calculateLength(currentSolution);
            stagnationCount = 0;
        }

        if (iter % 100 == 0) {
            QList<QPair<int, int>> keys = tabuList.keys();
            for (const auto& key : keys) {
                if (iter - tabuList[key] >= m_tabuTenure * 2) {
                    tabuList.remove(key);
                }
            }
        }
    }

    bestSolution.append(bestSolution.first());

    for (int idx : bestSolution) {
        result.path.append(cities[idx]);
    }

    result.length = bestLength;
    result.timeMs = timer.elapsed();

    qDebug() << "禁忌搜索算法完成，耗时:" << result.timeMs << "ms";
    return result;
}

// ==================== SimulatedAnnealingSolver ====================
SimulatedAnnealingSolver::SimulatedAnnealingSolver(double initialTemp, double coolingRate)
    : m_initialTemperature(initialTemp), m_coolingRate(coolingRate) {}

TSPResult SimulatedAnnealingSolver::solve(const CityGraph& graph) {
    TSPResult result;
    result.algorithmName = name();

    if (graph.cityCount() <= 1) {
        result.path = graph.cities();
        return result;
    }

    QElapsedTimer timer;
    timer.start();

    const auto& cities = graph.cities();
    const auto& distMatrix = graph.distanceMatrix();
    int n = cities.size();

    std::srand(std::time(nullptr));

    // 生成初始解
    QVector<int> currentSolution(n);
    for (int i = 0; i < n; i++) {
        currentSolution[i] = i;
    }

    for (int i = n - 1; i > 0; i--) {
        int j = std::rand() % (i + 1);
        std::swap(currentSolution[i], currentSolution[j]);
    }

    auto calculateLength = [&](const QVector<int>& solution) {
        double length = 0.0;
        for (int i = 0; i < n - 1; i++) {
            length += distMatrix[solution[i]][solution[i + 1]];
        }
        length += distMatrix[solution[n - 1]][solution[0]];
        return length;
    };

    double currentLength = calculateLength(currentSolution);
    QVector<int> bestSolution = currentSolution;
    double bestLength = currentLength;

    double temperature = m_initialTemperature;
    const double finalTemperature = 1e-8;
    const int movesPerTemp = 100;
    int iteration = 0;

    while (temperature > finalTemperature) {
        for (int move = 0; move < movesPerTemp; move++) {
            QVector<int> neighborSolution = currentSolution;

            int i = std::rand() % n;
            int j = std::rand() % n;
            while (i == j) {
                j = std::rand() % n;
            }

            std::swap(neighborSolution[i], neighborSolution[j]);

            double neighborLength = calculateLength(neighborSolution);
            double delta = neighborLength - currentLength;

            if (delta < 0 || std::exp(-delta / temperature) > (double)std::rand() / RAND_MAX) {
                currentSolution = neighborSolution;
                currentLength = neighborLength;

                if (currentLength < bestLength) {
                    bestSolution = currentSolution;
                    bestLength = currentLength;
                }
            }
        }

        temperature *= m_coolingRate;
        iteration++;
    }

    bestSolution.append(bestSolution.first());

    for (int idx : bestSolution) {
        result.path.append(cities[idx]);
    }

    result.length = bestLength;
    result.timeMs = timer.elapsed();

    qDebug() << "模拟退火算法完成，耗时:" << result.timeMs << "ms";
    return result;
}

// ==================== GeneticAlgorithmSolver ====================
GeneticAlgorithmSolver::GeneticAlgorithmSolver(int populationSize, int maxGenerations)
    : m_populationSize(populationSize), m_maxGenerations(maxGenerations) {}

TSPResult GeneticAlgorithmSolver::solve(const CityGraph& graph) {
    TSPResult result;
    result.algorithmName = name();

    if (graph.cityCount() <= 1) {
        result.path = graph.cities();
        return result;
    }

    QElapsedTimer timer;
    timer.start();

    const auto& cities = graph.cities();
    const auto& distMatrix = graph.distanceMatrix();
    int n = cities.size();

    std::srand(std::time(nullptr));

    auto calculateFitness = [&](const QVector<int>& solution) {
        double length = 0.0;
        for (int i = 0; i < n - 1; i++) {
            length += distMatrix[solution[i]][solution[i + 1]];
        }
        length += distMatrix[solution[n - 1]][solution[0]];
        return 1.0 / length;
    };

    // 初始化种群
    QVector<QVector<int>> population(m_populationSize);
    QVector<double> fitness(m_populationSize);

    for (int i = 0; i < m_populationSize; i++) {
        QVector<int> individual(n);
        for (int j = 0; j < n; j++) {
            individual[j] = j;
        }

        for (int j = n - 1; j > 0; j--) {
            int k = std::rand() % (j + 1);
            std::swap(individual[j], individual[k]);
        }

        population[i] = individual;
        fitness[i] = calculateFitness(individual);
    }

    auto tournamentSelection = [&]() -> int {
        int best = std::rand() % m_populationSize;
        double bestFitness = fitness[best];

        for (int i = 1; i < m_tournamentSize; i++) {
            int candidate = std::rand() % m_populationSize;
            if (fitness[candidate] > bestFitness) {
                best = candidate;
                bestFitness = fitness[candidate];
            }
        }

        return best;
    };

    auto orderCrossover = [&](const QVector<int>& parent1, const QVector<int>& parent2) -> QVector<int> {
        QVector<int> child(n, -1);

        int start = std::rand() % n;
        int end = std::rand() % n;
        if (start > end) std::swap(start, end);

        for (int i = start; i <= end; i++) {
            child[i] = parent1[i];
        }

        int childPos = (end + 1) % n;
        for (int i = 0; i < n; i++) {
            int gene = parent2[(end + 1 + i) % n];
            bool geneExists = false;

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

    auto swapMutation = [&](QVector<int>& individual) {
        if ((double)std::rand() / RAND_MAX < m_mutationRate) {
            int i = std::rand() % n;
            int j = std::rand() % n;
            while (i == j) {
                j = std::rand() % n;
            }
            std::swap(individual[i], individual[j]);
        }
    };

    QVector<int> bestIndividual = population[0];
    double bestFitness = fitness[0];

    for (int generation = 0; generation < m_maxGenerations; generation++) {
        QVector<QVector<int>> newPopulation(m_populationSize);
        newPopulation[0] = bestIndividual;

        for (int i = 1; i < m_populationSize; i++) {
            int parent1Idx = tournamentSelection();
            int parent2Idx = tournamentSelection();

            const QVector<int>& parent1 = population[parent1Idx];
            const QVector<int>& parent2 = population[parent2Idx];

            QVector<int> child;

            if ((double)std::rand() / RAND_MAX < m_crossoverRate) {
                child = orderCrossover(parent1, parent2);
            } else {
                child = (std::rand() % 2 == 0) ? parent1 : parent2;
            }

            swapMutation(child);
            newPopulation[i] = child;
        }

        population = newPopulation;

        for (int i = 0; i < m_populationSize; i++) {
            fitness[i] = calculateFitness(population[i]);

            if (fitness[i] > bestFitness) {
                bestFitness = fitness[i];
                bestIndividual = population[i];
            }
        }
    }

    double bestLength = 1.0 / bestFitness;
    bestIndividual.append(bestIndividual.first());

    for (int idx : bestIndividual) {
        result.path.append(cities[idx]);
    }

    result.length = bestLength;
    result.timeMs = timer.elapsed();

    qDebug() << "遗传算法完成，耗时:" << result.timeMs << "ms";
    return result;
}
