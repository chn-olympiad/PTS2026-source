bool stamem;

#include <iostream>
#include <vector>
#include <chrono>
#include <list>
#include <set>
using namespace std;

int Tid, t;

int n, m, k;

vector<int> a, b;

namespace SLVA
{

    constexpr int MAXN = 20;

    int ca[MAXN];
    int pre[MAXN], nxt[MAXN];

    void del(int p)
    {
        nxt[pre[p]] = nxt[p];
        pre[nxt[p]] = pre[p];
    }

    inline bool chk(int S)
    {
        for (int i = 0; i < n; i++)
        {
            ca[i] = a[i];
            pre[i] = i - 1;
            nxt[i] = i + 1;
        }
        pre[0] = n - 1;
        nxt[n - 1] = 0;
        int p = 0;
        for (int i = 0; i < k; i++)
        {
            if ((S >> i) & 1) // 2
            {
                int u = pre[p], v = pre[u];
                ca[v] ^= ca[u];
                del(u);
                p = v;
            }
            else
            {
                int u = nxt[p];
                ca[u] ^= ca[p];
                del(p);
                p = nxt[u];
            }
        }
        for (int i = 0; i < m; i++)
        {
            if (ca[p] != b[i])
            {
                return false;
            }
            p = nxt[p];
        }
        return true;
    }
}

void solvea()
{
    using namespace SLVA;
    k = n - m;
    for (int S = 0; S < (1 << k); S++)
    {
        if (chk(S))
        {
            cout << "Yes\n";
            for (int i = 0; i < k; i++)
            {
                cout << ((S >> i) & 1) + 1 << ' ';
            }
            cout << '\n';
            return;
        }
    }
    cout << "No\n";
}

void solveb()
{
    int x = 0;
    for (int v : a)
    {
        x ^= v;
    }
    if (x != b.front())
    {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
    for (int i = 1; i < n; i++)
    {
        cout << "1 ";
    }
    cout << '\n';
}

void solve()
{
    cin >> n >> m;
    a.resize(n);
    for (int &v : a)
    {
        cin >> v;
    }
    b.resize(m);
    for (int &v : b)
    {
        cin >> v;
    }
    if (a == b)
    {
        cout << "Yes\n\n";
        return;
    }
    if (m == 1)
    {
        return solveb();
    }
    if (n <= 16)
    {
        return solvea();
    }
    cout << "No\n";
}

bool endmem;
int main()
{
    #ifdef OFFLINE
    fprintf(stderr, "%.3fMiB\n", abs(&stamem - &endmem) / 1048576.);
    #endif
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> Tid >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}
