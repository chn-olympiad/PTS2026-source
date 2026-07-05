#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

constexpr int MAXN = 505;
void report(int c);
void invert(vector<int> s);

int G[MAXN][MAXN];
int Case;

void init(int c, int t) {
    Case = c;
}

void starmapsub5(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) G[i][j] = 0;
    for (int i = 0; i < m; i++) G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int t = n - 1;
        int cnt = 0;
        for (int j = 1; j <= n; j++) if (G[i][j]) cnt++;
        if ((cnt & 1) != (t & 1)) t--;
        ans += t;
    }
    report(ans / 2);
    for (int i = 1; i <= n; i++) {
        int t = n - 1;
        int cnt = 0;
        for (int j = 1; j <= n; j++) if (G[i][j]) cnt++;
        if ((cnt & 1) != (t & 1)) t--;
        int last = -1;
        for (int j = 1; j <= n; j++) if (i != j) {
            if (!G[i][j]) {
                if (last != -1) {
                    invert({last, j, i});
                    G[last][i] ^= 1;
                    G[last][j] ^= 1;
                    G[i][j] ^= 1;
                    G[i][last] ^= 1;
                    G[j][i] ^= 1;
                    G[j][last] ^= 1;
                    last = -1;
                } else {
                    last = j;
                }
            }
        }
    }
}

void starmapidk(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) G[i][j] = 0;
    for (int i = 0; i < m; i++) G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int t = n - 1;
        int cnt = 0;
        for (int j = 1; j <= n; j++) if (G[i][j]) cnt++;
        while (cnt % (k - 1) != t % (k - 1) && (cnt % (k - 1) + t % (k - 1)) % (k - 1) != 0) t--;
        ans += t;
    }
    report(ans / 2);
}

map<vector<vector<int>>, int> from;

vector<vector<int>> start;
vector<vector<int>> ans;
int ans_count;

void bfs(int n, int k, int p) {
    ans_count = -1;
    queue<pair<int, vector<vector<int>>>> q;
    q.push(make_pair(0, start));
    from[start] = {};
    while (!q.empty()) {
        auto [step, cur] = q.front();
        // cerr << step << endl;
        if (step > p) break;
        q.pop();
        int cnt = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            if (cur[i][j]) cnt++;
        }
        if (cnt > ans_count) {
            ans_count = cnt;
            ans = cur;
        }
        // cerr << step << endl;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (__builtin_popcount(mask) != k) continue;
            vector<vector<int>> nxt = cur;
            for (int i = 0; i < n; i++) if (mask >> i & 1) {
                for (int j = 0; j < n; j++) if (i != j && (mask >> j & 1)) {
                    nxt[i][j] ^= 1;
                }
            }
            if (from.count(nxt)) continue;
            q.push(make_pair(step + 1, nxt));
            from[nxt] = mask;
        }
    }
}

// bool dfs(vector<vector<int>> G, int p) {
//     if (st.find(G) != st.end()) return false;
//     for (int mask = 0; i) {

//     }
// }

void starmapbrute(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    start.clear();
    start.resize(n, vector<int>(n, 0));
    for (int i = 0; i < m; i++) {
        start[u[i] - 1][v[i] - 1] = start[v[i] - 1][u[i] - 1] = true;
    }
    from.clear();
    bfs(n, k, p);
    // cerr << "Alive" << endl;
    vector<vector<int>> cur = ans;
    vector<vector<int>> res;
    while (ans != start) {
        int mask = from[ans];
        for (int i = 0; i < n; i++) if (mask >> i & 1) {
            for (int j = 0; j < n; j++) if (i != j && (mask >> j & 1)) {
                ans[i][j] ^= 1;
            }
        }
        vector<int> cur;
        for (int i = 0; i < n; i++) if (mask >> i & 1) {
            cur.emplace_back(i + 1);
        }
        res.emplace_back(cur);
    }
    reverse(res.begin(), res.end());
    report(ans_count);
    for (auto v : res) invert(v);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    if (5 <= Case && Case <= 7) starmapsub5(n, m, k, p, u, v);
    else if (Case <= 4) starmapbrute(n, m, k, p, u, v);
    else starmapidk(n, m, k, p, u, v);
}