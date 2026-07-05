#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define ll int 
const ll N_ = 30005;
ll ans[N_],C,T;
bool vis[N_];
vector <ll>q;
pair<ll,ll> p[N_];
void init(int c, int t) {
    
    C=c;T=t;
    return;
}
ll find_zero(ll l,ll r)
{
    if(l==r)return l;
    ll mid=l+r>>1,res;
    if(query(l,mid)>0)res=find_zero(l,mid);
    else res=find_zero(mid+1,r);
    return res;
}
ll find_l(ll l,ll r,ll R,ll x)
{
    while(l<r)
    {
        // cout<<l<<" "<<r<<" "<<query((l+r)>>1,R)<<endl;
        ll mid=l+r+1>>1;
        ll val=query(mid,R);
        if(val>x)l=mid;
        else r=mid-1;
    }
    return l;
}
ll find_r(ll l,ll r,ll L,ll x)
{
    while(l<r)
    {
        ll mid=l+r>>1;
        ll val=query(L,mid);
        if(val>x)r=mid;
        else l=mid+1;
    }
    return l;
}   
void clear()
{
    q.clear();
    memset(ans,-1,sizeof(ans));
    memset(vis,0,sizeof(vis));
    memset(p,0,sizeof(p));
}
std::vector<int> perm(int n) {
    // freopen("perm1.in","r",stdin);
    clear();
    ll l,r;
    l=r=find_zero(0,n-1);
    p[0]={l,r};
    vis[0]=1;
    ans[l]=0;
    for(int i=0;i<n;i++)
    {
        if(vis[i])continue;
        if(l!=r)
        {
            ll x=query(l,r);
            if(x>i)
            {
                ll y=l+1;
                for(int j=i;j<x;j++){
                    for(;y<r;y++)
                        if(ans[y]==-1){
                            ans[y]=j;
                            break;
                        }
                    p[j]={l,r},vis[j]=1;
                }
                continue;
            }
        }
        // cout<<l<<" "<<r<<"here"<<endl;
        if(l!=0)
        {
            if(query(0,r)>i)
            {
                ll x=find_l(0,l-1,r,i);
                p[i]={x,x};
                l=x;
                ans[x]=i;
                vis[i]=1;
                continue;    
            }
        }
        // cout<<"there"<<endl;
        if(r!=n-1)
        {
            if(query(l,n-1)>i)
            {
                ll x=find_r(l+1,n-1,l,i);
                p[i]={x,x};
                vis[i]=1;
                r=x;
                ans[x]=i;
                continue;
            }
        }
    }
    for(int i=0;i<n;i++)q.push_back(ans[i]);
    return q;
}