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
namespace P15
{
    int f[55];
    ll sum[55];
    void solve()
    {
        for(int i = 1; i <= 50; i++)
        {
            f[i] = f[i-1]+i;
            sum[i] = sum[i-1]+f[i];
        }
        int n, k;
        while(ttt--)
        {
            n = inint(), k = inint();
            string s;
            cin >> s;
            if(s == "0") 
            {
                printf("Impossible\n");
                continue;
            }
            if(k < (n-1+f[n-1])) 
            {
                printf("1Impossible\n");
                continue;
            }
            k -= (n-1+f[n-1]);
            int pro = k%(n-1);
            if(pro == 0) 
            {
                cout << s;
                if(k != 0) for(int i = 2; i <= (k/(n-1)); i++) printf("0");
                cout << '\n';
            }
            else printf("Impossible\n");
        }
    }
}
namespace P30
{
    int n, k, anslen = 20;
    string s, anss;
    int check(string a, int len)
    {
        int ans = 0;
        for(int i = 0; i < len; i++)
        {
            for(int j = 0; (i+j) < len; j++)
            {
                if(a[i+j] < s[j])
                {
                    ans += (len-j-i);
                    break;
                }
                if(a[i+j] > s[j]) break;
                if(ans > k) break;
            }
            if(ans > k) break;
        }
        return ans;
    }
    bool dfs(string a, int xcd)
    {
        if(xcd > anslen) return 0;
        int h = check(a, xcd);
        if(h == k) 
        {
            if(xcd < anslen) 
            {
                anslen = xcd;
                anss = a;
            }
            return 1;
        }
        if(h > k) return 0;
        if(15 < xcd) return 0;
        if(dfs(a+"1", xcd+1)) return 1;
        if(dfs(a+"0", xcd+1)) return 1;
        if(dfs("1"+a, xcd+1)) return 1;
        if(dfs("0"+a, xcd+1)) return 1;
        return 0;
    }
    void solve()
    {
        while(ttt--)
        {
            anslen = 20;
            n = inint(), k = inint();
            cin >> s;
            bool fl = 0;
            if(dfs(s, n))  fl = 1;
            if(!fl) printf("Impossible\n");
            else cout << anss <<'\n';
        }
    }
}
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ccc = inint(), ttt = inint();
    if((ccc >= 4) && (ccc <= 6)) P15::solve();
    else P30::solve();
    return 0;
}
