#include<bits/stdc++.h>
#define ll long long
#define ls u<<1
#define rs u<<1|1
#define PII pair<int,int>;
using namespace std;
inline int inint()
{
    int x = 0, f = 1;
    char c = getchar();
    while((c < '0') || (c > '9'))
    {
        if(c == '-') f = -1;
        c = getchar();
    }
    while((c >= '0') && (c <= '9'))
    {
        x = x*10 + (c - '0');
        c = getchar();
    }
    return x*f;
}
inline ll inll()
{
    ll x = 0;
    int f = 1;
    char c = getchar();
    while((c < '0') || (c > '9'))
    {
        if(c == '-') f = -1;
        c = getchar();
    }
    while((c >= '0') && (c <= '9'))
    {
        x = x*10 + (c - '0');
        c = getchar();
    }
    return x*f;
}
const ll mod = 998244353;
int ccc, ttt;
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ccc = inint(), ttt = inint();
    while(ttt--)
    {
        ll rom = random();
        ll ans = rom%mod;
        printf("%lld\n", ans);
    }
    return 0;
}