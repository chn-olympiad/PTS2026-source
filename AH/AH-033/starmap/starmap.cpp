#include<bits/stdc++.h>
#include "starmap.h"
#define OpenFile(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
using namespace std;
constexpr int N=505;
set<int>g[N];
struct Node{
    int id,deg,rand;
    Node(int a,int b,int c):id(a),deg(b),rand(c){}
    bool operator>(const Node&tmp)const{
        return (deg!=tmp.deg?deg>tmp.deg:rand>tmp.rand);
    }
};
void init(int t,int c){return;}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    vector<int>deg(n+1,0),star,opt[N*N];
    int ans=m,now=0,cnt=0,tmp=0;
    rep(i,0,m-1){
        g[u[i]].insert(v[i]);
        g[v[i]].insert(u[i]);
        ++deg[u[i]],++deg[v[i]];
    }priority_queue<Node,vector<Node>,greater<Node>>q;
    mt19937 rd(time(NULL));
    rep(i,1,n)q.push(Node(i,deg[i],rd()));
    while(1){
        star.clear(),now=0;
        rep(_,1,k){
            star.emplace_back(q.top().id);
            q.pop();
        }rep(i,0,star.size()-1)
            rep(j,i+1,star.size()-1)
                if(g[star[i]].count(star[j])){g[star[i]].erase(star[j]);g[star[j]].erase(star[i]);}
                else{g[star[i]].insert(star[j]);g[star[j]].insert(star[i]);}
        rep(i,1,n)now+=(deg[i]=g[i].size());
        now>>=1;
        if(now<ans){
            rep(i,0,star.size()-1)
                rep(j,i+1,star.size()-1)
                    if(g[star[i]].count(star[j])){g[star[i]].erase(star[j]);g[star[j]].erase(star[i]);}
                    else{g[star[i]].insert(star[j]);g[star[j]].insert(star[i]);}
            if(++tmp>100)break;
        }else ans=now,opt[++cnt]=star;
        q=priority_queue<Node,vector<Node>,greater<Node>>();
        rep(i,1,n)q.push(Node(i,deg[i],rd()));
    }report(ans);
    rep(i,1,cnt)invert(opt[i]);
}
