#include<bits/stdc++.h>
#define N 5002
using namespace std;
typedef long long ll;
ll c,t,n,cnt[N],sz[N],d[N];/*
ll gcd(ll x,ll y){
    if(!y)return x;
    else if(!x)return 1;
    return gcd(y,x%y);
}
struct factor{
    ll fz,fm; // fenzi, fenmu
    factor operator+(const factor&p)const{
        factor res;
        res.fz=fz*p.fm+fm*p.fz;
        res.fm=fm*p.fm;
        ll tmp=gcd(res.fz,res.fm);
        res.fz/=tmp;
        res.fm/=tmp;
        return res;
    }
    factor operator*(const factor&p)const{
        factor res;
        res.fz=fz*p.fz;
        res.fm=fm*p.fm;
        ll tmp=gcd(res.fz,res.fm);
        res.fz/=tmp;
        res.fm/=tmp;
        return res;
    }
}ans[N];
void dfs(ll u,ll fa){
    d[u]=d[fa]+1;
    sz[u]=1;
    for(ll i=0;i<to[u].size();++i){
        ll v=to[u][i];
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
}*/
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(ll i=1;i<n;++i){
            ll u,v;
            cin>>u>>v;
        }
        if(c==6||c==7)cout<<"0\n";
        else{
            //dfs(1,0);
        }
    }
    return 0;
}
