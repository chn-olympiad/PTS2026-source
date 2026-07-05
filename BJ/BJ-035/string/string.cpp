#include<bits/stdc++.h>
using namespace std;
const int N=50+5;
char s[N],t[N],ans[N];
int n,k,xr,mi;
int check(int x)
{
    for(int i=1;i+n-1<=x;i++)
    {
        xr=0;
        for(int j=1;j<=n;j++)
        {
            if(t[i+j-1]!=s[j])
            {
                xr=1;
                break;
            }
        }
        if(!xr)return 1;
    }
    return 0;
}
int minn(int l,int r)
{
    for(int i=1;i<=min(r-l+1,n);i++)
    {
        if(t[l+i-1]<s[i])return 1;
        if(t[l+i-1]>s[i])return 0;
    }
    return r-l+1<n;
}
int check2(int x)
{
    int w=0;
    for(int i=1;i<=x;i++)
    {
        for(int j=i;j<=x;j++)
        {
            if(minn(i,j))w++;
        }
    }
    return w==k;
}
void dg(int x)
{
    if(x>n)
    {
        if(check(x-1)&&check2(x-1))
        {
            if(x-1<mi)
            {
                mi=x-1;
                for(int i=1;i<=mi;i++)ans[i]=t[i];
            }
            return;
        }
    }
    if(x==16)return;
    t[x]='0';
    dg(x+1);
    t[x]='1';
    dg(x+1);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,tt;
    cin>>c>>tt;
    if(c>=1&&c<=3)
    {
        while(tt--)
        {
            scanf("%d%d",&n,&k);
            scanf("%s",s+1);
            mi=1e9;
            dg(1);
            if(mi==1e9)puts("Impossible");
            else
            {
                for(int i=1;i<=mi;i++)printf("%c",ans[i]);
                puts("");
            }
        }
    }
    return 0;
}
