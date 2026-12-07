#ifndef FIND_SHORTEST_PATH_ALGO
#define FIND_SHORTEST_PATH_ALGO

#include <climits>
#include <queue>
#include<map>
#include "Graph.hpp"

class Finder 
{
public:

    Finder() {}

    int findShortest(const Graph<int>& g, Graph<int>::Node start, Graph<int>::Node end) 
    {
        std::unordered_map<int, int> distanceLabels;
        std::priority_queue<std::pair<int, Graph<int>::Node>, std::vector<std::pair<int, Graph<int>::Node>>, std::greater<std::pair<int, Graph<int>::Node>>> queue;

        for (const auto& node : g.nodes()) {
            if (start == node) {
                distanceLabels.insert({node.getData(), 0});
            } else {
                distanceLabels.insert({node.getData(), INT_MAX});
            }
        }

        queue.push({0, start});

        while (!queue.empty()) {
            std::pair<int, Graph<int>::Node> top = queue.top();
            queue.pop();

            int d = top.first;
            const Graph<int>::Node& u = top.second;

            if (d > distanceLabels[u.getData()]) continue;
            if (u == end) return d;

            for (const auto& [n, edge] : g.neighbors(u)) {
                if (edge.direction()) continue;
                int newDist = d + edge.weight();
                if (newDist < distanceLabels[n.getData()]) {
                    distanceLabels[n.getData()] = newDist;
                    queue.push({newDist, n});
                }
            }
        }
        return -1;
    }
};
#endif
