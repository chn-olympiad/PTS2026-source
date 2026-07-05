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
int ccc, ttt;
namespace P8
{
    int n, m, l ,r;
    int a[100], b[20];
    bool check(int al, int ar)
    {
        bool fl = 1;
        for(int i = 1; i <= m; i++)
        {
            if(b[i] != a[al+i-1]) 
            {
                fl = 0;
                break;
            }
        }
        if(fl == 1) 
        {
            return 1;
        }
        else return 0;
    }
    bool dfs(string ans, int al, int ar, int cs)
    {
        if(cs == n-m)
        {
            if(check(al, ar)) 
            {
                
                printf("Yes\n");
                cout << ans << '\n';
                return 1;
            }
            else return 0;
        }
        if(cs > (n-m)) return 0;
        if((al+1) <= ar)
        {
            int tem1 = a[al], tem2 = a[al+1];
            a[ar+1] = (tem1^tem2);
            if(dfs(ans+"1 ", al+2, ar+1, cs+1)) return 1;
            a[al] = tem1, a[al+1] = tem2, a[ar+1] = 0;
        }
        if(ar-1 >= al)
        {
            int tem1 = a[ar], tem2 = a[ar-1];
            a[al-1] = (tem1^tem2);
            if(dfs(ans+"2 ", al-1, ar-2, cs+1)) return 1;
            a[ar] = tem1, a[ar-1] = tem2, a[al-1] = 0;
        }
        return 0; 
    }
    void solve()
    {
        while(ttt--)
        {
            l = 20, r = 20;
            n = inint(), m = inint();
            for(int i = 1; i <= n; i++)
            {
                a[r] = inint();
                r++;
            }
            r--;
            for(int i = 1; i <= m; i++) b[i] = inint();
            string tem = "";
            if(!dfs(tem, l, r, 0)) printf("No\n");
        }
    }
}
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ccc = inint(), ttt = inint();
    P8::solve();
    return 0;
}
