#include <iostream>
#include <vector>
#include <algorithm>

#define int long long
#define endl "\n"

using namespace std;

int f0(int n, int root, int x, int y)
{
    if (x == y)
    {
        return 1;
    }
    if (x == root)
    {
        return 2;
    }
    else
    {
        if (y == root)
        {
            return 2;
        }
        else
        {
            return 3;
        }
    }
}

void solve0()
{
    int n;
    cin >> n;
    vector<int> indeg(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        ++indeg[u];
        ++indeg[v];
    }
    int root = max_element(indeg.begin(), indeg.end()) - indeg.begin();
    int m;
    cin >> m;
    while (m--)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        vector<int> X, Y, path;
        if (s == t)
        {
            path.push_back(s);
        }
        else if (s == root || t == root)
        {
            path.push_back(s);
            path.push_back(t);
        }
        else
        {
            path.push_back(s);
            path.push_back(t);
            path.push_back(root);
        }
        if (ox == 0)
            X.push_back(s);
        else
            X = path;
        if (oy == 0)
            Y.push_back(t);
        else
            Y = path;
        int ans = 0;
        for (auto &&x : X)
        {
            for (auto &&y : Y)
            {
                if (f0(n, root, x, y) <= r)
                {
                    ++ans;
                }
            }
        }
        cout << ans << endl;
    }
}

constexpr int L = 20;
struct LCA
{
    vector<vector<int>> tr;
    vector<int> dep;
    vector<vector<int>> anc;
    LCA(int n) : tr(n + 1), dep(n + 1), anc(n + 1, vector<int>(L + 1)) {}
    void insert(int u, int v)
    {
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    void dfs(int u, int p, int d)
    {
        dep[u] = d;
        anc[u][0] = p;
        for (int i = 1; i <= L; ++i)
            anc[u][i] = anc[anc[u][i - 1]][i - 1];
        for (auto &&v : tr[u])
        {
            if (v == p)
                continue;
            dfs(v, u, d + 1);
        }
    }
    void build()
    {
        dfs(1, 1, 0);
    }
    int lca(int u, int v)
    {
        if (dep[u] < dep[v])
            swap(u, v);
        int delta = dep[u] - dep[v];
        for (int i = L; i >= 0; --i)
        {
            int j = 1 << i;
            if (j <= delta)
            {
                u = anc[u][i];
                delta -= j;
            }
        }
        for (int i = L; i >= 0; --i)
        {
            if (anc[u][i] != anc[v][i])
            {
                u = anc[u][i];
                v = anc[v][i];
            }
        }
        while (u != v)
        {
            u = anc[u][0];
            v = anc[v][0];
        }
        return u;
    }
    int pa(int u) { return anc[u][0]; }
};

void solve1()
{
    int n;
    cin >> n;
    LCA tr(n);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        tr.insert(u, v);
    }
    tr.build();
    int m;
    cin >> m;
    while (m--)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (ox == 0 && oy == 0)
        {
            if (s == t)
            {
                cout << 1 << endl;
            }
            else
            {
                cout << 0 << endl;
            }
        }
        else if (ox == 0 || oy == 0)
        {
            cout << 1 << endl;
        }
        else
        {
            int len = tr.dep[s] + tr.dep[t] - tr.dep[tr.lca(s, t)] * 2 + 1;
            cout << len << endl;
        }
    }
}

using ull = unsigned long long;

struct ST;
struct Node
{
    ST *ptr;
    int u;
    Node(ST *ptr_, int u_);
    bool operator<(const Node &o) const;
};

constexpr ull P = 3438625159;

ull hapush(ull a, ull b)
{
    b ^= b << 13;
    b ^= b >> 5;
    a = a * P + b;
    return a;
}

struct ST
{
    vector<vector<int>> tr, ch;
    vector<ull> ha;
    int root;
    ST() = default;
    ST(int n, int r) : tr(n + 1),
                       ch(n + 1),
                       ha(n + 1),
                       root(r) {}
    void insert(int u, int v)
    {
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    void dfs(int u, int p, int d)
    {
        ha[u] = 1000000007;
        vector<Node> arr;
        for (auto &&v : tr[u])
        {
            if (v == p)
                continue;
            dfs(v, u, d + 1);
            ha[u] = hapush(ha[u], ha[v]);
            arr.push_back(Node(this, v));
        }
        sort(arr.rbegin(), arr.rend());
        for (auto &&v : arr)
            ch[u].push_back(v.u);
    }
    void build()
    {
        dfs(root, root, 0);
    }
};

Node::Node(ST *ptr_, int u_) : ptr(ptr_), u(u_) {}
bool Node::operator<(const Node &o) const
{
    int p = ptr->ch[u].size(), q = ptr->ch[o.u].size();
    for (int i = 0; i < min(p, q); ++i)
    {
        if (ptr->ha[ptr->ch[u][i]] != ptr->ha[ptr->ch[o.u][i]])
        {
            return Node{ptr, ptr->ch[u][i]} < Node{ptr, ptr->ch[o.u][i]};
        }
    }
    return p < q;
}

void solve2()
{
    int n;
    cin >> n;
    ST t0(n, 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        t0.insert(u, v);
    }
    vector<ST> ts(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        ts[i] = t0;
        ts[i].root = i;
        ts[i].build();
    }
    vector<vector<Node>> ord(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            ord[i].push_back(Node(&ts[i], j));
        }
        sort(ord[i].rbegin(), ord[i].rend());
    }
    vector<vector<int>> rk(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; ++i)
    {
        int currk = 0;
        for (int j = 0; j < n; ++j)
        {
            if (j == 0 || ts[i].ha[ord[i][j].u] != ts[i].ha[ord[i][j - 1].u])
                currk = j;
            rk[i][ord[i][j].u] = currk + 1;
        }
    }
    int m;
    cin >> m;
    while (m--)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        int ans = rk[s][t];
        cout << (ans <= r) << endl;
    }
}

signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int c;
    cin >> c;
    if (c == 0)
        solve1();
    else if (c <= 1)
        solve0();
    else if (c <= 2)
        solve1();
    else
        solve2();
}