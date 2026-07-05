#include<bits/stdc++.h>
// #define Piv pair<int,vector<int> >
// #define fi first
// #define se second
#include "starmap.h"
using namespace std;
int id;
void init(int c, int t){
    id=c;
    return;
}
const int N=505;
bool g[N][N];
int du[N],K,mxp,nn;
vector<vector<int> > res,can;
// vector<Piv> q;
void dfs(vector<int> now){
    if((int)now.size()==K){
        can.push_back(now);
        return;
    }
    int st=(now.empty()?1:now.back()+1);
    if(st>nn) return;
    for(int i=st;i<=nn;i++){
        now.push_back(i);
        dfs(now);
        now.pop_back();
    }
    return;
}
void chg(vector<int> vec,int &mxa){
    for(int i=0;i<K;i++){
        for(int j=i+1;j<K;j++){
            mxa+=(g[vec[i]][vec[j]]?-1:1);
            g[vec[i]][vec[j]]^=1;g[vec[j]][vec[i]]^=1;
        }
    }
    return;
}
int mxas;
vector<vector<int> > rrr;
void dfs2(int stp,int nw,int mxa){
    if(mxa>mxas){
        mxas=mxa;
        rrr=res;
    }
    if(stp>=mxp) return;
    for(int i=nw;i<(int)can.size();i++){
        chg(can[i],mxa);
        res.push_back(can[i]);
        dfs2(stp+1,nw,mxa);
        chg(can[i],mxa);
        res.push_back(can[i]);
    }
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
    res.clear();can.clear();K=k;nn=n;//q.clear();
    for(int i=0;i<m;i++){
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!g[i][j]) invert(vector<int> {i,j});
            }
        }
    }else if(k==3){
        int ans=m;
        for(int i=1;i<=n;i++){
            int xx=0;
            for(int j=1;j<=n;j++){
                if(!g[i][j]&&i!=j){
                    if(!xx) xx=j;
                    else{
                        ans+=2+(g[xx][j]?-1:1);
                        g[xx][j]^=1;
                        g[xx][i]^=1;
                        g[i][j]^=1;
                        g[i][xx]^=1;
                        g[j][i]^=1;
                        g[j][xx]^=1;
                        res.push_back(vector<int> {i,xx,j});
                        xx=0;
                    }
                }
            }
        }
        report(ans);
        for(auto vec:res){
            invert(vec);
        }
    }else{
        dfs(vector<int> {});
        mxp=n*(n-1)/2;mxas=0;
        dfs2(0,0,m);
        report(mxas);
        for(auto vec:rrr){
            invert(vec);
        }
    }
    return;
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
// g++ grader.cpp starmap.cpp -o starmap -std=c++14 -O2 -Wall