#include<bits/stdc++.h>
#define rep(i, s, t) for(int i = (s); i <= (t); i ++)
#define per(i, s, t) for(int i = (s); i >= (t); i --)
using namespace std;
template<typename T> void chmin(T& x, T y) { x = min(x, y); }
template<typename T> void chmax(T& x, T y) { x = max(x, y); }

const int N = 1e5 + 5;

struct info {
    vector<info*> v;
    void sort()
    {
        std::sort(v.begin(), v.end(), [](const info* x, const info* y) { return *x > *y; });
    }
    string output() const
    {
        string s;
        for(const info* i : v) s += i->output() + ",";
        if(s.size()) s.pop_back();
        return "{" + s + "}";
    }
    friend bool operator>(const info& l, const info& r)
    {
        int p = l.v.size(), q = r.v.size();
        // l.sort(), r.sort();
        rep(i, 0, min(p, q) - 1)
        {
            if(*(l.v[i]) > *(r.v[i])) return 1;
            if(*(r.v[i]) > *(l.v[i])) return 0;
        }
        return p > q;
    }
    friend bool operator==(const info& l, const info& r)
    {
        int p = l.v.size(), q = r.v.size();
        if(p != q) return 0;
        // l.sort(), r.sort();
        rep(i, 0, p - 1)
            if(!(*(l.v[i]) == *(r.v[i]))) return 0;
        return 1;
    }
} ;
info f[N];
vector<int> e[N], s[N];

void dfs(int x, int fa)
{
    f[x].v.clear(); s[x].clear();
    for(int i : e[x]) if(i != fa)
    {
        dfs(i, x);
        s[x].insert(s[x].end(), s[i].begin(), s[i].end());
    }
    for(int i : s[x]) f[x].v.push_back(&f[i]);
    s[x].push_back(x);
    f[x].sort();
    // cout << x << " " << f[x].output() << "\n";
}

int n, m, id[N];

namespace Sub1 {
    int fa[N];
    void dfs1(int x, int fa)
    {
        Sub1::fa[x] = fa;
        for(int i : e[x]) if(i != fa)
            dfs1(i, x);
    }
    void Main()
    {
        cin >> m;
        dfs1(1, 0);
        rep(o, 1, m)
        {
            int s, t, x, y, r; cin >> s >> t >> x >> y >> r;
            if(s == t)
            {
                cout << 1 << "\n";
                continue;
            }
            int d = 2;
            if(fa[s] != t && fa[t] != s) d = 3;
            if(d == 2)
            {
                if(r == 1) cout << (x && y ? d : x || y ? 1 : 0) << "\n";
                else cout << (x ? d : 1) * (y ? d : 1) << "\n";
            }
            else
            {
                if(r == 1) cout << (x && y ? d : x || y ? 1 : 0) << "\n";
                else if(r == 2) cout << (x && y ? 7 : x || y ? 2 : 0) << "\n";
                else cout << (x ? d : 1) * (y ? d : 1) << "\n";
            }
        }
    }
}
namespace Sub2 {
    int fa[N];
    void dfs1(int x, int fa)
    {
        Sub2::fa[x] = fa;
        for(int i : e[x]) if(i != fa)
            dfs1(i, x);
    }
    int dd[N];
    int dis(int x, int y)
    {
        for(int i = x, c = 0; i; i = fa[i], c ++) dd[i] = c;
        int res = 1;
        for(int i = y, c = 0; i; i = fa[i], c ++)
        {
            if(dd[i] != -1)
            {
                res = dd[i] + c + 1;
                break;
            }
        }
        for(int i = x; i; i = fa[i]) dd[i] = -1;
        return res;
    }
    void Main()
    {
        memset(dd, -1, sizeof dd);
        cin >> m;
        dfs1(1, 0);
        rep(o, 1, m)
        {
            int s, t, x, y, r; cin >> s >> t >> x >> y >> r;
            int d = dis(s, t);
            if(!x) cout << (y == 1 || s == t) << "\n";
            else cout << (y ? d : 1) << "\n";
        }
    }
}

signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);cin.tie(0);
    int c; cin >> c >> n;
    rep(i, 1, n - 1)
    {
        int x, y; cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    if(c == 1) return Sub1::Main(), 0;
    if(c == 2) return Sub2::Main(), 0;
    cin >> m;
    rep(o, 1, m)
    {
        int s, t, x, y, r; cin >> s >> t >> x >> y >> r;
        dfs(s, 0);
        int rk = 1;
        rep(i, 1, n)
            rk += f[i] > f[t];
        cout << (rk <= r) << "\n";
    }

    return 0;
}