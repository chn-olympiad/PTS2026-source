#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int tid,lim,n,k;
void init(int c,int t){tid=c;}
int s[510][510];
vector<vector<int>>ans;
void mdf(vector<int>p){
    assert(p.size()==k);
    for(int i=0;i<k;i++)
        for(int j=i+1;j<k;j++)
            s[p[i]][p[j]]^=1,s[p[j]][p[i]]^=1;
    if(lim) ans.push_back(p),lim--;
}
void starmap(int N,int m,int K,int p,std::vector<int>u,std::vector<int>v){
    ans.clear();
    lim=p,n=N,k=K;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            s[i][j]=0;
    for(int i=0;i<m;i++) s[u[i]][v[i]]=s[v[i]][u[i]]=1;
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(!s[i][j])
                    invert({i,j});
        return ;
    }
    K--;
    for(int i=1;i+K<=n;i++){
        vector<int>tmp;
        for(int j=i+1;j<=n;j++)
            if(!s[i][j]) tmp.push_back(j);
        while(tmp.size()>K){
            vector<int>p;
            p.push_back(i);
            for(int j=0;j<K;j++) p.push_back(tmp.back()),tmp.pop_back();
            mdf(p);
        }
        if(K-(int)tmp.size()<(int)tmp.size()){
            int p=n;
            while(tmp.size()<K){
                while(find(tmp.begin(),tmp.end(),p)!=tmp.end()) p--;
                tmp.push_back(p);
            }
            tmp.push_back(i);
            mdf(tmp);
        }
    }
    int rep=0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
            rep+=s[i][j];
    report(rep);
    for(auto u:ans) invert(u);
}
