#ifndef GRAPH_CLASS_H
#define GRAPH_CLASS_H

#include <map>
#include <list>

template<typename T>

class Graph 
{
private:
    // ---------------- Nested classes -------------------------------
    class Node 
    {
        private:
        T data;
        friend Graph;

        public: 
        // Intializer with no data within it
        Node(void) : data(), priority(), parentNode(), leftNode(), rightNode() {} 

        // Intializer with data and priority declaration
        Node(T startingData, int prio) : data(startingData), priority(prio), parentNode(), leftNode(), rightNode() {}
       
        // Setter for data present within node
        void setData(T inputData) {
            this->data = inputData;
        }

        // Getter for data within node
        const T getData(void) {
            return this->data;
        }

        bool operator== (const Node other) const {
            this.data == other.getData();
        }
    };

    class Edge 
    {
        Node* source;
        Node* dest;
        int weight;
        bool IncomingOrOutgoing; // For use with directed graphs T = Incoming, F = Outgoing, Undirected graphs are all assumed outgoing (F)
        friend Graph;
        
        public:
        Edge(Node s, Node d, int w = 1, bool d = 0) : source{&s}, dest{&d}, weight{w}, IncomingOrOutgoing(d) {}
        Edge(const Edge e) : source{e.source}, dest(e.dest), weight(e.weight), IncomingOrOutgoing{e.IncomingOrOutgoing} {}
        int weight() { return edge->weight; }
        bool direction() { return edge->IncomingOrOutgoing; } // T = Incoming, F = Outgoing 
    };

    // ---------------- End of nested classes -------------------------------

    // using adjacency map based structure

    std::unordered_map<Node, std::unordered_map<Node, Edge>> adjmap;
    bool directed;

public:

    Graph(bool is_directed) : directed(is_directed) {}

    bool isDirected() { return directed };

    int numNodes() { return adjmap.size(); } // returns total number of nodes in graph

    int numEdges() // returns total number of edges in graph
    {
        int result;
        for (auto it = adjmap.begin(); it != adjmap.end(); ++it) {
            int sizeOfSubMap = it->second.size();
            result += sizeOfSubMap;
        }
        return result;
    } 

    std::list<Node> nodes() // returns list of nodes in graph
    {
        std::list<Node> result;
        for (auto it = adjmap.begin(); it != adjmap.end(); ++it) {
            Node temp = it->first;
            result.push_back(temp);
        }
        return result;
    } 

    std::list<Edge> edges() // returns list of edges in graph
    {
        std::list<Edge> result;
        for (auto it = adjmap.begin(); it != adjmap.end(); ++it) {
            Edge temp = it->second;
            result.push_back(temp);
        }
        return result;
    } 

    bool hasEdge(Node u, Node v) 
    {
        if (adjmap.at(u)->first == v && adjmap.at(u)->second.direction == false ) { // if edge exists at node and it's outgoing to node
            return true;
        } else {
            return false;
        }
    }

    Edge getEdge(Node u, Node v) 
    {
        if (hasEdge(u,v,)) {
            return Edge(u.submap().);
        }
    }

    int degree(Node n) { return n.supmasize(); } // num of edges given node connects to

    void insertNode(T elem) 
    {
        adjmap.insert({Node(elem), });
    }

    void erase(Node n) // erases node and edges from the map
    {
        for (auto it = n.submap(n).begin(); it != n.submap(n).end(); ++it) 
        {
            n.submap(n).erase(it);
        }
        auto it = adjmap.find(n);
        adjmap.erase(it);
    }

    void insertEdge(Node u, Node v, int weight, bool d) // T = incoming, F = outgoing
    {
        n.submap().insert({v, Edge(u, v , weight)});
    }

    void erase(Edge e) 
    {
        
    }

};
#endif
