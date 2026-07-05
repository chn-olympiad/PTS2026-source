#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int o;
const int N = 1e3+10;

void init(int c,int t){
    o=c;return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    std::vector<int> g[N];
    bitset<N>w[N];
    for(int i=1;i<=n;i++)w[i].reset();
    for(int i=0;i<u.size();i++){
        g[u[i]].push_back(v[i]);
        g[v[i]].push_back(u[i]);
        w[u[i]].set(v[i]);
        w[v[i]].set(u[i]);
    }
    for(int i=1;i<=n;i++)w[i][i]=1;
    int tot=m,al=n*(n-1)/2,t=1,x=1;
    vector<int> ans[N];
    while(al-tot>=k-1&&t<=p){
        bitset<N>vis;vis.reset();
        while(ans[t].size()<k){
            int org=ans[t].size();
            for(int i=1;i<=n;i++){
                if(w[x][i]==0&&vis[i]==0){
                    w[x][i]=1;w[i][x]=1;
                    ans[t].push_back(i);
                    vis[i]=1;
                }
                if(ans[t].size()==k-1)break;
            }
            if(ans[t].size()!=org){
                ans[t].push_back(x);
                vis[x]=1;
            }
            for(int i=0;i<ans[t].size()-1;i++){
                if(w[ans[t][i]].count()!=n){
                    x=ans[t][i];
                    break;
                }
            } 
        }
        t++;
        tot+=k-1;
    }
    if(t-1==p){
        report(tot);
        for(int i=1;i<t;i++)invert(ans[i]);
        return;
    }
    if(al-tot<=k-1-al+tot){
        report(tot);
        for(int i=1;i<t;i++)invert(ans[i]);
    }else{
        bitset<N>vis;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(w[i][j]==0&&vis[i]==0&&vis[j]==0){
                    ans[t].push_back(i);
                    ans[t].push_back(j);
                    vis[i]=1;vis[j]=1;
                }
            }
        }
        while(ans[t].size()<k){
            for(int i=1;i<=n;i++){
                if(!vis[i]){
                    vis[i]=1;
                    ans[t].push_back(i);
                }
                if(ans[t].size()==k)break;
            }
        }
        report(2*al-k+1-tot);
        for(int i=1;i<t;i++)invert(ans[i]);
    }
}