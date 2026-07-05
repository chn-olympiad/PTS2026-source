#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include "starmap.h"
using namespace std;

void init(int c,int t){
    ;
}

const int N=505;

bool is[N][N];
vector<int> cv[3000000],ansv[N*N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) is[i][j]=false;
    for(int i=0;i<m;++i){
        if(u[i]<v[i]) is[u[i]][v[i]]^=1;
        else is[v[i]][u[i]]^=1;
    }
    int ans=m,aid=-1,cans=m;
    vector<int> t;
    for(int i=1;i<=n;++i) t.push_back(i);
    int cnt=0;
    double d=k*k/2;
    for(int i=0;cnt<=15000000/max(n,k*k);++i){
        ++cnt;
        int _cans=cans;
        random_shuffle(t.begin(),t.end());
        cv[i].clear();
        for(int j=0;j<k;++j) cv[i].push_back(t[j]);
        for(int l=0;l<k;++l){
            for(int j=l+1;j<k;++j){
                int u=cv[i][l],v=cv[i][j];
                if(u>v) swap(u,v);
                cans-=is[u][v];
                is[u][v]^=1;
                cans+=is[u][v];
            }
        }if(i>=p){
            for(int l=0;l<k;++l){
                for(int j=l+1;j<k;++j){
                    int u=cv[i-p][l],v=cv[i-p][j];
                    if(u>v) swap(u,v);
                    cans-=is[u][v];
                    is[u][v]^=1;
                    cans+=is[u][v];
                }
            }
        }if(cans>ans){
            ans=cans;
            aid=i;
            for(int i=max(0,aid-p+1);i<=aid;++i){
                ansv[i-max(0,aid-p+1)]=cv[i];
            }ansv[aid-max(0,aid-p+1)+1].clear();
        }else if(cans<_cans-d){
            for(int l=0;l<k;++l){
                for(int j=l+1;j<k;++j){
                    int u=cv[i][l],v=cv[i][j];
                    if(u>v) swap(u,v);
                    cans-=is[u][v];
                    is[u][v]^=1;
                    cans+=is[u][v];
                }
            }if(i>=p){
                for(int l=0;l<k;++l){
                    for(int j=l+1;j<k;++j){
                        int u=cv[i-p][l],v=cv[i-p][j];
                        if(u>v) swap(u,v);
                        cans-=is[u][v];
                        is[u][v]^=1;
                        cans+=is[u][v];
                    }
                }
            }--i;
        }d*=0.995;
        if(cnt%30000==0) d=k*k/2;
        //cout<<i<<' '<<cans<<' '<<ans<<'\n';
        //for(int j=0;j<k;++j) cout<<cv[i][j]<<' ';
        //cout<<'\n';
        //for(int i=1;i<=n;++i) {for(int j=1;j<=n;++j) cout<<is[i][j]<<' ';cout<<'\n';}cout<<'\n';
    }

    report(ans);
    //cout<<"=====> "<<aid<<' '<<ans<<' '<<p<<' '<<k<<'\n';
    for(int i=0;i<p;++i){
        if(!ansv[i].size()) break;
        invert(ansv[i]);
        //for(int j=0;j<k;++j) cout<<cv[i][j]<<' ';
        //cout<<'\n';
    }
}


