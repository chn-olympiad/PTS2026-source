#include <bits/stdc++.h>
using namespace std;
const int MAXN = 255;
int n, m, op[MAXN], a[MAXN], b[MAXN];
inline bool dfs(const int &step)
{
    if (step > n - m)
    {
        list<int> p;
        for (int i = 1; i <= n; ++i)
            p.push_back(a[i]);
        for (int i = 1; i <= n - m; ++i)
            if (op[i] == 1)
            {
                int x = p.front();
                p.pop_front();
                int y = p.front();
                p.pop_front();
                p.push_back(x ^ y);
            }
            else
            {
                int x = p.back();
                p.pop_back();
                int y = p.back();
                p.pop_back();
                p.push_front(x ^ y);
            }
        auto it = p.begin();
        for (int i = 1; i <= m; ++i, ++it)
            if (b[i] != *it)
                return false;
        cout << "Yes\n";
        for (int i = 1; i <= n - m; ++i)
            cout << op[i] << ' ';
        cout << '\n';
        return true;
    }
    op[step] = 1;
    if (dfs(step + 1))
        return true;
    op[step] = 2;
    if (dfs(step + 1))
        return true;
    return false;
}
inline void mian()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    int Xor = 0;
    for (int i = 1; i <= n; ++i)
        Xor ^= a[i];
    for (int i = 1; i <= m; ++i)
        Xor ^= b[i];
    if (Xor)
        cout << "No\n";
    else if (m == 1)
    {
        for (int i = 1; i <= n - m; ++i)
            cout << "1 ";
        cout << '\n';
    }
    else if (!dfs(1))
        cout << "No\n";
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    while (t--)
        mian();
    return 0;
}