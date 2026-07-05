#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll N = 210, INF = (ll)1e12;
ll n, k, c, len, flag, pre[3010], dp[3010]; char s[N], t[N];
void chmi(ll &x, ll y) { x = min(x, y); }
bool check(ll l, ll r)
{
    for (ll i = l, j = 1; i <= r && j <= n; i++, j++)
        if (t[i] != s[j]) return t[i] < s[j];
    return r-l+1 < n;
}
void dfs(ll dep)
{
    if (flag) return ;
    if (dep == len+1)
    {
        ll f = 0;
        for (ll i = 1; i <= len-n+1; i++)
        {
            f = 1;
            for (ll j = 1; j <= n; j++)
                if (s[j] != t[i+j-1]) { f = 0; break; }
            if (f) break;
        }
        if (!f) return ;
        ll cnt = 0;
        for (ll i = 1; i <= len; i++)
            for (ll j = i; j <= len; j++) cnt += check(i, j);
        if (cnt == k)
        {
            for (ll i = 1; i <= len; i++) printf("%c", t[i]);
            printf("\n"), flag = 1;
        }
        return ;
    }
    t[dep] = '0', dfs(dep + 1);
    t[dep] = '1', dfs(dep + 1);
}
void solve()
{
    scanf("%lld%lld%s", &n, &k, s + 1);
    if (c <= 3)
    {
        flag = 0;
        for (len = n; len <= 15 && !flag; len++) dfs(1);
        if (!flag) puts("Impossible");
        return ;
    }
    if (c <= 6)
    {
        if (n == 1) return puts("Impossible"), void();
        k -= n * (n-1) / 2 + n - 1;
        if (k < 0) return puts("Impossible"), void();
        ll mi = INF, id = -1;
        for (ll i = k/(n-1); i >= 0; i--)
        {
            ll m = k-i*(n-1);
            for (ll j = 1; j <= m; j++) dp[j] = INF;
            for (ll j = 1; j <= n-1; j++)
                for (ll l = j*(j+1)/2; l <= m; l++)
                    chmi(dp[l], dp[l-j*(j+1)/2]+j+1);
            if (mi > i+dp[m]) mi = i+dp[m], id = i;
        }
        ll m = k-id*(n-1);
        for (ll j = 1; j <= m; j++) dp[j] = INF;
        for (ll j = 1; j <= n-1; j++)
            for (ll l = j*(j+1)/2; l <= m; l++)
                if (dp[l] > dp[l-j*(j+1)/2]+j+1)
                    dp[l] = dp[l-j*(j+1)/2]+j+1, pre[l] = j;
        for (ll i = 1; i <= n+id; i++) printf("0");
        for (ll i = m; i > 0; i -= pre[i]*(pre[i]+1)/2)
        {
            printf("1");
            for (ll j = 1; j <= pre[i]; j++) printf("0");
        } printf("\n");
        return ;
    }
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ll T = 1; scanf("%lld%lld", &c, &T);
    while (T--) solve();
    return 0;
}
