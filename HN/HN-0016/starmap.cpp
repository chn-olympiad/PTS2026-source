#include "starmap.h"
#include<iostream>
#include<vector>

using namespace std;

namespace{
int _id,T;
int a[505][505];
}

void init(int c, int t) {
    _id=c,T=t;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)
            a[i][j]=0;
    for(int i=0;i<m;++i)
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    vector<vector<int>>meme;
    vector<int>now;
    auto dfs2=[&](auto&&self,int x,int y){
        // cerr<<x<<' '<<y<<endl;
        if(!y){
            meme.push_back(now);
            return;
        }
        if(x>n)
            return;
        self(self,x+1,y);
        now.push_back(x);
        self(self,x+1,y-1);
        now.pop_back();
    };
    int ans=-1;
    vector<vector<int>>sta,fin;
    auto dfs=[&](auto&&self,int x,int pp,int w){
        if(w>ans){
            ans=w;
            fin=sta;
        }
        if(x>n||!pp)
            return;
        self(self,x+1,pp,w);
        now.clear();
        now.push_back(x);
        meme.clear();
        dfs2(dfs2,x+1,k-1);
        now.pop_back();
        for(auto cur:meme){
            int nw=w;
            for(auto i:cur)
                for(auto j:cur)
                    if(i!=j){
                        if(a[i][j])
                            --nw;
                        else
                            ++nw;
                        a[i][j]^=1;
                    }
            if(nw>w){
                sta.push_back(cur);
                self(self,x+1,pp-1,nw);
                sta.pop_back();
            }
        }
    };
    dfs(dfs,1,p,m);
    report(ans);
    for(auto cur:fin)
        invert(cur);
}