#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int myN=505;
bitset<myN> mp[myN];
struct node{
    vector<int> id;
    int delta;
    bool operator<(const node& x)const{
        return this->delta<x.delta;
    }
};
vector<vector<int> > ans;
priority_queue<node> de;
void dfs(int now,vector<int> mv,int k,int n){
    if(now==k){
        int tot=0;
        for(auto x:mv){
            for(auto y:mv){
                if(x==y)continue;
                if(mp[x][y])tot--;
                else tot++;
            }
        }
        if(tot>0)
        de.push(node{mv,tot});
        return;
    }
    int ls=now?mv[now-1]:0;
    for(int i=ls+1;i<=n;i++){
        mv.push_back(i);
        dfs(now+1,mv,k,n);
        mv.pop_back();
    }
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            mp[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        int uu=u[i],vv=v[i];
        mp[uu][vv]=mp[vv][uu]=1;
    }
    int cnt=0;
    //init
    ans.clear();
    while(de.size())de.pop();

    while(cnt!=p){
        dfs(0,vector<int>(0),k,n);
        bool vis[myN];
        for(int i=1;i<=n;i++)vis[i]=false;
        int tot=0;
        while(de.size()&&(cnt+tot)!=p){
            node t=de.top();
            de.pop();
            if(t.delta<=0)continue;
            bool chong=false;
            for(auto x:t.id){
                if(vis[x]){
                    chong=true;
                    break;
                }
            }
            if(chong)continue;
            for(auto x:t.id)vis[x]=true;
            for(auto x:t.id){
                for(auto y:t.id){
                    if(x==y)continue;
                    mp[x][y]=mp[x][y]^1;
                }
            }
            tot++;
            ans.push_back(t.id);
        }
        while(de.size())de.pop();
        if(tot==0)break;
        cnt+=tot;
    }
    int maxx=0;
    for(int i=1;i<=n;i++)maxx+=mp[i].count();
    maxx=maxx/2;
    report(maxx);
    for(auto x:ans){
        invert(x);
    }
    return;
}
