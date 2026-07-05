#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 10;
struct node
{
    int dep;
    vector<node> s;
    bool operator < (const node &p) const
    {
        if (p.dep > dep) return 1;
        if (p.dep < dep) return 0;
        for (int i = 0; i < min(s.size(), p.s.size()); i++)
        {
            if (s[i] < p.s[i]) return 1;
            if (p.s[i] < s[i]) return 0;
        }
        if (s.size() < p.s.size()) return 1;
        return 0;
    }
}a[maxn];
int n, m, num[maxn];
vector<int> G[maxn];
int get00(int pos, int s, int t, int r)
{
    int ans = 0;
    if (s == pos)
    {
        if (s == t && 1 <= r) ans++;
        else if (s != t && 2 <= r) ans++;
    }
    else if (s != pos)
    {
        if (s == t && 1 <= r) ans++;
        else if (t == pos && 2 <= r) ans++;
        else if (3 <= r) ans++;
    }
    return ans;
}
int get01(int pos, int s, int t, int r)
{
    int ans = 0;
    if (s == pos && s != t) ans = get00(pos, pos, pos, r) + get00(pos, pos, t, r);
    else if (s == pos) ans = get00(pos, pos, pos, r);
    else if (s == t) ans = get00(pos, s, t, r);
    else if (t != pos) ans = get00(pos, s, t, r) + get00(pos, s, pos, r) + get00(pos, s, s, r);
    else ans = get00(pos, s, pos, r) + get00(pos, s, s, r);
    return ans;
}
void dfs(int u, int fa)
{
    if (G[u].size() == 1 && G[u][0] == fa || G[u].size() == 0)
    {
        a[u].dep = 1;
        return;
    }
    a[u].dep = 0;
    a[u].s.clear();
    for (int i = 0; i < G[u].size(); i++)
    {
        int v = G[u][i];
        if (v == fa) continue;
        dfs(v, u);
        a[u].dep = max(a[u].dep, a[v].dep + 1);
        a[u].s.push_back(a[v]);
    }
    sort(a[u].s.begin(), a[u].s.end());
}
int main ()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int C;
    cin >> C >> n;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
        num[u]++;
        num[v]++;
    }
    int pos = 0;
    for (int i = 1; i <= n; i++)
    {
        if (num[i] == n - 1)
        {
            pos = i;
            break;
        }
    }
    cin >> m;
    while (m--)
    {
        int s, t, x, y, r;
        cin >> s >> t >> x >> y >> r;
        if (C <= 1)
        {
            if (x == y && x == 0) cout << get00(pos, s, t, r) << endl;
            else if (x == 0 && y == 1) cout << get01(pos, s, t, r) << endl;
            else if (x == 1 && y == 0)
            {
                int ans = 0;
                if (s == pos)
                {
                    ans = get00(pos, pos, t, r);
                    if (s != t) ans += get00(pos, t, t, r);
                }
                else
                {
                    if (s != t) ans = get00(pos, pos, t, r) + get00(pos, s, t, r) + get00(pos, t, t, r);
                    else ans = get00(pos, s, s, r);
                }
                cout << ans << endl;
            }
            else
            {
                int ans = 0;
                if (s == t) ans = get00(pos, s, s, r);
                else
                {
                    if (s == pos || t == pos) ans = get01(pos, pos, t, r) + get00(pos, t, t, r) + get00(pos, t, pos, r);
                    else ans = get01(pos, s, t, r) + get00(pos, s, s, r) + get01(pos, pos, t, r) + get00(pos, t, s, r) + get00(pos, t, t, r) + get00(pos, t, pos, r);
                }
                cout << ans << endl;
            }
        }
        else
        {
            if (x == 0 && y == 0)
            {
                dfs(s, -1);
                vector<node> v;
                for (int i = 1; i <= n; i++) v.push_back(a[i]);
                sort(v.begin(), v.end());
                int p = 0, q = v.size() - 1;
                while (p < q)
                {
                    int mid = p + q + 1 >> 1;
                    if (!(a[t] < v[mid])) p = mid;
                    else q = mid - 1;
                }
                cout << (n - p <= r) << endl;
            }
        }
    }
    return 0;
}
