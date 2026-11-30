#ifndef HUFFMAN_STRING_COMPRESSOR_CLASS
#define HUFFMAN_STRING_COMPRESSOR_CLASS

#include <iostream>
#include <unordered_map>
#include <queue>
#include <cctype>
#include "Node.hpp"

class HuffmanComp 
{
public:
    std::unordered_map<char,int> frequencyHashmap; // stores each symbol (key) and their associated frequency (value) intended for first passthrough
    std::priority_queue<Node<char>, std::vector<Node<char>>, std::greater<Node<char>>> queue;
    std::unordered_map<char, std::string> binaryCodeHashmap; // after being processed by the queue each symbol (key) gets their binary encoding (value) stored

    void makeFrequencyHashmap(std::string s) 
    {
        for (char c : s)
        {
            frequencyHashmap[c] += 1;
        }
    }
    
    void printUnordered(std::ostream& outs) const {
        outs << "{\n";

        for (auto it = frequencyHashmap.begin(); it != frequencyHashmap.end(); ++it) {
            outs << "    \"" << it->first << "\": "  << it->second << "\n";
        }

        outs << "}\n";
    }

    void makeQueue(std::unordered_map<char,int> hashmap) 
    {
        for (auto it = hashmap.begin(); it != hashmap.end(); ++it) {
            Node<char> n = Node(it->first, it->second);
            queue.push(n);
        }
    }

    void queueInsertion(std::priority_queue<Node<char>, std::vector<Node<char>>, std::greater<Node<char>>> &q) // builds the PQ/tree that makes the huffman tree shape
    {
        while (q.size() > 1) 
        {
            Node<char>* left = new Node<char>(q.top());
            q.pop();
            Node<char>* right = new Node<char>(q.top());
            q.pop();

            int commonParent = left->getPrio() + right->getPrio();

            Node<char> parent(static_cast<char>(commonParent),commonParent);
            parent.setLeft(left);
            parent.setRight(right);

            q.push(parent);
        }
    }

    void assignEncodings() {
        Node<char> root = queue.top();
        assign(&root, "");
    }

    void assign(Node<char> *n, std::string currentEncoding) // recursively goes through root's chldren and assigns 
    {
        if (n == nullptr) { // safety null check
            return;
        }

        if (n->isLeaf()) {
            binaryCodeHashmap.insert({n->getData(),currentEncoding});
            return;
        }

        assign(n->left(), currentEncoding + "0");
        assign(n->right(), currentEncoding + "1");
    }

public:

    HuffmanComp() {}

    std::string compress(std::string s) 
    {
        makeFrequencyHashmap(s);
        makeQueue(frequencyHashmap);
        queueInsertion(queue);
        assignEncodings();
        std::string result = "";
        for (char c : s) {
            if (binaryCodeHashmap.contains(c)) {
                result += binaryCodeHashmap.at(c);
            }
        }
        return result;      
    }

    std::string decompress(std::string s) 
    {
        std::string output = "";
        Node<char> root = queue.top();
        Node<char> current = root;
        for (char c : s) {
            if (c == '0') {
                current = *current.left();
            } else {
                current = *current.right();
            }
            if (current.isLeaf()) {
                output += current.getData();
                current = root;
            }
        }
        return output;
    }

};

#endif
