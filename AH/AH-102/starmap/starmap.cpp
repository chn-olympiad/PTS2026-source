#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tid,du[505];
set<int> s[505];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    memset(du,0,sizeof(du));
    for(int i=1;i<=n;i++){
        s[i].clear();
        for(int j=1;j<=n;j++){
            if(i!=j) s[i].insert(j);
        }
    }
    for(int i=0;i<m;i++){
        du[u[i]]++;
        du[v[i]]++;
        s[u[i]].erase(v[i]);
        s[v[i]].erase(u[i]);
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        ans+=(n-1-du[i])%2;
    }
    report(n*(n-1)/2-ans/2);
    vector<int> tmp;
    while(p){
        bool ok=0;
        for(int j=1;j<=n;j++){
            if(du[j]<n-2){
                for(auto it=s[j].begin();p&&it!=s[j].end()&&next(it)!=s[j].end();){
                    tmp.clear();
                    du[j]+=2;
                    tmp.push_back(j);
                    tmp.push_back(*it);
                    tmp.push_back(*next(it));
                    s[*it].erase(j);
                    s[*next(it)].erase(j);
                    auto w=s[*it].lower_bound(*next(it));
                    if(w!=s[*it].end()&&*w==*next(it)){
                        s[*it].erase(w);
                        s[*next(it)].erase(*it);
                        du[*it]+=2;
                        du[*next(it)]+=2;
                    }
                    else{
                        s[*it].insert(*next(it));
                        s[*next(it)].insert(*it);
                    }
                    it=s[j].erase(it);
                    it=s[j].erase(it);
                    invert(tmp);
                    p--;
                }
                ok=1;
            }
        }
        if(!ok) break;
    }
}
void init(int c,int t){
    tid=t;
    return;
}