#include "starmap.h"
#include<bits/stdc++.h>
#define pbk push_back
using namespace std;
const int N=505;
int n,wst;
void init(int c, int t) {
    wst=c;
    return;
}
vector<int>adj[N];
void del(int u,int v){
    if(u==v)cerr<<"???"<<'\n';
    bool flag1=0,flag2=0;
    for(auto it=adj[u].begin();it!=adj[u].end();it++){
        if((*it)==v){
            flag1=1;
            adj[u].erase(it);
            break;
        }
    }
    for(auto it=adj[v].begin();it!=adj[v].end();it++){
        if((*it)==u){
            flag2=1;
            adj[v].erase(it);
            break;
        }
    }
    if(flag1==0||flag2==0){
        cerr<<"~~"<<u<<" "<<v<<'\n';
    }
}
void add(int u,int v){
    //cerr<<"!!"<<u<<" "<<v<<'\n';
    int flag=0;
    for(int w:adj[u])
        if(w==v)flag=1;
    if(flag){
        del(u,v);
        return;
    }
    if(adj[u].size()==0||adj[v].size()==0){
        adj[u].pbk(v);
        adj[v].pbk(u);
        return;
    }
    for(int w1:adj[u])for(int w2:adj[v]){
        if(w1!=w2){
            //cout<<"!"<<'\n';
            del(u,w1);del(v,w2);
            add(w1,w2);
            return;
        }
    }
    adj[u].pbk(v);
    adj[v].pbk(u);
}
map<pair<int,int>,int>mp;
void starmap(int n, int m, int k, int limit, vector<int> u,vector<int> v){
    if(k%2==0){
        int tt=n*(n-1)/2-m;
        if(tt%2==1&&k*(k-1)%2==0)report(n*(n-1)/2-1);
        else report(n*(n-1)/2);
        return;
    }
    for(int it=1;it<=m;it++){
        int uu=u[it-1],vv=v[it-1];
        mp[{uu,vv}]=1;
        mp[{vv,uu}]=1;
    }
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++)if(mp[{i,j}]==0)add(i,j);
    }
    int ans=0,tt=0,t2=0;
    for(int i=1;i<=n;i++){
        if(adj[i].size()>=2&&adj[adj[i][0]].size()>=2){
            cerr<<"-"<<i<<" "<<adj[i][0]<<" "<<adj[i][1]<<" "<<adj[i].size()<<" "<<adj[adj[i][0]].size()<<" "<<adj[adj[i][1]].size()<<'\n';
            t2++;
            continue;
        }
        ans+=adj[i].size();
        tt+=adj[i].size()/2;
    }
    ans/=2;ans-=tt*2;
    cerr<<"!!"<<ans<<" "<<tt<<'\n';
    if(t2%3!=0)cerr<<"~~"<<'\n';
    t2/=3;t2%=2;
    cerr<<t2<<'\n';
    if(t2){
        if(ans>0)ans--,tt+=2;
        else if(tt>0)tt--,ans++;
        else ans+=3;
    }
    int cnt=tt/2;
    ans+=cnt*2;
    tt%=2;
    //if(ans%2!=0)cerr<<"~~~"<<'\n';
    mp.clear();
    for(int i=1;i<=n;i++)adj[i].clear();
    //cerr<<n*(n-1)/2-ans-tt*2<<'\n';
    report(n*(n-1)/2-ans-tt*2);
}
