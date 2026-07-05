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

int n, m, TID, dfn_id, rec, siz[N];
vector<int> g[N];
string f[N], h;

void dfs(int x, int fa)
{
    int i = ++dfn_id;
    siz[x] = 1;
    if (g[x].size() == 1 && fa)
    {
        if (x == rec) h = "6";
        return f[i] = "6", void();
    }
    for (auto y : g[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        siz[x] += siz[y];
    }
    sort(f + i + 1, f + i + siz[x], [&](const string &x, const string &y) { return x > y; });
    f[i] = "8";
    for (int j = i + 1; j < i + siz[x]; j++)
        f[i] += f[j];
    f[i] += "1";
    if (x == rec) h = f[i];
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
        dfn_id = 0;
        rec = t;
        dfs(s, 0);
        int res = 1;
        for (int i = 1; i <= n; i++)
            res += (h < f[i]);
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