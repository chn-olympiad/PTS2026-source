#include <bits/stdc++.h>
using namespace std;
int n, k, i;
string s, t;
inline bool dfs(const int &step)
{
    if (step == i)
    {
        if (t.find(s) == string::npos)
            return false;
        int cnt = 0;
        for (int l = 0; l < i; ++l)
            for (int r = l; r < i; ++r)
                if (t.substr(l, r - l + 1) < s && ++cnt > k)
                    return false;
        if (cnt < k)
            return false;
        cout << t << '\n';
        return true;
    }
    t[step] = '0';
    if (dfs(step + 1))
        return true;
    t[step] = '1';
    if (dfs(step + 1))
        return true;
    return false;
}
inline void mian()
{
    cin >> n >> k >> s;
    t = s;
    for (i = n; i <= 15; ++i)
    {
        if (dfs(0))
            return;
        t += '0';
    }
    cout << "Impossible\n";
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    while (t--)
        mian();
    return 0;
}