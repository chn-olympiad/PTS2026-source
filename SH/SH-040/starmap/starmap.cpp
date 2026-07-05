#include "starmap.h"
#include<unordered_set>

void init(int c, int t) {
    return;
}

int a[505][505];
std::unordered_set<int> nope[505];
struct node{
    int a, b, c;
};
std::vector<node> vec;

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            a[i][j] = 0;
        }
    }
    for (int i = 0; i < m; ++i) {
        a[u[i]][v[i]] = 1, a[v[i]][u[i]] = 1;
    }
    report(n*(n-1)/2); return;
}
