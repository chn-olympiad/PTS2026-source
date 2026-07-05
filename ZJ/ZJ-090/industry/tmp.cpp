#include <bits/stdc++.h>
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " = ", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 1e5 + 5;
typedef long long ll;

int n, m, TID, len[N], dep[N], son[N], top[N], siz[N];
vector<int> g[N];

void dfs(int x, int fa)
{
    son[x] = 0;
    dep[x] = dep[fa] + 1;
    for (auto y : g[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        if (son[x] == 0 || len[son[x]] < len[y])
            son[x] = y;
    }
    len[x] = len[son[x]] + 1;
}

void dfs2(int x, int fa, int Top)
{
    top[x] = Top;
    if (son[x])
        dfs2(son[x], x, Top);
    if (g[x].size() > 1 || !fa)
        siz[top[x]] = g[x].size() - !!fa;
    for (auto y : g[x])
    {
        if (y == fa || y == son[x])
            continue;
        dfs2(y, x, y);
    }
}

void dfs6(int x, basic_string<pair<int, int> > &a)
{
    if (a.empty())
        a.push_back(make_pair(len[top[x]] - dep[x] + dep[top[x]], siz[top[x]]));
    else if (x == top[x])
        a.push_back(make_pair(len[top[x]], siz[top[x]]));
    for (auto y : g[x])
    {
        if (dep[x] > dep[y])
            continue;
        dfs6(y, a);
    }
}

bool check(int rt, int s, int t, int r)
{
    if (s == rt)
    {
        if (t == rt)
            return (1 <= r);
        else
            return (2 <= r);
    }
    else
    {
        if (t == s)
            return (1 <= r);
        else if (t == rt)
            return (2 <= r);
        else
            return (3 <= r);
    }
}

void Main()
{
    cin >> n;
    for (int i = 1, x, y; i < n; i++)
    {
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    if (TID == 1)
    {
        cin >> m;
        int rt = 0;
        for (int i = 1; i <= n; i++)
        {
            if (g[i].size() == n - 1)
            {
                rt = i;
                break;
            }
        }
        for (int s, t, ox, oy, r; m--;)
        {
            cin >> s >> t >> ox >> oy >> r;
            if (s == rt && t == rt)
            {
                cout << (1 <= r) << endl;
                continue;
            }
            int res = 0;
            if (ox == 0 && oy == 0)
                res = check(rt, s, t, r);
            if (ox == 1 && oy == 0)
            {
                res += check(rt, s, t, r);
                res += check(rt, t, t, r);
                if (s != rt && t != rt)
                    res += check(rt, rt, t, r);
            }
            if (ox == 0 && oy == 1)
            {
                res += check(rt, s, t, r);
                res += check(rt, s, s, r);
                if (s != rt && t != rt)
                    res += check(rt, s, rt, r);
            }
            if (ox == 1 && oy == 1)
            {
                res += check(rt, s, t, r);
                res += check(rt, s, s, r);
                res += check(rt, t, t, r);
                res += check(rt, t, s, r);
                if (s != rt && t != rt)
                {
                    res += check(rt, s, rt, r);
                    res += check(rt, t, rt, r);
                    res += check(rt, rt, rt, r);
                    res += check(rt, rt, t, r);
                    res += check(rt, rt, s, r);
                }
            }
            cout << res << endl;
        }
        return;
    }
    cin >> m;
    for (int s, t, ox, oy, r; m--;)
    {
        cin >> s >> t >> ox >> oy >> r;
        dfs(s, 0);
        dfs2(s, 0, s);
        basic_string<pair<int, int> > a;
        dfs6(t, a);
        sort(a.begin(), a.end(), greater<pair<int, int> >());
        int res = 1;
        for (int i = 1; i <= n; i++)
        {
            if (i != t && len[i] == len[t])
            {
                basic_string<pair<int, int> > b;
                dfs6(i, b);
                sort(b.begin(), b.end(), greater<pair<int, int> >());
                for (auto [x, y] : a)
                    de(x, y);
                de("---");
                for (auto [x, y] : b)
                    de(x, y);
                de("-----");
                res += (a < b);
            }
            else
            {
                res += len[t] < len[i];
            }
        }
        cout << (res <= r) << endl;
    }
}

signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> TID;
    return Main(), 0;
}