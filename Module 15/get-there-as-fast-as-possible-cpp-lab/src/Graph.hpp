#ifndef GRAPH_CLASS_H
#define GRAPH_CLASS_H

#include <unordered_map>
#include <list>

template<typename T>

class Graph 
{
public:
    // ---------------- Nested classes -------------------------------
    class Node 
    {
        private:
        T data;
        friend Graph;

        public: 
        // Intializer with no data within it
        Node(void) : data() {} 

        // Intializer with data and priority declaration
        Node(T startingData) : data(startingData) {}

        Node(const Node& n) : data{n.getData()} {}
       
        // Setter for data present within node
        void setData(T inputData) {
            this->data = inputData;
        }

        // Getter for data within node
        const T getData(void) const {
            return this->data;
        }

        bool operator== (const Node& other) const {
            return this->data == other.getData();
        }
        
        bool operator< (const Node &right) const {
            return this->data < right.getData();
        }

        bool operator> (const Node &right) const {
            return right.getData() < this->data;
        }
        
    };

    struct NodeHash // struct needed to actually be able to store nodes in hashmap
    {
        public:
        size_t operator() (const Node& n) const 
        {
            return std::hash<T>{}(n.getData());
        }
    };

    class Edge 
    {
        Node source;
        Node dest;
        int wt; // weight
        bool IncomingOrOutgoing; // For use with directed graphs T = Incoming, F = Outgoing, Undirected graphs are all assumed outgoing (F)
        friend Graph;
        
        public:
        Edge(Node s, Node d, int w = 1, bool dist = 0) : source{s}, dest{d}, wt{w}, IncomingOrOutgoing{dist} {}
        Edge(const Edge& e) : source{e.source}, dest{e.dest}, wt{e.wt}, IncomingOrOutgoing{e.IncomingOrOutgoing} {}
        int weight() const { return this->wt; }
        bool direction() const { return this->IncomingOrOutgoing; } // T = Incoming, F = Outgoing 
        bool operator==(const Edge& other) const { return this->source == other.source && this->dest == other.dest && this->wt == other.wt && this->IncomingOrOutgoing == other.IncomingOrOutgoing;}
    };

    // ---------------- End of nested classes -------------------------------

    // using adjacency map based structure

private:

    std::unordered_map<Node, std::unordered_map<Node, Edge, NodeHash>, NodeHash> adjmap; // map with node and a submap of nodes and edges both using the NodeHash struct as the hasher
    bool directed;

public:

    Graph(bool is_directed = 0) : directed(is_directed) {}

    bool isDirected() { return directed; }

    int numNodes() { return adjmap.size(); } // returns total number of nodes in graph

    int numEdges() // returns total number of edges in graph
    {
        int result = 0;
        for (auto it = adjmap.begin(); it != adjmap.end(); ++it) {
            int sizeOfSubMap = it->second.size();
            result += sizeOfSubMap;
        }
        return result;
    } 

    std::list<Node> nodes() const // returns list of nodes in graph
    {
        std::list<Node> result;
        for (auto it = adjmap.begin(); it != adjmap.end(); ++it) {
            Node temp = it->first;
            result.push_back(temp);
        }
        return result;
    } 

    std::list<Edge> edges() const // returns list of edges in graph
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
        return (adjmap.find(u)->second.contains(v));  // if edge exists at node and it's outgoing to node
    }

    Edge getEdge(Node u, Node v) 
    {
        if (hasEdge(u,v)) {
            return adjmap.find(u)->second.at(v);
        } else {
            return Edge{u, v, -1, false};
        }
    }

    const std::unordered_map<Node, Edge, NodeHash>& neighbors(const Node& n) const 
    {
    return adjmap.at(n);
    }

    int degree(Node n) { return adjmap.find(n)->second.size(); } // num of edges given node connects to

    Node insertNode(T elem) 
    {
        adjmap.insert( {Node(elem), std::unordered_map<Node, Edge, NodeHash>()} );
        return Node(elem);
    }

    void erase(Node& n) // erases node and edges from the map
    {
        auto it = adjmap.find(n);
        if (it == adjmap.end()) return; // make sure node exists

        for (auto neighbor : it->second) { // delete all edges in other nodes that reference node
            if (!(neighbor.first == n)) { // and make don't delete any self copies
                adjmap.at(neighbor.first).erase(n);
            } 
        }

        adjmap.erase(it); // delete
    }

    Edge insertEdge(Node u, Node v, int weight, bool d) // T = incoming, F = outgoing
    {   
        if (isDirected()) {
            adjmap.find(u)->second.insert( {v, Edge(u, v, weight, d)} ); // inserts edge going one way from the source node
            adjmap.find(v)->second.insert( {u, Edge(v, u, weight, !d)} ); // and then inserts the other way at the other node
        } else if (!isDirected()) {
            adjmap.find(u)->second.insert({ v, Edge(u, v, weight, d)} ); // inserts both nodes
            adjmap.find(v)->second.insert( {u, Edge(v, u, weight, d)} ); // in a symmetric manner
        }
        return Edge(u, v, weight, d);
    }

    void erase(Edge& e) // go the submap entry for both the source node and destination node and delete the entry connecting the source node to its desintation and vice versa
    {
        if (adjmap.find(e.source) == adjmap.end()) return;
        adjmap.find(e.source)->second.erase(e.dest);
        if (adjmap.find(e.dest) == adjmap.end()) return;
        adjmap.find(e.dest)->second.erase(e.source);
    }  

};
#endif
