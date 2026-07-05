#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int id;
void init(int c, int t)
{
    id=c;
    return;
}
int find(int l,int r)
{
    if(l==r) return l;
    int mid=(l+r)>>1;
    if(query(l,mid)) return find(l,mid);
    return find(mid+1,r);
}
const int N=100010;
int nn;
int t;
pair<int,int> a[N];
int pre[N],suf[N];
int query_pre(int x)
{
    if(pre[x]) return pre[x];
    return pre[x]=query(0,x);
}
int query_suf(int x)
{
    // cerr<<"query:"<<x<<endl;
    if(x==0&&pre[nn-1]) return suf[x]=pre[nn-1];
    if(suf[x]) return suf[x];
    return suf[x]=query(x,nn-1);
}
int fa[N];
int find(int x)
{
    return x==fa[x]?x:fa[x]=find(fa[x]);
}
void del(int x)
{
    fa[x]=find(x+1);
    return ;
}
std::vector<int> perm(int n)
{
    nn=n,t=0;
    int pos0;
    if(9<=id&&id<=10) pos0=0;
    else pos0=find(0,n-1);
    // cerr<<pos0<<endl;
    int now=pos0;
    for(int i=0;i<n;i++) pre[i]=suf[i]=0;
    pre[pos0]=query(0,pos0),suf[pos0]=query(pos0,n-1);
    while(now<n-1)
    {
        int len=1,nxt;
        while(query_pre(min(now+len,n-1))==pre[now]) len<<=1;
        nxt=min(now+len,n-1),len>>=1;
        while(len)
        {
            if(nxt-len>now&&query_pre(nxt-len)!=pre[now]) nxt-=len;
            len>>=1;
        }
        a[++t]={pre[now],nxt},now=nxt;
    }
    now=pos0;
    while(now>0)
    {
        int len=1,nxt;
        while(query_suf(max(now-len,0))==suf[now]) len<<=1;
        nxt=max(now-len,0),len>>=1;
        while(len)
        {
            if(nxt+len<now&&query_suf(nxt+len)!=suf[now]) nxt+=len;
            len>>=1;
        }
        a[++t]={suf[now],nxt},now=nxt;
    }
    // for(int i=0;i<n;i++) cerr<<pre[i]<<" ";
    // cerr<<endl;
    // for(int i=0;i<n;i++) cerr<<suf[i]<<" ";
    // cerr<<endl;
    vector<int> ans(n);
    sort(a+1,a+t+1),a[0].second=pos0;
    int l=pos0,r=pos0,val=1,lst=0;
    for(int i=0;i<=n;i++) if(i==pos0) fa[i]=i+1; else fa[i]=i;
    for(int i=1;i<=t;i++)
    {
        cerr<<a[i].first<<" "<<a[i].second<<endl;
        int nowval=0;
        if(i==t) nowval=n;
        else
        {
            if((a[i].second>pos0)==(a[i+1].second>pos0))
            {
                if(a[i].second>pos0) nowval=pre[a[i].second];
                else nowval=suf[a[i].second];
            }
            else
            {
                if(a[i].second>pos0) nowval=suf[a[lst].second];
                else nowval=pre[a[lst].second];
                lst=i;
            }
        }
        ans[a[i].second]=a[i].first,del(a[i].second);
        l=min(l,a[i].second),r=max(r,a[i].second);
        // cerr<<"val:"<<val<<" "<<nowval<<endl;
        for(int i=val+1;i<nowval;i++)
        {
            // cerr<<"pos:"<<find(l)<<endl;
            ans[find(l)]=i,del(find(l));
        }
        val=nowval;
    }
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
6
4 2 3 5 0 1
*/