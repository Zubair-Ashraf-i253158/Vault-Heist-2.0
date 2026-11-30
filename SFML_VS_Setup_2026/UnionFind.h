#pragma once

class UnionFind {
private:
    static const int MAX_N = 50;
    int parent[MAX_N];
    int rankArr[MAX_N];
    int n;

public:
    UnionFind(int count = MAX_N) {
        init(count);
    }

    void init(int count) {
        if (count > MAX_N) count = MAX_N;
        if (count < 0) count = 0;
        n = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rankArr[i] = 0;
        }
    }

    int find(int x) {
        if (x < 0 || x >= n) return -1;
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);
        if (rootA == -1 || rootB == -1 || rootA == rootB) {
            return false;
        }

        if (rankArr[rootA] < rankArr[rootB]) {
            parent[rootA] = rootB;
        }
        else if (rankArr[rootA] > rankArr[rootB]) {
            parent[rootB] = rootA;
        }
        else {
            parent[rootB] = rootA;
            rankArr[rootA]++;
        }
        return true;
    }
};