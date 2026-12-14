#pragma once
#include <unordered_map>
#include <utility>
#include <vector>
#include <queue>
#include <iostream>
#include "Pipe.h"
#include "Station.h"
#include "Validation.h"

using Connections = std::unordered_map<int, std::pair<int, int>>;

inline bool validDiameter(int d)
{
    return d == 500 || d == 700 || d == 1000 || d == 1400;
}

inline void outputConnections(const Connections& connections)
{
    std::cout << "Network:\n";
    for (const auto& item : connections)
        std::cout << item.first << ": " << item.second.first
                  << " -> " << item.second.second << '\n';
}

inline int findFreePipeByDiameter(
    const std::unordered_map<int, Pipe>& pipes,
    const Connections& connections, int diameter)
{
    for (const auto& item : pipes)
        if (connections.count(item.first) == 0 &&
            item.second.getDiameter() == diameter &&
            item.second.getstatus())
            return item.first;
    return 0;
}

inline void connectStations(std::unordered_map<int, Pipe>& pipes,
    const std::unordered_map<int, Station>& css,
    Connections& connections)
{
    if (css.size() < 2) {
        std::cout << "At least two stations are required.\n";
        return;
    }
    std::cout << "Input station ID: ";
    int from = proverka<int>(1, 999999);
    std::cout << "Output station ID: ";
    int to = proverka<int>(1, 999999);
    if (!css.count(from) || !css.count(to) || from == to) {
        std::cout << "Invalid station IDs.\n";
        return;
    }
    int diameter;
    do {
        std::cout << "Diameter (500, 700, 1000, 1400): ";
        diameter = proverka<int>(500, 1400);
    } while (!validDiameter(diameter));

    int id = findFreePipeByDiameter(pipes, connections, diameter);
    if (id == 0) {
        std::cout << "No free working pipe. Creating one.\n";
        Pipe p;
        p.inputForConnection(diameter);
        id = p.getID();
        if (!pipes.emplace(id, p).second) {
            std::cout << "Duplicate pipe ID.\n";
            return;
        }
    }
    connections.emplace(id, std::make_pair(from, to));
    std::cout << from << " -> " << to << " (pipe " << id << ")\n";
    std::cerr << "10+ " << id << ' ' << from << ' ' << to << '\n';
}

inline void disconnectPipe(Connections& connections)
{
    outputConnections(connections);
    std::cout << "Pipe ID: ";
    int id = proverka<int>(1, 999999);
    bool removed = connections.erase(id) != 0;
    std::cout << (removed ? "Disconnected.\n" : "Connection not found.\n");
    std::cerr << "11" << (removed ? '+' : '-') << '\n';
}

inline void cleanConnections(Connections& connections,
    const std::unordered_map<int, Pipe>& pipes,
    const std::unordered_map<int, Station>& css)
{
    for (auto it = connections.begin(); it != connections.end();) {
        if (!pipes.count(it->first) ||
            !css.count(it->second.first) ||
            !css.count(it->second.second))
            it = connections.erase(it);
        else
            ++it;
    }
}

inline void topologicalSort(const Connections& connections)
{
    if (connections.empty()) {
        std::cout << "Network is empty.\n";
        return;
    }
    std::unordered_map<int, int> degree;
    std::unordered_map<int, std::vector<int>> adjacent;
    for (const auto& item : connections) {
        int from = item.second.first;
        int to = item.second.second;
        degree[from] += 0;
        ++degree[to];
        adjacent[from].push_back(to);
    }
    std::queue<int> ready;
    for (const auto& item : degree)
        if (item.second == 0)
            ready.push(item.first);

    std::vector<int> order;
    while (!ready.empty()) {
        int current = ready.front();
        ready.pop();
        order.push_back(current);
        for (int next : adjacent[current]) {
            --degree[next];
            if (degree[next] == 0)
                ready.push(next);
        }
    }
    if (order.size() != degree.size()) {
        std::cout << "Cycle detected. Sorting impossible.\n";
        std::cerr << "12-\n";
        return;
    }
    for (int id : order)
        std::cout << id << ' ';
    std::cout << '\n';
    std::cerr << "12+\n";
}
