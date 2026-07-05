#include <bits/stdc++.h>
using namespace std;

int n, c, m, rt;
vector<int> G[100005];

int f(int x, int y){
    if (x == rt)
        return (y == x ? 1 : 2);
    else
        return (y == x ? 1 : (y == rt ? 2 : 3));
}

void solve1(){
    for (int i = 1; i <= n; i++)
        if (G[i].size() == n - 1)
            rt = i;
    cin >> m;
    while (m--){
        int st, ed, o1, o2, p;
        cin >> st >> ed >> o1 >> o2 >> p;
        vector<int> a1, a2;
        if (o1 == 1){
            if (st == ed)
                a1 = {st};
            else if (st == rt || ed == rt)
                a1 = {st, ed};
            else
                a1 = {st, ed, rt};
        }
        else
            a1 = {st};
        if (o2 == 1){
            if (st == ed)
                a2 = {st};
            else if (st == rt || ed == rt)
                a2 = {st, ed};
            else
                a2 = {st, ed, rt};
        }
        else
            a2 = {ed};
        int ans = 0;
        for (int x: a1)
            for (int y: a2)
                ans += f(x, y) <= p;
        cout << ans << endl;
    }
}

int pre[100005][21], dep[100005];
void init(int x, int fa){
    pre[x][0] = fa, dep[x] = dep[fa] + 1;
    for (int i = 1, p = fa; i <= 20; i++)
        p = pre[p][i - 1], pre[x][i] = p;
    for (int p: G[x])
        if (p != fa)
            init(p, x);
}

int LCA(int x, int y){
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 20; i >= 0; i--)
        if ((1 << i) <= dep[x] - dep[y])
            x = pre[x][i];
    for (int i = 20; i >= 0; i--)
        if (pre[x][i] != pre[y][i])
            x = pre[x][i], y = pre[y][i];
    return pre[x][0];
}

void solve2(){
    init(1, 0);
    cin >> m;
    while (m--){
        int st, ed, o1, o2, p;
        cin >> st >> ed >> o1 >> o2 >> p;
        if (st == ed || (o1 + o2) == 1)
            cout << 1 << endl;
        else{
            int f = LCA(st, ed);
            cout << dep[st] + dep[ed] - dep[f] * 2 + 1 << endl;
        }
    }
}

class Node {
public:
    vector<Node> v;
    bool operator<(const Node& b) const {
        for (int i = 0; i < min(v.size(), b.v.size()); i++)
            if (b.v[i] < v[i])
                return false;
            else if (v[i] < b.v[i])
                return true;
        return v.size() < b.v.size();
    }
    void push_back(Node b){
        for (int i = v.size() - 1; i >= 0; i--)
            if (v[i] < b){
                v.insert(v.begin() + i, b);
                return;
            }
        v.push_back(b);

    }
    void clear(){
        v.clear();
    }
} tree[11];

void dfs(int u, int fa){
    for (int x: G[u])
        if (x != fa)
            dfs(x, u), tree[u].push_back(tree[x]);
}

void solve3(){
    cin >> m;
    while (m--){
        for (int i = 1; i <= n; i++)
            tree[i].clear();
        int st, ed, op1, op2, p;
        cin >> st >> ed >> op1 >> op2 >> p;
        dfs(st, 0);
        int cnt = 1;
        for (int i = 1; i <= n; i++)
            cnt += tree[ed] < tree[i];
        cout << (cnt <= p) << endl;
    }
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for (int i = 1, u, v; i < n; i++){
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if (c == 1)
        solve1();
    else if (c == 2)
        solve2();
    else
        solve3();
    return 0;
}
