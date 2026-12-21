#pragma once
#include <vector>
#include <iostream>

// Triangular binomial tree: line n contains n+1 nodes
// This is a template: T is the storage type
template <typename T>
class BinaryTree
{
private:
    int _depth = 0;
    std::vector<std::vector<T>> _tree;

public:
    // Sets N and resizes: N+1 rows; row n has n+1 cells
    void setDepth(int depth)
    {
        _depth = depth;
        _tree.resize(_depth + 1);
        for (int n = 0; n <= _depth; n++)
            _tree[n].resize(n + 1);
    }

    void setNode(int n, int i, T value)
    {
        _tree[n][i] = value;
    }

    T getNode(int n, int i)
    {
        return _tree[n][i];
    }

    // Simple display: one line per time step
    void display()
    {
        for (int n = 0; n <= _depth; n++)
        {
            for (int i = 0; i <= n; i++)
                std::cout << _tree[n][i] << " ";
            std::cout << std::endl;
        }
    }
};
