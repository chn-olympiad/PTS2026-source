#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>

using namespace std;

const int N = 2000;

#define emp emplace_back

int s[N], n, m, a[N], b[N], ans, _ans[N];
int q[N], h, t;
bool ads;

void check()
{
    h = 1, t = n;
	for (int i = 1; i <= n; i++) q[i] = a[i]; 
    for (int i = 1; i <= n - m; i++)
    {
        if (s[i] == 1)
        {
            h += 2;
            ++t;
            q[t] = q[h - 1] ^ q[h - 2];
        }
        else
        {
            t -= 2;
            --h;
            q[h] = q[t + 1] ^ q[t + 2];
        }
    }
    for (int i = h; i <= t; i++)
    {
        if (q[i] != b[i - h + 1]) return ;
    }
    for (int i = 1; i <= n - m; i++) _ans[i] = s[i];
    ads = 1;
}

void dfs(int x)
{
    if (x == n - m + 1) return check();
    s[x] = 1;
    dfs(x + 1);
    s[x] = 2;
    dfs(x + 1);
}

signed main()
{
    freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
    // freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int T, c; cin >> c >> T;
    while (T--)
    {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        ads = 0;
        dfs(1);
        if (ads == 0) cout << "No\n";
        else
        {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << _ans[i] << '\n';
        }
    }

    return 0;
}
