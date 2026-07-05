#include "starmap.h"
#include<bits/stdc++.h>
#define pr pair<int,int>
#define mk make_pair
#define pb push_back
using namespace std;
void init(int c, int t) {
    return;
}
const int N=505;
int n,m,k,p,d[N],ans;
set<int> s[N];
bool mp[N][N];
set<pr> q;
vector<vector<int> > res;
void rev(int u,int v){
    q.erase(mk(d[u],u)),q.erase(mk(d[v],v));
    if(mp[u][v]){
        ans++;
        mp[u][v]=mp[v][u]=0;
        s[u].erase(v),s[v].erase(u);
        d[u]--,d[v]--;
    }
    else{
        ans--;
        mp[u][v]=mp[v][u]=1;
        s[u].insert(v),s[v].insert(u);
        d[u]++,d[v]++;
    }
    q.insert(mk(d[u],u)),q.insert(mk(d[v],v));
}
namespace sub0{
    void wk(){
        res.clear();
        while(!q.empty()){
            pr now=*q.rbegin();
            if(!now.first) break;
            int u=now.second,v=*s[u].begin();
            res.push_back(vector<int>{u,v});
            rev(u,v);
        }
        report(ans);
        for(int l=res.size(),i=0;i<l;++i) invert(res[i]);
    }
}
namespace sub1{
    void wk(){
        res.clear();
        while(!q.empty()){
            pr now=*q.rbegin();
            if(now.first==1) break;
            int u=now.second,v1=*s[u].begin(),v2=*s[u].rbegin();
            res.push_back(vector<int>{u,v1,v2});
            rev(u,v1),rev(u,v2),rev(v1,v2);
        }
        report(ans);
        for(int l=res.size(),i=0;i<l;++i) invert(res[i]);
    }
}
vector<int> gen(int a,int b,int c,int d){
    vector<int> res;
    for(int i=1,nn=k-2;i<=n&&nn;++i){
        if(i==a||i==b||i==c||i==d) continue;
        res.push_back(i);nn--;
    }
    return res;
}
void ch(int a,int b,int c,int D_){
    // printf("%d ",d[a]);
    int d=D_;
    // printf("%d %d %d %d\n",a,b,c,d);
    vector<int> tmp=gen(a,b,c,d),A=tmp,B=tmp,C=tmp,D=tmp;
    A.pb(a),A.pb(b);B.pb(c),B.pb(b);
    C.pb(a),C.pb(d);D.pb(c),B.pb(d);
    res.pb(A),res.pb(B);
    res.pb(C),res.pb(D);
    rev(a,b),rev(b,c),rev(c,d),rev(a,d);
}
void starmap(int n_, int m_, int k_, int p_, vector<int> u,vector<int> v) {
    n=n_,m=m_,k=k_,p=p_,ans=m;
    res.clear();
    for(int i=1;i<=n;++i){
        s[i].clear();d[i]=0;
        for(int j=1;j<=n;++j) mp[i][j]=1,s[i].insert(j),d[i]++;
        s[i].erase(i),d[i]--;
    }
    for(int i=0;i<m;++i){
        s[u[i]].erase(v[i]),s[v[i]].erase(u[i]);
        d[u[i]]--,d[v[i]]--;
        mp[u[i]][v[i]]=mp[v[i]][u[i]]=0;
    }
    q.clear();
    for(int i=1;i<=n;++i) q.insert(mk(d[i],i));
    if(k==2){sub0::wk();return;}
    if(k==3){sub1::wk();return;}
    while(!q.empty()){
        pr now=*q.rbegin();
        int u,a,b,v,c,d;
        if(now.first>=4){
            u=v=now.second;
            auto it=s[u].begin();
            a=*it,it++,b=*it,it++,c=*it,it++,d=*it,it++;
            ch(u,c,a,d),ch(u,a,d,b);
            continue;
        }
        auto it=q.end();it--;
        if(it==q.begin()) break;
        it--;if((*it).first<2) break;
        u=now.second,v=(*it).second;
        a=*s[u].begin(),b=*s[u].rbegin();
        c=*s[v].begin(),d=*s[v].rbegin();
        if((v==a||v==b)&&(u==c||u==d)){ch(a^b^v,u,v,c^d^u);continue;}
        if(b==d) swap(a,b),swap(c,d);
        if(a==d) swap(c,d);
        if(b==c) swap(a,b);
        if(a==c) ch(u,a,v,d);
        else ch(u,a,c,b),ch(b,c,v,d);
    }
    report(ans);
    for(int l=res.size(),i=0;i<l;++i) invert(res[i]);
}
