#include <bits/stdc++.h>

using namespace std;

const int N = 100005;

int tid, n, q;
vector<int> e[N];
string s[N];

struct Node {
    vector<string> v;
    bool operator <(const Node &a) const {
        int len = min(a.v.size(), v.size());
        for (int i = 0; i < len; i++) {
            if (v[i] != a.v[i]) return v[i] > a.v[i];
        }
        return v.size() > a.v.size();
    }
}p[N], now;

void get(int u, int fa) {
    now.v.push_back(s[u]);
    for (int v : e[u]) if (v != fa) {
        get(v, u);
    }   
}

void dfs(int u, int fa) {
    int son = 0;
    for (int v : e[u]) if (v != fa) {
        dfs(v, u);
        son++;
    }
    if (!son) {
        s[u] = "(";
        p[u].v.clear();
        return;
    }
    now.v.clear();
    for (int v : e[u]) if (v != fa) {
        get(v, u);
    }
    sort(now.v.begin(), now.v.end());
    p[u] = now;
    for (int i = 0; i < now.v.size(); i++) {
        s[u] += now.v[i];
        if (i + 1 != now.v.size()) s[u] += (char)('$');
    }
    // cout << u << ":" << s[u] << "\n";
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d%d", &tid, &n);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        e[a].push_back(b);
        e[b].push_back(a);
    }
    scanf("%d", &q);
    while (q--) {
        for (int i = 1; i <= n; i++) p[i].v.clear(), s[i] = "";
        int a, b, x, y, r;
        scanf("%d%d%d%d%d", &a, &b, &x, &y, &r);
        dfs(a, 0);
        Node tmp = p[b];
        // cout << "MYY:" << s[b] << "\n";
        sort(p + 1, p + 1 + n);
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (!(p[i] < tmp)) {
                ans = i;
                break;
            }
        }
        // printf("RK: %d\n", ans);
        if (ans <= r) puts("1");
        else puts("0");
    }
    return 0;
}