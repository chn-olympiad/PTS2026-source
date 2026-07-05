#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using pii = pair<int, int>;
using arr = array<int, 3>;
namespace sol1
{
    constexpr int maxn = 20;
    int b[maxn];
    int n, m;
    bool dfs(int x, deque<int> a)
    {
        if (a.size() == m)
        {
            int o = 1;
            for (int i=0;i<m;++i)
            {
                if (a[i] != b[i + 1]) o = 0;
            }
            if (o)
            {
                cout << "Yes\n";
                for (int i=1;i<=n-m;++i)
                {
                    cout << (x >> i & 1) + 1 << (i == n - m ? '\n' : ' ');
                }
                if (n == m) cout << '\n';
                return 1;
            }
            return 0;
        }
        deque<int> c = a;
        int z = c.front(); c.pop_front();
        z ^= c.front(); c.pop_front();
        c.push_back(z);
        if (dfs(x, c)) return 1;
        c = a;
        z = c.back(); c.pop_back();
        z ^= c.back(); c.pop_back();
        c.push_front(z);
        if (dfs(x | 1 << (n - a.size() + 1), c)) return 1;
        return 0;
    }
    void solve()
    {
        cin >> n >> m;
        deque<int> a;
        for (int i=1;i<=n;++i)
        {
            int x;
            cin >> x;
            a.push_back(x);
        }
        for (int i=1;i<=m;++i) cin >> b[i];
        if (!dfs(0, a)) cout << "No\n";
    }
}
namespace sol2
{
    constexpr int maxn = 250 + 10;
    int a[maxn], b[maxn], c[maxn];
    int n, m;
    bitset<maxn> f[maxn];
    int g[maxn][maxn];
    void solve()
    {
        cin >> n >> m;
        for (int i=1;i<=n;++i) cin >> a[i], c[i] = a[i] ^ c[i - 1];
        for (int i=1;i<=m;++i) cin >> b[i];
        if ((n - m) % 3 != 0) return cout << "No\n", void();
        memset(g, -1, sizeof(g));
        f[3][3] = 1;
        for (int i=4;i<=m&&a[i]==b[i];++i)
            f[i][i] = 1;
        for (int j=3;j<m;++j)
            for (int i=3;i<=n;++i)
                if (f[j][i])
                    for (int k=i+4;k<=n;k+=3)
                        if ((c[k] ^ c[i]) == b[j + 1])
                        {
                            f[j + 1][k] = 1;
                            g[j + 1][k] = i;
                        }
        if (!f[m][n]) return cout << "No\n", void();
        int x = n;
        vector<int> ans;
        int cnt = 0;
        for (int i=m;i>3;--i)
        {
            int y = g[i][x];
            int l = y + 1, r = x;
            if (l < r)
            {
                while (r - l > 3)
                {
                    ans.emplace_back(2);
                    ans.emplace_back(2);
                    ans.emplace_back(1);
                    r -= 3;
                }
                ans.emplace_back(2);
                ans.emplace_back(2);
                ++cnt;
            }
            x = y;
        }
        for (int i=0;i<cnt;++i)  ans.emplace_back(1);
        cout << "Yes\n";
        for (int i=1;i<=n-m;++i) cout << ans[i - 1] << (i == n - m ? '\n' : ' ');
        if (n == m) cout << '\n';
    }
}
namespace sol3
{
    constexpr int maxn = 250 + 10;
    int a[maxn], b[maxn], c[maxn];
    int n, m;
    void solve()
    {
        cin >> n >> m;
        for (int i=1;i<=n;++i) cin >> a[i], c[i] = a[i] ^ c[i - 1];
        for (int i=1;i<=m;++i) cin >> b[i];
        if (m == 1)
        {
            int x = 0;
            for (int i=1;i<=n;++i) x ^= a[i];
            if (x == b[1])
            {
                cout << "Yes\n";
                for (int i=1;i<=n-m;++i) cout << "1" << (i == n - m ? '\n' : ' ');
                if (n == m) cout << '\n';
                return;
            }
            cout << "No\n";
            return;
        }
        else
        {
            for (int i=1;i<=n;++i)
                for (int j=i;j<=n;++j)
                {
                    int x = i - 1, y = n - j;
                    while (max(x, y) > 1)
                    {
                        y += x / 2;
                        x %= 2;
                        x += y / 2;
                        y %= 2;
                    }
                    if (x == y) continue;
                    int z = j - i + 1;
                    int o = 0;
                    if ((b[1] ^ b[2]) == c[n])
                    {
                        int zz = c[j] ^ c[i - 1];
                        if (zz == a[1] && (z % 3 == 1 && y || x && z % 3 == 2)) o = 1;
                        if (zz == a[2] && (z % 3 == 2 && y || x && z % 3 == 1)) o = 1;
                        if (o)
                        {
                            cout << "Yes\n";
                            for (int i=1;i<=n-m;++i) cout << "1" << (i == n - m ? '\n' : ' ');
                            if (n == m) cout << '\n';
                            return;
                        }
                    }
                }
            cout << "No\n";
            return;
        }
    }
}
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c, t;
    cin >> c >> t;
    if (c == 1 || c == 2)
    {
        while (t--) sol1::solve();
    }
    else if (7 <= c && c <= 11)
    {
        while (t--) sol2::solve();
    }
    else
    {
        while (t--) sol3::solve();
    }
    return 0;
}