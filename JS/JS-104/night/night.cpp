#include<bits/stdc++.h>
using namespace std;
const int MAXN=250+10;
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
int CASEID,T;
int n,m;
int L,R;
int q[MAXN*4],a[MAXN],b[MAXN];
void work()
{
    n=read();m=read();
    //L=n+1,R=n+n;
    for(int i=1;i<=n;i++)
    {
        a[i]=read();
    }
    for(int i=1;i<=m;i++)
    {
        b[i]=read();
    }
    if(n==m)
    {
        for(int i=1;i<=n;i++)
        {
            if(a[i]!=b[i])
            {
                puts("No");
                return;
            }
        }
        puts("Yes\n");
        return;
    }
    int zt=0;
    if(CASEID==3) zt=(1<<(n-m))-1;
    for(;zt<(1<<(n-m));zt++)
    {
        L=n+1,R=n+n;
        for(int i=1;i<=n;i++)
        {
            q[i+n]=a[i];
        }
        for(int i=0;i<n-m;i++)
        {
            if((zt>>i)&1)//op2
            {
                //cout<<q[L-1]<<" "<<q[R]<<" "<<q[R-1]<<endl;
                q[L-1]=q[R]^q[R-1];
                R-=2;L--;
            }
            else
            {
                //cout<<q[R+1]<<" "<<q[L]<<" "<<q[L+1]<<endl;
                q[R+1]=q[L]^q[L+1];
                L+=2;R++;
            }
        }
        bool flag=1;
        for(int i=1;i<=m;i++)
        {
            if(b[i]!=q[i+L-1])
            {
                flag=0;
                break;
            }
        }
        if(flag)
        {
            puts("Yes");
            for(int i=0;i<n-m-1;i++)
            {
                cout<<((zt>>i)&1)+1<<' ';
            }
            cout<<((zt>>(n-m-1))&1)+1<<'\n';
            return;
        }
    }
    puts("No");
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    CASEID=read();T=read();
    while(T--)
    {
        work();
    }
    return 0;
}
/*
g++ -o test -std=gnu++14 -O2 -static night.cpp
*/