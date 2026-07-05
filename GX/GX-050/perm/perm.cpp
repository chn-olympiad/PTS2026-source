#include<bits/stdc++.h>
#include "perm.h"
#define int long long
#define endl '\n'
#define endll " "
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout);
#define pii pair<int,int>
#define fi first
#define se second
#define lowbit(x) x&(-x)
#define sakura using
#define no namespace
#define uta std
sakura no uta;
int gcd(int x,int y){return y==0?x:gcd(y,x%y);}
int lcm(int x,int y){return x/gcd(x,y)*y;}
int ksm(int x,int m,int mod)
{
    int res=1,bas=x%mod;
    while(m)
    {
        if(m&1)
            res=(res*bas)%mod;
        bas=(bas*bas)%mod;
        m >>= 1;
    }
    return res;
}
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
const int MAXN=500050;
const int INF=0x3f3f3f3f;
const int MOD=998244353;
int n,m,x,y,z,u,v,w,cnt,tot,ans,sum,head[MAXN];
bool vis[MAXN];
void init(int c,int t)
{
    return;
}
vector<int> perm(int n)
{
    vector<int> s(n);
    for(int i=0;i<n;i++)
        s[i]=0;
    memset(vis,0,sizeof(vis));
    int i=0;
    while(1)
    {
        if(query(i,i)==1||i==n-1)
            break;
        i++;
    }
    s[i]=0;
    vis[i]=1;
    int l=i,r=i,tag,last,now,ntag,val,zero=i,ichi;
    bool flag=0;
    if(i>0)
        l=i-1;
    else
    {
        r=i+1;
        flag=1;
    }
    last=1;
    while(1)
    {
        now=query(l,r);
        if(now!=last)
        {
            if(flag)
            {
                s[r]=last;
                vis[r]=1;
                ichi=r;
            }
            else
            {
                s[l]=last;
                vis[l]=1;
                ichi=l;
            }
            break;
        }
        if(l!=0)
        {
            l--;
            flag=0;
        }
        else
        {
            r++;
            flag=1;
        }
    }
    tag=2;
    ntag=tag;
    l=min(zero,ichi);
    r=max(zero,ichi);
    memset(vis,0,sizeof(vis));
    vis[l]=vis[r]=1;
    now=query(l,r);
    if(now!=2)
    {
        if(flag)
        {
            for(int i=r;i>=l;i--)
                if(!vis[i])
                {
                    val=tag-ntag;
                    if(val>now-2)
                        break;
                    s[i]=tag;
                    tag++;
                    vis[i]=1;
                }
        }
        else
        {
            for(int i=l;i<=r;i++)
                if(!vis[i])
                {
                    val=tag-ntag;
                    if(val>now-2)
                        break;
                    s[i]=tag;
                    tag++;
                    vis[i]=1;
                }
        }
    }
    last=now;
    if(l!=0)
    {
        l--;
        flag=0;
    }
    else
    {
        r++;
        flag=1;
    }
    while(vis[0]==0 || vis[n-1]==0)
    {
        now=query(l,r);
        if(now!=last)
        {
            if(flag)
            {
                s[r]=last;
                vis[r]=1;
            }
            else
            {
                s[l]=last;
                vis[l]=1;
            }
            tag=last+1;
            ntag=tag-1;
            if(now!=last+1)
            {
                if(flag)
                {
                    for(int i=r;i>=l;i--)
                    {
                        if(!vis[i])
                        {
                            val=tag-ntag;
                            if(val>=now-last)
                                break;
                            s[i]=tag;
                            tag++;
                            vis[i]=1;
                        }
                    }
                }
                else
                {
                    for(int i=l;i<=r;i++)
                    {
                        if(!vis[i])
                        {
                            val=tag-ntag;
                            if(val>=now-last)
                                break;
                            s[i]=tag;
                            tag++;
                            vis[i]=1;
                        }
                    }
                }
            }
            last=now;
        }
        if(l!=0)
        {
            l--;
            flag=0;
        }
        else
        {
            r++;
            flag=1;
        }
    }
    return s;
}//Man Always Remember Love Because Of Romance Only.
