#include<bits/stdc++.h>
using namespace std;
const int MAXN=250+10,MAXK=3000+10;
int CASEID,T;
int n,k,val[MAXK],f[MAXK],from[MAXK],len[MAXK];
string s;
void work()
{
    memset(val,0,sizeof val);
    memset(f,0x3f,sizeof f);
    memset(len,0x3f,sizeof len);
    memset(from,0,sizeof from);
    cin>>n>>k;
    cin>>s;
    if(n==1)
    {
        if(k==0)
        {
            puts("0");
            return;
        }
        else
        {
            puts("Impossible");
            return;
        }
    }
    if(n==2)
    {
        if(k<2)
        {
            puts("Impossible");
            return;
        }
        else
        {
            for(int i=1;i<=k;i++)
            {
                putchar('0');
            }
            putchar('\n');
            return;
        }
    }
    for(int i=1;i<n;i++)
    {
        val[i]=val[i-1]+i;
    }
    for(int i=n;i<=k;i++)
    {
        val[i]=val[i-1]+n-1;
    }
    if(k<val[n])
    {
        puts("Impossible");
        return;
    }
    for(int i=1;i<=k;i++)
    {
        if(val[i]<=k)
        {
            len[val[i]]=i;
            if(i>=n)
            {
                f[val[i]]=i;
            }
        }
    }
    for(int i=1;i<=k;i++)
    {
        for(int j=1;j<i;j++)
        {
            if(f[i]>f[j]+len[i-j]+1)
            {
                f[i]=f[j]+len[i-j]+1;
                from[i]=j;
            }
        }
    }
    if(f[k]<=114514)
    {
        for(int i=k;i;i=from[i])
        {
            int del=i-from[i];
            for(int j=1;j<=len[del];j++)
            {
                putchar('0');
            }
            if(from[i]!=0) putchar('1');
        }
        putchar('\n');
    }
    else puts("Impossible");
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>CASEID>>T;
    while(T--)
    {
        work();
    }
    return 0;
}
/*
g++ -o test -std=gnu++14 -O2 -static string.cpp
*/