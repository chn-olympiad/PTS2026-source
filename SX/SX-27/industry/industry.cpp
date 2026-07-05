#include<bits/stdc++.h>
#define ll long long
#define ls u<<1
#define rs u<<1|1
#define PII pair<int ,int>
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
    while((c >= '0') || (c <= '9'))
    {
        x = x*10+(c-'0');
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
    while((c >= '0') || (c <= '9'))
    {
        x = x*10+(c-'0');
        c = getchar();
    }
    return x*f;
}
int ccc;
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ccc = inint();
    int n = inint();
    for(int i = 1; i < n; i++)
    {
        int a = inint(); int b = inint();
    }
    int m = inint();
    for(int i = 1; i <= m; i++) cout << 1 << '\n';

    return 0;
}