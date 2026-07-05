#include <algorithm>
#include <cstdio>
#include <iostream>
#include <utility>
#define MAXN 100003
using namespace std;

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int n, q, s, t, ox, oy, r;
    static int deg[MAXN];
    cin >> n >> n;
    for (int i = 1, u, v; i < n; ++i)
        cin >> u >> v, ++deg[u], ++deg[v];
    int rt = (int)(max_element(deg + 1, deg + n + 1) - deg);
    cin >> q;
    while (q--)
    {
        cin >> s >> t >> ox >> oy >> r;
        if (t == rt)
            swap(s, t), swap(ox, oy);
        if (s == rt && t == rt)
        {
            cout << "1\n";
            continue;
        }
        if (s == rt)
        {
            if (ox == 0)
            {
                if (oy == 0)
                    cout << (r <= 2) << '\n';
                else
                    cout << 1 + (r <= 2) << '\n';
            }
        }
    }
    return 0;
}
