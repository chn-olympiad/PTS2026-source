// March 7th kawayi desu.

#include <bits/stdc++.h>
using namespace std;

const int N = 551;
int n, m, a[N], b[N], c[N];
int opt[N];
bool flag = 0;

void dfs(int x, int y)
{
    if(flag) return;
    if(x == y + 1)
    {
        for(int i = 1; i <= n; i++) c[i + n] = a[i];
        int l = n + 1, r = n * 2;
        for(int i = 1; i <= y; i++)
        {
            if(opt[i] == 1) c[++r] = c[l] ^ c[l + 1], l += 2;
            else c[--l] = c[r] ^ c[r - 1], r -= 2;
        }
        flag = 1;
        for(int i = l; i <= r; i++)
            flag &= (c[i] == b[i - l + 1]);
        if(flag)
        {
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++) cout << opt[i] << ' ';
            cout << '\n';
        }
        return;
    }
    opt[x] = 1; dfs(x + 1, y);
    opt[x] = 2; dfs(x + 1, y);
}

int main()
{
    ios :: sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t; cin >> c >> t;
    while(t--)
    {
        cin >> n >> m;
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i <= m; i++) cin >> b[i];
        if(m == 1)
        {
            int xs = 0;
            for(int i = 1; i <= n; i++) xs ^= a[i];
            if(xs == b[1])
            {
                cout << "Yes\n";
                for(int i = 1; i < n; i++) cout << 1 << ' '; cout << '\n';
            }
            else cout << "No\n";
        }
        else
        {
            flag = 0;
            dfs(1, n - m);
            if(!flag) cout << "No\n";
        }
    }
    return 0;
}
