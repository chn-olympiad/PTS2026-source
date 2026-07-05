#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

const int N = 505;

int g[N][N], du[N], tid;
struct Node {
    vector<int> v;
};
vector<pair<int, int> > ed;
vector<Node> vec;
mt19937 ci(time(0));

void Flip(pair<int, int> x) {
    pair<int, int> y = x;
    swap(y.first, y.second);
    for (int i = 0; i < ed.size(); i++) {
        if (x == ed[i] || y == ed[i]) {
            ed.erase(ed.begin() + i);
            return;
        }
    }
    ed.push_back(x);
}

void init(int c, int t) {
    tid = c;
    return;
}

void work1(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    vec.clear();
    ed.clear();
    memset(g, 0, sizeof(g));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            g[i][j] = 0;
        }
    }
    for (int i = 0; i < m; i++) {
        g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (!g[i][j]) {
                ed.push_back({i, j});
            }
        }
    }
    while (1) {
        int flag = 0;
        for (int i = 1; i <= n; i++) du[i] = 0;
        for (auto x : ed) {
            du[x.first]++;
            du[x.second]++;
            // printf("%d %d\n", x.first, x.second);
        }
        // printf("~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        for (int i = 1; i <= n; i++) {
            if (du[i] >= 2) flag = i;
        }
        if (!flag) break;
        pair<int, int> X, Y;
        X.first = -1;
        for (auto x : ed) {
            if (x.first == flag || x.second == flag) {
                if (X.first == -1) X = x;
                else {Y = x; break;}
            }
        }
        // printf("WW: %d\n", flag), fflush(stdout);
        assert(X.first != -1);
        Node now;
        int A = X.first == flag ? X.second : X.first, B = Y.first == flag ? Y.second : Y.first;
        // printf("!!: %d %d %d\n", A, B, flag);
        Flip({A, B}), Flip({B, flag}), Flip({A, flag});
        assert(A != -1), assert(B != -1);
        now.v.push_back(A);
        now.v.push_back(B);
        now.v.push_back(flag);
        vec.push_back(now);
    }
    int ans = n * (n - 1) / 2 - ed.size();
    report(ans);
    for (auto &x : vec) {
        invert(x.v);
        // for (int y : x.v) {
        //     printf("%d ", y);
        // }
        // printf("\n");
    }
}

vector<int> tmp;
int flag, ans;
bool vis[N];

void check() {
    // for (int i = 1; i <= 4; i++) {
    //     for (int j = i + 1; j <= 4; j++) {
    //         printf("!**: %d %d: %d\n", i, j, g[i][j]);
    //     }
    // }
    // for (int p : tmp) {
    //     printf("%d ", p);
    // }
    // printf("!!\n");
    int c1 = 0, c2 = 0;
    for (int i = 0; i < tmp.size(); i++) {
        for (int j = i + 1; j < tmp.size(); j++) {
            int x = tmp[i], y = tmp[j];
            if (!g[x][y]) c1++;
            else c2++;
        }
    }
    // printf("over sir: %d %d\n", c1, c2);
    if (c1 >= c2) {
        flag = 1;
        Node now;
        now.v = tmp;
        vec.push_back(now);
        for (int i = 0; i < tmp.size(); i++) {
            for (int j = i + 1; j < tmp.size(); j++) {
                int x = tmp[i], y = tmp[j];
                g[x][y] ^= 1;
            }
        }
        ans += c1 - c2;
    }
}

int A[N], B[N];

void dfs(int u, int lst, int n, int k) {
    if (u == k + 1) {
        check();
        return;
    }
    // int mid = ci() % (n - lst) + lst;
    // for (int i = lst + 1; i <= n; i++) {
    //     A[i] = i;
    //     B[i] = ci();
    // }
    // sort(A + lst + 1, A + 1 + n, [](int x, int y) {
    //     return B[x] < B[y];
    // });
    for (int i = lst + 1; i <= n; i++) {
        tmp.push_back(i);
        dfs(u + 1, i, n, k);
        tmp.pop_back();
    }
}

void work2(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    flag = 1;
    vec.clear();
    for (int i = 1; i <= n; i++) {
        vis[i] = 0;
        for (int j = 1; j <= n; j++) {
            g[i][j] = 0;
        }
    }
    ans = u.size();
    for (int i = 0; i < u.size(); i++) {
        g[u[i]][v[i]] = 1;
    }
    int cnt = 0;
    while (flag) {
        flag = 0;
        int tans = ans;
        dfs(1, 0, n, k);
        if (ans == tans) cnt++;
        else cnt = 0;
        if (cnt >= 10) break;
    }

    report(ans);
    
    for (auto &x : vec) {
        invert(x.v);
        // for (int y : x.v) {
        //     printf("%d ", y);
        // }
        // printf("\n");
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (5 <= tid && tid <= 7) work1(n, m, k, p, u, v);
    else work2(n, m, k, p, u, v);
}
