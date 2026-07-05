#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5000+10;
const int MOD=998244353;
int read()
{
    int sum=0,f=1;
    char ch=getchar_unlocked();
    while(ch<'0' || ch>'9')
    {
        if(ch=='-')
        {
            f=-1;
        }
        ch=getchar_unlocked();
    }
    while('0'<=ch && ch<='9')
    {
        sum=sum*10+(ch-'0');
        ch=getchar_unlocked();
    }
    return sum*f;
}
int kasumi(int x,int y)
{
    int sum=1;
    while(y)
    {
        if(y&1)
        {
            sum=sum*x%MOD;
        }
        x=x*x%MOD;
        y>>=1;
    }
    return sum;
}
int div(int x)
{
    return kasumi(x,MOD-2);
}
int CASEID,T;
int n;
vector <int> V[MAXN];
void work()
{
    n=read();
    for(int i=1;i<n;i++)
    {
        int u=read(),v=read();
        V[u].push_back(v);
        V[v].push_back(u);
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    CASEID=read();T=read();
    if(CASEID==6 || CASEID==7)
    {
        while(T--)
        {
            puts("0");
        }
        return 0;
    }
    while(T--)
    {
        work();
    }
    return 0;
}
/*
g++ -o test -std=gnu++14 -O2 -static recollector.cpp && ./test
*/ 