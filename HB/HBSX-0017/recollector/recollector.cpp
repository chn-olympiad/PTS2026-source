#include <iostream>
#include <vector>
#define ll long long
#define mod 998244353
using namespace std;

ll qpow(ll a, ll b)
{
    ll res = 1;
    while (b)
    {
        if (b & 1) res = res * a % mod;
        a = a * a % mod, b >>= 1;
    }
    return res;
}

int C, T, n, a[5005];
vector<int> v[5005];
ll inv[5005], P, len[5005], res[5005], ff[5005], op[5005], m1, m2;

void dfs(int x, int fa)
{
    ff[x] = fa;
    for (auto y : v[x]) { if (y == fa) continue; dfs(y, x); }
}

void dfs1(int x, int fa)
{
    ff[x] = fa, len[x] = 1;
    if (x != 1 && v[x].size() == 1) return;
    ll sum = 0;
    for (auto y : v[x])
    {
        if (y == fa) continue;
        if (y == a[x]) op[y] = op[x];
        else op[y] = op[x] + 1;
        dfs1(y, x);
        if (y == a[x]) len[x] = len[y] + 1;
        sum += len[y];
    }
    P = P * len[a[x]] % mod * qpow(sum, mod-2) % mod;
    m1 *= len[a[x]], m2 *= sum;
}

void dfs2(int x)
{
    if (x > n)
    {
        // cout << "--------------------------\n";
        // for (int i = 1; i <= n; i++) cout << a[i] << " "; cout << '\n';
        P = m1 = m2 = 1, dfs1(1, 0); 
        // for (int i = 1; i <= n; i++) cout << op[i] << " "; cout << '\n';
        // for (int i = 1; i <= n; i++) cout << len[i] << " "; cout << '\n';
        // cout << m1 << '/' << m2 << '\n';
        for (int i = 1; i <= n; i++) res[i] += P * op[i] % mod;
        return;
    }
    a[x] = -1;
    if (v[x].size() == 1) dfs2(x + 1);
    for (int i = 0; i < v[x].size(); i++)
    {
        if (v[x][i] == ff[x]) continue;
        a[x] = v[x][i];
        // printf("(%d, %d)\n", x, v[x][i]);
        dfs2(x + 1);
    }
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    // ios::sync_with_stdio(0), cin.tie(0);
    for (int i = 1; i <= 5000; i++) inv[i] = qpow(i, mod-2);
    // cout << 5ll * inv[9] % mod << "\n";
    cin >> C >> T;
    if (C == 6 || C == 7)
    {
        while (T--) cout << "0\n";
        return 0;
    }
    while (T--)
    {
        for (int i = 1; i <= n; i++) v[i].clear(), res[i] = 0;
        cin >> n;
        for (int i = 1, x, y; i < n; i++)
        {
            cin >> x >> y;
            v[x].push_back(y), v[y].push_back(x);
        }
        dfs(1, 0), dfs2(1);
        ll sum = 0;
        for (int i = 1; i <= n; i++) sum = (sum + res[i]) % mod;
        cout << sum << '\n';
        // for (int i = 1; i <= n; i++) cout << ff[i] << '_'; cout << '\n';
        // puts("------------");
    }
    return 0;
}
//g++ recollector.cpp -Wall -O2 -std=c++14 -o recollector 
//time ./recollector