#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int N=30005;
map<int,int>f[N];
int tot,id,T,ne[N],to[N],he,ans[N],n;
int get(int l,int r)
{
    if(l>r)swap(l,r);
    if(f[l].count(r))return f[l][r];
    f[l][r]=query(l,r);
    tot++;
    return f[l][r];
}
void cov(int x,int k)
{
    //cout<<x<<' '<<k<<'\n';
    if(x==he)he=to[he];
    if(x<n)to[ne[x]]=to[x];
    if(x)ne[to[x]]=ne[x];
    ans[x]=k;
}
vector<int> perm(int nn)
{
    n=nn;
    he=0;
    for(int i=0;i<n;i++)ne[i]=i-1;
    for(int i=0;i<n;i++)to[i]=i+1;
    for(int i=0;i<n;i++)ans[i]=-1;
    for(int i=0;i<n;i++)f[i].clear();
    int l,r;
    if(id>=9&&id<=10)
    {
        l=0;r=0;
    }
    else
    {
        int ll=0,rr=n-1,mid;
        while(ll<rr)
        {
            mid=(ll+rr)>>1;
            if(get(0,mid)>0)rr=mid;
            else ll=mid+1;
        }
        l=ll;r=ll;
    }
    cov(l,0);
    for(int i=1;i<n;)
    {
        if(get(0,r)>i)
        {
            int ll=0,rr=l-1,mid;
            if(get(l-1,r)>i)ll=l-1;
            while(ll<rr)
            {
                mid=(ll+rr+1)>>1;
                if(get(mid,r)>i)ll=mid;
                else rr=mid-1;
            }
            l=ll;
            int t=get(l,r),now=l;
            for(int j=i;j<t;j++)
            {
                cov(now,j);
                now=to[now];
            }
            i=t;
        }
        else
        {
            int ll=r+1,rr=n-1,mid;
            if(get(l,r+1)>i)rr=r+1;
            while(ll<rr)
            {
                mid=(ll+rr)>>1;
                if(get(l,mid)>i)rr=mid;
                else ll=mid+1;
            }
            r=ll;
            int t=get(l,r),now=r;
            for(int j=i;j<t;j++)
            {
                cov(now,j);
                now=ne[now];
            }
            i=t;
        }
    }
    //for(int i=0;i<n;i++)cout<<ans[i]<<' ';
    //cout<<'\n';
    vector<int>cc;
    for(int i=0;i<n;i++)cc.push_back(ans[i]);
    return cc;
}
void init(int idd,int TT)
{
    id=idd;T=TT;
}