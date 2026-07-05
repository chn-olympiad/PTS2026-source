#include <bits/stdc++.h>
using namespace std;
mt19937 rnd(random_device{}());
int main() {
    freopen("starmap.in", "w", stdout);
    int c = 0, T = 10;
    srand(random_device{}());
    printf("%d %d\n", c, T);
    while(T--) {
        int n = rand() % 496 + 5;
        vector<pair<int, int>> edges;
        uniform_int_distribution<int> rd(3, 3);
        for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) edges.emplace_back(i, j);
        int m = rand() % edges.size(), k = rd(rnd), p = n * (n - 1) / 2;
        shuffle(edges.begin(), edges.end(), rnd);
        printf("%d %d %d %d\n", n, m, k, p);
        for(int i = 0; i < m; i++) {
            printf("%d %d\n", edges[i].first, edges[i].second);
        }
    }
    return 0;
}