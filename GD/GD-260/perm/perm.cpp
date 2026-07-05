#include<bits/stdc++.h>
#include"perm.h"
#define PII pair<int,int>
#define ll long long
using namespace std;
const int N=3e4+5;
bool type;
void init(int c,int t){type=(c==9||c==10);}
unordered_map<ll,bool>flg;
unordered_map<ll,int>val;
int ask(int n,int l,int r)
{
    if(l==1&&r==n)return n;
    ll id=l*100000ll+r;
    l--,r--;
    if(flg[id])return val[id];
    flg[id]=true,val[id]=query(l,r);
    return val[id];
}
PII a[N];
bool exi[N],tag[N];
int ans[N];
void update(int l,int r,int pos,int val,int&lst)
{
    if(pos!=-1)exi[lst]=tag[pos]=true,ans[pos]=lst++;
    for(;lst<val;lst++)
    {
        if(l+1>r-1)continue;
        if(a[lst].first==0)a[lst]={l+1,r-1};
        else a[lst].first=max(a[lst].first,l+1),a[lst].second=min(a[lst].second,r-1);
    }
}
priority_queue<PII,vector<PII>,greater<PII>>heap;
vector<int>res;
vector<PII>arr[N];
vector<int>perm(int n)
{
    if(type)
    {
        exi[0]=tag[1]=true;
        for(int i=2,p=1,lst=1;i<=n;i++)
        {
            int ret=ask(n,1,i);
            if(ret!=lst)update(p,i,i,ret,lst),p=i;
        }
    }
    else
    {
        int l=0,r=n+1;
        while(l+1<r)
        {
            int mid=(l+r)>>1,ret=ask(n,1,mid);
            if(ret==0)l=mid;
            else r=mid;
        }
        int pos=r,lst=1;
        exi[0]=tag[pos]=true;
        if(ask(n,pos,n)!=1)update(pos,n,-1,ask(n,pos,n),lst);
        for(int now=pos;;)
        {
            l=0,r=now;
            while(l+1<r)
            {
                int mid=(l+r)>>1,ret=ask(n,mid,n);
                if(ret==lst)r=mid;
                else l=mid;
            }
            if(!l)break;
            update(l,n,l,ask(n,l,n),lst),now=l;
        }
        lst=1;
        if(ask(n,1,pos)!=1)update(1,pos,-1,ask(n,1,pos),lst);
        for(int now=pos;;)
        {
            l=now,r=n+1;
            while(l+1<r)
            {
                int mid=(l+r)>>1,ret=ask(n,1,mid);
                if(ret==lst)l=mid;
                else r=mid;
            }
            if(r==n+1)break;
            update(1,r,r,ask(n,1,r),lst),now=r;
        }
    }
    for(int i=0;i<n;i++)arr[a[i].first].emplace_back(make_pair(a[i].second,i));
    res.clear();
    for(int i=1,odd=0;i<=n;i++)
    {
        for(auto j:arr[i])
            if(!exi[j.second])heap.push(j);
        if(!tag[i])
        {
            int now=heap.top().second;
            heap.pop(),ans[i]=now,exi[now]=true;
        }
        res.emplace_back(ans[i]);
    }
    for(int i=0;i<=n;i++)tag[i]=exi[i]=false,ans[i]=0,a[i]={0,0},arr[i].clear();
    flg.clear(),val.clear();
    while(!heap.empty())heap.pop();
    return res;
}