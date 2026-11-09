#include <vector>
#include <iostream>
#include <algorithm>
#include <stdint.h>

// using class from module 8 lab as base

#ifndef AVL_CLASS_LIBRARY
#define AVL_CLASS_LIBRARY

class AVL {
    
    private:
    
    std::vector<int> data;
    int size{0};
    size_t tail{0};

    // calcualtes balance facto
    int bf(size_t node) 
    {
        return height(left(node)) - height(right(node));
    }

    void rebalance_tree(size_t node)
    {
        if (!exists(node)) return;

        int b = bf(node);

        if (b >= 2) {
            if (bf(left(node)) < 0) {
                left_rotation(left(node));
            }
            right_rotation(node);
        } else if (b <= -2) {
            if (bf(right(node)) > 0) {
                right_rotation(right(node));
            }
            left_rotation(node);
        }
    }

    void right_rotation(size_t node) {
        size_t first = right(node);
        size_t second = left(node);

        int temp = value_at(node);
        move_subtree(first, right(first));
        if (first >= data.size()) data.resize(first + 1, INT32_MIN);
        data[first] = temp;
        move_subtree(right(second), left(first));
        move_subtree(second, node);

        while (!data.empty() && data.back() == INT32_MIN) {
            data.pop_back();
        }
    }

    void left_rotation(size_t node) {
        size_t first = left(node);
        size_t second = right(node);

        int temp = value_at(node);
        move_subtree(first, left(first));
        if (first >= data.size()) data.resize(first + 1, INT32_MIN);
        data[first] = temp;
        move_subtree(left(second), right(first));
        move_subtree(second, node);

        while (!data.empty() && data.back() == INT32_MIN) {
            data.pop_back();
        }
    }

    bool exists(size_t node) {
        return node < data.size() && data[node] != INT32_MIN;
    }

    void move_subtree(size_t start_pos, size_t end_pos) // moves subtrees without directly swapping elements
    {
        if (!exists(start_pos)) {
            return;
        }
        
        if (end_pos >= get_vec_length()) {
            data.resize(end_pos + 1, INT32_MIN);
        }

        int value = value_at(start_pos);

        if (end_pos > start_pos) 
        { // moving down in tree
            if (end_pos == right(start_pos)) 
            {
                if (exists(right(start_pos))) 
                    move_subtree(right(start_pos), right(end_pos)); // move through right tree
                if (exists(left(start_pos)))
                    move_subtree(left(start_pos), left(end_pos)); // move through left tree
                data[start_pos] = INT32_MIN;
                data[end_pos] = value;
            } else 
            {
                if (exists(left(start_pos))) 
                    move_subtree(left(start_pos), left(end_pos));
                if (exists(right(start_pos))) 
                    move_subtree(right(start_pos), right(end_pos));
                data[start_pos] = INT32_MIN;
                data[end_pos] = value;
            }
        } else 
        { // moving up or sideways in tree
            data[start_pos] = INT32_MIN;
            data[end_pos] = value;
            
            if (exists(left(start_pos))) 
                move_subtree(left(start_pos), left(end_pos));
            if (exists(right(start_pos))) 
                move_subtree(right(start_pos), right(end_pos)); 
        } 
    }

    public:

    AVL(void) : data(), size(), tail()  {}

    int get_size() const { return size; }

    int get_vec_length() const { return data.size(); }

    bool is_empty() const { return size == 0; }

    void insert(size_t node, int elem) {
        if (!exists(node)) { // base case: node that does not exist (at vector bound) or is marked as null
            if (node >= data.size()) {
                data.resize(node + 1, INT32_MIN); // leaves room for elem to be inserted / + 1 offset cuz of 0 index
            }
            data[node] = elem;
            //if (elem != INT32_MIN) 
            size++;
            rebalance_tree(node);
            return;
        }
        else {
            if (value_at(node) > elem) {
                insert(left(node), elem);
                rebalance_tree(node);
            } else {
                insert(right(node), elem);
                rebalance_tree(node);
            }
        }
    }

    void insert(int elem) {
        insert(root(), elem);
    }

    void remove(int elem)
    {
        remove(root(), elem);
        while (!data.empty() && data.back() == INT32_MIN) {
            data.pop_back();
        }
    }

private: 
    void remove(size_t node, int elem) 
    {
        if (!exists(node)) { // node doesn't exist
            return;
        }

        else if (value_at(node) > elem) { // going down left subtree
            remove(left(node), elem);
        } 
        else if (value_at(node) < elem) { // going down right subtree
            remove(right(node), elem);
        }

        else {
            if (!exists(left(node)) && !exists(right(node))) { // if node is leaf
                data[node] = INT32_MIN; // simply remove
                size--;
            }

            // only right child
            else if (!exists(left(node))) {
                move_subtree(right(node), node);
                size--;
            }
            // only left child
            else if (!exists(right(node))) {
                move_subtree(left(node), node);
                size--;
            }

            else { // 2 subtrees
                // replacement by successor (leftmost element of right subtree)
                size_t temp = leftmost_elem(right(node));
                data[node] = data[temp];
                remove(right(node), value_at(temp));
            }
        }
        rebalance_tree(node);
    }

    size_t leftmost_elem(size_t node) // returns position of the smallest element of a subtree
    {
        size_t pos;
        while (exists(left(node))) {
            pos = left(node);
        }
        return pos;
    }
public:     
    

    int height(size_t parent) 
    {
        if (!exists(parent)) {
            return -1;
        }
        return 1 + std::max(static_cast<int>(height(left(parent))), static_cast<int>(height(right(parent))));
    }

    void swap(size_t i, size_t j) // swapping second onto first position and vice versa
    {
        int temp = data[i];
        data[i] = data[j];
        data[j] = temp; 
    }

    size_t left(size_t parent) // read as left of parent 
    {
        return (2 * parent) + 1;
    }

    bool has_left(size_t parent) 
    {
        return (static_cast<int>(left(parent)) < get_vec_length() && value_at(left(parent)) != INT32_MIN); 
    }

    size_t right(size_t parent) // read as right of parent 
    {
        return (2 * parent) + 2;
    }

    size_t has_right(size_t parent) 
    {
        return (static_cast<int>(right(parent)) < get_vec_length() && value_at(right(parent)) != INT32_MIN);
    }

    size_t parent(size_t child) 
    {
        return (child - 1) / 2;
    }

    bool has_child(size_t parent) 
    {
        return has_left(parent) || has_right(parent);
    }

    void add_to_end(int input) 
    {
        data.push_back(input);
        size++;
        tail = data.size() - 1;
    }
    
    int end_value() 
    {
        return data.back();
    }

    size_t end() 
    {
        return tail;
    }

    int root_value() 
    {
        return data.front();
    }

    size_t root() 
    {
        return 0; // root is always going to be the 0th index of the array
    }

    int value_at(size_t i) 
    {
        return data[i];
    }

    void seralize(std::ostream& outs) const {
        for (int i = 0; i < data.size() - 1; i++) {
            if (data[i] ==  INT32_MIN) {
                outs << "X" << ", ";
            } else {
                outs << data[i] << ", ";
            }
        }
       if (data[data.size() - 1] ==  INT32_MIN) {
                outs << "X";
            } else {
                outs << data[data.size() - 1];
        }
    }

};

#endif
