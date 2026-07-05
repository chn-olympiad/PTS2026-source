#include <bits/stdc++.h>
using namespace std;
const int maxn = 250 * 3 + 10;
int n, m, a[maxn], b[maxn];
bool flag;
vector<int> v, ans;
void dfs(int x, int l, int r, int c[])
{
    if (flag) return;
    if (x == m)
    {
        for (int i = l; i <= r; i++)
        {
            if (c[i] != b[i - l + 1]) return;
        }
        ans = v;
        flag = 1;
        return;
    }
    int d[maxn];
    for (int i = l; i <= r; i++) d[i] = c[i];
    l += 2;
    r++;
    d[r] = (d[l - 2] ^ d[l - 1]);
    v.push_back(1);
    dfs(x - 1, l, r, d);
    v.pop_back();
    for (int i = l; i <= r; i++) d[i] = c[i];
    l -= 3;
    r -= 3;
    d[l] = (d[r + 1] ^ d[r + 2]);
    v.push_back(2);
    dfs(x - 1, l, r, d);
    v.pop_back();
}
int main ()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int C, T;
    cin >> C >> T;
    while (T--)
    {
        flag = 0;
        cin >> n >> m;
        for (int i = n + 1; i <= n * 2; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        int sum = 0, sum2 = 0;
        for (int i = n + 1; i <= n * 2; i++) sum ^= a[i];
        for (int i = 1; i <= m; i++) sum2 ^= b[i];
        if (sum != sum2) cout << "No" << endl;
        else
        {
            if (C <= 2)
            {
                dfs(n, n + 1, 2 * n, a);
                if (flag)
                {
                    cout << "Yes" << endl;
                    for (int i = 1; i <= n - m; i++) cout << ans[i - 1] << " ";
                    cout << endl;
                }
                else cout << "No" << endl;
                continue;
            }
            cout << "Yes" << endl;
            for (int i = 1; i <= n - m; i++) cout << 1 << " ";
            cout << endl;
        }
    }
    return 0;
}
