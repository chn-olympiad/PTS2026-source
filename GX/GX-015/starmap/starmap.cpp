#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505,inf=1e9+5,MAXN=2e5+5;
int a[N][N];
int cnt,lim,nn;
vector<int> pt,res;
int mx=-inf;
int ans1;
vector<int> ans2[MAXN];
void init(int c, int t) {
    return;
}
void dfs(int idx,int dep){
    if(dep==cnt){
        int cnt1=0,cnt0=0;
        for(int u : pt)
            for(int v : pt){
                if(u==v) continue;
                if(a[u][v]) cnt1++;
                else cnt0++;
            }
        cnt1>>=1,cnt0>>=1;
        if(cnt0-cnt1>mx){
            mx=cnt0-cnt1;
            //cout<<"mx="<<mx<<" cnt0="<<cnt0<<" cnt1="<<cnt1<<"\n";
            res=pt;
            // for(int x : res) cout<<x<<" ";
            // cout<<"\n";
        }
        return;
    }
    for(int i=idx+1;i<=nn-(cnt-dep)+1;i++){
        pt.push_back(i);
        dfs(i,dep+1);
        pt.pop_back();
    }
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    nn=n;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)
            a[i][j]=0;
    }
    cnt=k,lim=p;
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=1;
        a[v[i]][u[i]]=1;
    }
    // for(int i=1;i<=n;i++){
    //     for(int j=1;j<=n;j++)
    //         cout<<a[i][j]<<" ";
    //     cout<<"\n";
    // }
    ans1=m;
    int now=0;
    while(lim--){
        mx=-inf;
        pt.clear();
        dfs(0,0);
        if(mx<0) break;
        for(int uu : res)
            for(int vv : res){
                if(uu==vv) continue;
                if(a[uu][vv]) a[uu][vv]=0;
                else a[uu][vv]=1;
            }
        ans1+=mx;
        ans2[++now]=res;
        // cout<<"-----\n";
        // for(int i=1;i<=n;i++){
        //     for(int j=1;j<=n;j++)
        //         cout<<a[i][j]<<" ";
        //     cout<<"\n";
        // }
    }
    report(ans1);
    for(int i=1;i<=now;i++){
        invert(ans2[i]);
        // for(int x : ans2[i])
        //     cout<<x<<" ";
        // cout<<"\n";
    }
}
