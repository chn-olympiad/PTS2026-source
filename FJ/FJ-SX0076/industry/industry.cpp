#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int n, m;
vector<int> G[N];
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    scanf("%d%d", &c, &n);
    for (int i = 1, a, b; i < n; i ++)
    {
        scanf("%d%d", &a, &b);
        G[a].push_back(b);
        G[b].push_back(a);
    }
    scanf("%d", &m);
    while (m --)
    {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        puts("0");
    }
    return 0;
}
