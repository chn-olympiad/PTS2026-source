#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("perm.in", "w", stdout);
    int c = 0, T = 10;
    printf("%d %d\n", c, T);
    srand(random_device{}());
    mt19937 rnd(random_device{}());
    while(T--) {
        // int n = rand() % 99 + 2;
        int n = 100;
        printf("%d\n", n);
        vector<int> p(n);
        for(int i = 0; i < n; i++) p[i] = i;
        shuffle(p.begin(), p.end(), rnd);
        for(int x : p) printf("%d ", x);puts("");
    }
    return 0;
}