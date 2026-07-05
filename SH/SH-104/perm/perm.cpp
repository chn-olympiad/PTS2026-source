#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
void init(int c, int t) {
    return;
}
struct node{
    ll x,l,r;
};
bool cmp(node a,node b){
    return a.r-a.l+1<b.r-b.l+1;
}
pair<ll,ll> mn[500005];
void push_up(ll x){
    if(mn[x*2].second<=mn[x*2+1].second)
        mn[x]=mn[x*2];
    else
        mn[x]=mn[x*2+1];
}
void build(ll x,ll l,ll r){
    if(l==r){
        mn[x]={l,-1};
        return;
    }
    ll mid=(l+r)/2;
    build(x*2,l,mid);
    build(x*2+1,mid+1,r);
    push_up(x);
}
void modify(ll x,ll l,ll r,ll y,ll k){
    if(l==r){
        mn[x]={l,k};
        return;
    }
    ll mid=(l+r)/2;
    if(mid>=y)
        modify(x*2,l,mid,y,k);
    else
        modify(x*2+1,mid+1,r,y,k);
    push_up(x);
}
pair<ll,ll> fp(ll x,ll l,ll r,ll L,ll R){
    if(l>=L&&r<=R){
        return mn[x];
    }
    ll mid=(l+r)/2;
    pair<ll,ll> t1={0,0},t2={0,0};
    if(mid>=L)
        t1 = fp(x*2,l,mid,L,R);
    if(mid+1<=R)
        t2 = fp(x*2+1,mid+1,r,L,R);
    if(t1.second==-1)return t1;
    if(t2.second==-1) return t2;
    return {-1,0};
}
ll ff(ll x,ll l,ll r){
    if(l==r){
        return l;
    }
    ll mid=(l+r)/2;
    if(query(l,mid)!=0)return ff(x*2,l,mid);
    else return ff(x*2+1,mid+1,r);
}
vector<int> perm(int n) {
    vector<int> v;
    vector<node>pos;
    for(ll i=0;i<n;i++){
        v.push_back(-1);
    }
    build(1,0,n-1);
    ll l=0,r=n-1;
    l=r=ff(1,0,n-1);
    v[l]=0;
    modify(1,0,n-1,l,0);
    ll pre=1,preq=1;
    while(l!=0||r!=n-1){
        ll flag=0;
        ll L=0,R=l-1,mid,pp=-1,pq=-1;
        while(L<=R){
            mid=(L+R)/2;
            ll tmp=query(mid,r);
            if(tmp!=preq){
                pq=tmp;
                L=mid+1;
                pp=mid;
            }else{
                R=mid-1;
            }
        }
        if(pp!=-1){
            modify(1,0,n-1,pp,pre);
            v[pp]=pre;
            for(ll j=pre+1;j<pq;j++){
                pos.push_back({j,pp+1,r-1});
            }
            flag=1;
            l=pp,preq=pq,pre=pq;
        }
        /*for(ll i=l-1;i>=0;i--){
            ll t=query(i,r);
            if(t!=preq){
                modify(1,0,n-1,i,pre);
                v[i]=pre;
                for(ll j=pre+1;j<t;j++){
                    pos.push_back({j,i+1,r-1});
                }
                flag=1;
                l=i,preq=t,pre=t;
                break;
            }
        }*/
        if(flag==1)continue;
        L=r+1,R=n-1,mid=0,pp=-1,pq=-1;
        while(L<=R){
            mid=(L+R)/2;
            ll tmp=query(l,mid);
            if(tmp!=preq){
                pq=tmp;
                R=mid-1;
                pp=mid;
            }else{
                L=mid+1;
            }
        }
        if(pp!=-1){
            modify(1,0,n-1,pp,pre);
            v[pp]=pre;
            for(ll j=pre+1;j<pq;j++){
                pos.push_back({j,l+1,pp-1});
            }
            flag=1;
            r=pp,preq=pq,pre=pq;
        }
        /*for(ll i=r+1;i<n;i++){
            ll t=query(l,i);
            if(t!=preq){
                modify(1,0,n-1,i,pre);
                v[i]=pre;
                for(ll j=pre+1;j<t;j++){
                    pos.push_back({j,l+1,i-1});
                }
                flag=1;
                r=i,preq=t,pre=t;
                break;
            }
        }*/
    }
    sort(pos.begin(),pos.end(),cmp);
    for(auto i:pos){
        auto p=fp(1,0,n-1,i.l,i.r);
        v[p.first]=i.x;
        modify(1,0,n-1,p.first,i.x);
    }
    return v;
}
