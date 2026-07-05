#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
typedef int ll;
const ll N=3e4+10;
ll b,p[N],q[N],k;
void init(ll c,ll t){b=c;}
ll x(ll l,ll r){
    if(l==0&&r==k-1) return k;
    return query(l,r);
}
vector<ll> perm(ll n){
    ll l=0,r=n-1,f=0,g=0; k=n;
    memset(p,-1,sizeof(p));
    if(b==9||b==10) l=r=0;
    while(l<r){
        ll m=l+r>>1;
        if(x(l,m)) r=m;
        else l=m+1;
    }
    vector<ll> a; a.resize(n);
    ll R=x(0,l); a[l]=0;
    ll L=R<2?x(l,n-1):1;
    for(ll i=l+1;i<n;i++){
        ll t=x(0,i);
        if(t!=R) p[R]=i,R=t;
    }
    for(ll i=l-1;i>=0;i--){
        ll t=x(i,n-1);
        if(t!=L) p[L]=i,L=t;
    }
    for(ll i=1;i<n;i++){
        if(p[i]<0)
        {a[q[++g]]=i; continue;}
        a[p[i]]=i;
        if(p[i]<l){
            for(ll j=p[i]+1;j<l;j++)
            q[++f]=j; l=p[i];
        }else{
            for(ll j=r+1;j<p[i];j++)
            q[++f]=j; r=p[i];
        }
    }
    return a;
}
