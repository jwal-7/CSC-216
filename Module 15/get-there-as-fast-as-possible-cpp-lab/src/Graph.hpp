#ifndef GRAPH_CLASS_H
#define GRAPH_CLASS_H


template<typename T>

class Graph 
{
private:

    class Node 
    {
        private:
        T data;
        int priority;
        Node* parentNode;
        Node* leftNode;
        Node* rightNode;
        friend Graph;

        public: 
        // Intializer with no data within it
        Node(void) : data(), priority(), parentNode(), leftNode(), rightNode() {} 

        // Intializer with data and priority declaration
        Node(T startingData, int prio) : data(startingData), priority(prio), parentNode(), leftNode(), rightNode() {}

        // Returns pointer to parent node
        Node* parent(void) {
            return parentNode;
        }

        // Returns pointer to left child
        Node* left(void) {
            return leftNode;
        }

        // Returns pointer to right child
        Node* right(void) {
            return rightNode;
        }

        // Setter for data present within node
        void setData(T inputData) {
            this->data = inputData;
        }

        // Getter for data within node
        const T getData(void) {
            return this->data;
        }

        // Getter for priority, used in operator
        const int getPrio(void) const {
            return this->priority;
        }

        // Sets parent node
        void setParent(Node* p) {
            this->parentNode = p;
        }

        // Sets left child
        void setLeft(Node* l) {
            this->leftNode = l;
        }

        // Sets right child
        void setRight(Node* r) {
            this->rightNode = r;
        }

        bool isLeaf() {
            if (this->left() == nullptr && this->right() == nullptr) {
                return true;
            } else {
                return false;
            }

        }

        bool operator< (const Node &right) const {
            return this->getPrio() < right.getPrio();
        }

         bool operator> (const Node &right) const {
            return right.getPrio() < this->getPrio();
        }

    };

    class Edge 
    {
        Node* source;
        Node* dest;
        int weight;
        friend Graph;
    };

};


    

#endif
