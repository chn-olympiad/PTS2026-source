#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll N = 260;
ll n, m, c, flag, a[N], b[N], tmp[N];
void dfs(ll dep)
{
    if (flag) return ;
    if (dep == n-m+1)
    {
        deque<ll> q;
        for (ll i = 1; i <= n; i++) q.push_back(a[i]);
        for (ll i = 1; i <= n-m; i++)
            if (tmp[i] == 1)
            {
                ll tmp1 = q.front(); q.pop_front();
                ll tmp2 = q.front(); q.pop_front();
                q.push_back(tmp1^tmp2);
            }
            else
            {
                ll tmp1 = q.back(); q.pop_back();
                ll tmp2 = q.back(); q.pop_back();
                q.push_front(tmp1^tmp2);
            }
        ll p = 0;
        while (!q.empty())
        {
            ll tmp = q.front(); q.pop_front(), p++;
            if (b[p] != tmp) return ;
        }
        puts("Yes");
        for (ll i = 1; i <= n-m; i++) printf("%lld ", tmp[i]);
        printf("\n");
        flag = 1;
        return ;
    }
    tmp[dep] = 1, dfs(dep + 1);
    tmp[dep] = 2, dfs(dep + 1);
}
void solve()
{
    scanf("%lld%lld", &n, &m); ll s1 = 0, s2 = 0;
    for (ll i = 1; i <= n; i++) scanf("%lld", &a[i]), s1 ^= a[i];
    for (ll i = 1; i <= m; i++) scanf("%lld", &b[i]), s2 ^= b[i];
    if (s1 != s2) return puts("No"), void();
    if (c == 3)
    {
        puts("Yes");
        for (ll i = 1; i <= n-m; i++) printf("1 ");
        printf("\n");
        return ;
    }
    if (c <= 2)
    {
        flag = 0, dfs(1);
        if (!flag) puts("No");
        return ;
    }
    puts("Yes");
    for (ll i = 1; i <= n-m; i++) printf("1 ");
    printf("\n");
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ll T = 1; scanf("%lld%lld", &c, &T);
    while (T--) solve();
    return 0;
}
