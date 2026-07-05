// March 7th kawayi desu.

// Moka
// Monika?
// doki doki!

#include <bits/stdc++.h>
using namespace std;

const int N = 205;

int n, k, cnt[N], ls, f[3005];
int pr[3005], g[3005];
char s[N], st[N];
string ss;
bool flag = 0;

bool check(string s1, string s2)
{
    for(int i = 0; i < min((int) s1.size(), (int) s2.size()); i++)
        if(s1[i] != s2[i]) return s1[i] < s2[i];
    return (int) s1.size() < (int) s2.size();
}

void dfs(int u, int m)
{
    if(flag) return;
    if(u == m + 1)
    {
        string aoao = ""; int cr = 0;
        for(int i = 1; i <= m; i++) aoao += st[i];
        if(aoao.find(ss) == string :: npos) return;
        for(int i = 1; i <= m; i++)
        {
            string s2 = "";
            // for(int j = i; j <= i + n - 2; j++) s2 += st[j];
            for(int j = i; j <= m; j++)
                s2 += st[j], cr += check(s2, ss);
        }
        // if(aoao == "011100") cout << cr << ',' << ls << '\n';
        if(cr == k) cout << aoao << '\n', flag = 1;
        return;
    }
    st[u] = '0', dfs(u + 1, m);
    st[u] = '1', dfs(u + 1, m);

    return;
}

int calc(int m, int n)
{
    if(m >= n) return (m - n + 2 + m) * (n - 1) / 2;
    return m * (m + 1) / 2;
}

void solve()
{
    flag = 0;
    cin >> n >> k; ss = "";
    for(int i = 1; i <= n; i++) cin >> s[i], ss += s[i];
    bool flag_0 = 1;
    for(int i = 1; i <= n; i++) flag_0 &= (s[i] == '0');

    if(n == 1 && s[1] == '0') {cout << "Impossible\n"; return;}
    if(flag_0) // test 4~6
    {
        for(int i = 0; i <= k; i++) f[i] = 1e9;
        for(int i = n; i <= 2000; i++)
            if(calc(i, n) <= k) f[calc(i, n)] = i, g[calc(i, n)] = i;
        for(int i = 1; i < n; i++)
        {
            int cl = calc(i, n);
            for(int j = cl; j <= k; j++)
                if(f[j] > f[j - cl] + 1 + i) f[j] = f[j - cl] + 1 + i, g[j] = i;
        }
        if(f[k] >= 1e9) {cout << "Impossible\n"; return;}
        vector<int> vec;
        int u = k;
        while(u)
        {
            vec.push_back(g[u]);
            u -= calc(g[u], n);
        }
        for(int j = vec.size() - 1; j >= 0; j--)
        {
            for(int i = 1; i <= vec[j]; i++) cout << 0;
            if(j != 0) cout << 1;
        }
        cout << '\n';
        return;
    }
    if(n <= 15)
    {
        for(int m = n; m <= 15; m++)
        {
            dfs(1, m);
        }
        if(!flag) cout << "Impossible\n";
        return;
    }

    return;
}

int main()
{
    ios :: sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t; cin >> c >> t;
    while(t--) solve();
    return 0;
}
