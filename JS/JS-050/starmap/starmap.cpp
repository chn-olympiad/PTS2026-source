#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int read(){
    char ch=getchar();
    int n=0,f=1;
    while(!isdigit(ch)){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        n=n*10+ch-'0';
        ch=getchar();
    }
    return n*f;
}
void init(int c,int t){

}
bool e[505][505];
int n,m,k,p;mt19937 rr(time(0));
void starmap(int _n,int _m,int _k,int _p,vector<int> _u,vector<int> _v){
    n=_n,m=_m,k=_k,p=_p;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=0;
    for(int i=0;i<m;i++)e[_u[i]][_v[i]]=e[_v[i]][_u[i]]=1;
    int now=m;
    int ans=m;
    vector<vector<int>> cur,res;
    vector<int> msk;
    for(int i=0;i<(1<<n);i++)if(__builtin_popcount(i)==k)msk.push_back(i);
    for(int _=1;_<=20;_++){
    now=m;cur.clear();
    mt19937 rnd(rr());
    for(double T=10000.00;T>1e-2;T*=0.9997){
        int ch=msk[rnd()%(int)msk.size()];
        int delta=k*(k-1)/2;
        vector<int> tmp;
        for(int i=0;i<n;i++)if(ch&(1<<i))tmp.push_back(i+1);
        for(int i=0;i<(int)tmp.size();i++){
            for(int j=i+1;j<(int)tmp.size();j++){
                if(e[tmp[i]][tmp[j]]){
                    delta-=2;
                }
            }
        }
        if(exp(delta*1.00/T)>0.05){
            now+=delta;cur.push_back(tmp);
            for(int i=0;i<(int)tmp.size();i++){
                for(int j=i+1;j<(int)tmp.size();j++){
                    e[tmp[i]][tmp[j]]^=1,e[tmp[j]][tmp[i]]^=1;
                }
            }
            if(now>ans){
                ans=now,res=cur;
            }
        }
    }
    }
    //cerr<<ans<<"\n";
    report(ans);
    map<vector<int>,int> mp;
    for(auto v:res)mp[v]++;
    res.clear();
    for(auto v:mp)if(v.second&1)res.push_back(v.first);
    if(res.size()<=_p){
        for(auto v:res)invert(v);
    }
}
/*
g++ grader_starmap.cpp starmap.cpp -o starmap -std=gnu++14 -O2
time ./starmap
*/