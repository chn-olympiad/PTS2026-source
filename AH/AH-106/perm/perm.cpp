#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=30005;
ll T,text;
void init(ll c,ll t)
{
    //freopen("perm.in","r",stdin);
    //freopen("perm.out","w",stdout);
    T=t;
    text=c;
    return;
}
std::vector<ll> perm(ll n)
{
    std::vector<ll> ans;
    if(text>=9&&text<=10)
    {
        ll b[N],top=1,num=1;
        memset(b,0,sizeof(b));
        ans[0]=0;
        for(int i=1;i<n;i++)
        {
            ans[i]=0;
            b[i]=query(0,i);
        }
        for(int i=2;i<n;i++)
        {
            if(b[i]!=b[i-1])
            {
                ans[i]=num;
                num++;
                while(num!=b[i])
                {
                    ans[top]=num;
                    num++;
                    top++;
                }
            }
        }
        for(int i=1;i<n;i++)
        {
            if(ans[i]==0)
            {
                ans[i]=num++;
            }
        }
    }
    else if(text>=11&&text<=12)
    {
        for(int i=1;i<n;i++)
        {
            ll a=query(i,n-1);
            ans[i-1]=a;
            if(a==0)break;
        }
        for(int i=n-2;i>=0;i--)
        {
            ll a=query(0,i);
            ans[i+1]=a;
            if(a==0)break;
        }
    }
    else
    {
        ll a[N],b[N],m[N],vis[N];
        for(int i=1;i<n;i++)
        {
            a[i-1]=query(i,n-1);
        }
        for(int i=n-2;i>=0;i--)
        {
            b[i+1]=query(0,i);
        }
        ans[0]=a[0];
        vis[a[0]]=1;
        ans[n-1]=b[n-1];
        vis[b[n-1]]=1;
        for(int i=0;i<n;i++)
        {
            if(i>0&&a[i]!=a[i-1])
            {
                ans[i]=a[i];
                vis[a[i]]=1;
            }
            else if(i<(n-1)&&b[i]!=b[i+1])
            {
                ans[i]=b[i];
                vis[b[i]]=1;
            }
            else
            {
                m[i]=max(a[i],b[i]);
            }
        }
        ll minn=0;
        for(int i=0;i<n;i++)
        {
            if(!vis[i])
            {
                minn=i;
                break;
            }
        }
        for(int i=0;i<n;i++)
        {
            if(m[i])
            {
                for(int j=max(minn,m[i]);j<n;j++)
                {
                    if(vis[j]==0)
                    {
                        ans[i]=j;
                        vis[j]=1;
                        if(j==minn)
                        {
                            for(int k=minn+1;k<n;k++)
                            {
                                if(!vis[k])
                                {
                                    minn=k;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return ans;
}
