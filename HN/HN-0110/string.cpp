#include <bits/stdc++.h>
#define filetestin
#define filetestout
#define tests
using namespace std;
using i64 = long long;
using ui64 = unsigned long long;
const int N = 205, K = 3005;
int CCCCC, T = 1, n, k, f[K], pre[K], mndep;
string S, t, ans;
i64 val (int len)
{
    i64 s = 0;
    for (int i = 1; i < n; ++ i)
        s += max (0ll, (i64)len - i + 1);
    return s;
}
void output (int x)
{
    for (int i = 1; i <= pre[x]; ++ i)
        cout << 0;
    int tmp = val (pre[x]);
    if (tmp < x)
        cout << 1,
        output (x - tmp);
}

bool chk (int n)
{
    for (int i = 0; i + S.size () - 1 < n; ++ i)
    {
        bool fl = 1;
        for (int j = 0; j < S.size (); ++ j)
        {
            if (t[i + j] ^ S[j])
            {
                fl = 0;
                break;
            }
        }
        if (fl)
            return 1;
    }
    return 0;
}
bool cmp (string a, string b)
{
    int la = a.size (), lb = b.size ();
    for (int i = 0; i < min (la, lb); ++ i)
        if (a[i] ^ b[i])
            return a[i] < b[i];
    return la < lb;
}
int vval (int n)
{
    int res = 0;
    for (int i = 0; i < n; ++ i)
    {
        string tmp = "";
        for (int j = i; j < n; ++ j)
            tmp += t[j],
            res += cmp (tmp, S);
    }
    return res;
}
void dfs (int dep)
{
    if (dep > mndep)
        return;
    if (vval (dep) > k)
        return;
    if (dep >= S.size () && vval (dep) == k && chk (dep))
    {
        if (mndep > dep)
        {
            mndep = dep;
            ans = "";
            for (int i = 0; i < dep; ++ i)
                ans += t[i];
        }
        return;
    }
    t[dep] = '0';
    dfs (dep + 1);
    t[dep] = '1';
    dfs (dep + 1);
}
void solve ()
{
    cin >> n >> k >> S;
    bool fl = 0;
    for (char c : S)
        fl |= (c ^ 48);
    if (n * (n - 1) / 2 > k)
        return cout << "Impossible\n", void ();
    if (! fl)
    {
        if (n == 1)
            return cout << "Impossible\n", void ();
        for (int i = 1; i <= k; ++ i)
            f[i] = 1e9,
            pre[i] = 0;
        for (int i = 1; val (i) <= k; ++ i)
            f[val (i)] = i,
            pre[val (i)] = i;
        for (int i = 1; i <= k; ++ i)
        {
            int res = val (i);
            for (int j = res; j <= k; ++ j)
            {
                int tmp = f[j - res] + i + 1;
                if (tmp < f[j])
                    f[j] = tmp,
                    pre[j] = i;
            }
        }
        if (f[k] == 1e9)
            cout << "Impossible\n";
        else
            output (k),
            cout << '\n';
        return;
    }
    t = "";
    mndep = 1e9;
    dfs (0);
    if (mndep == 1e9)
        ans = "Impossible";
    cout << ans << '\n';
}
signed main ()
{
    ios::sync_with_stdio (0);
    cin.tie (0);
    #ifdef filetestin
        freopen ("string.in", "r", stdin);
    #endif
    #ifdef filetestout
        freopen ("string.out", "w", stdout);
    #endif
    cin >> CCCCC;
    #ifdef tests
        cin >> T;
    #endif
    while (T --)
        solve ();
    return 0;
}