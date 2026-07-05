#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int ds[505];
int a[505][505];
stack<int> ans;
void dfs(int x,int n){
    for(int i=1;i<=n;i++){
        if(!a[x][i]) continue;
        a[x][i]=a[i][x]=0;
        dfs(i,n);
    }
    ans.push(x);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if(k==3){ 
        for(int i=1;i<=n;i++) ds[i]=n-1;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                a[i][j]=i!=j;
            }
        }
        for(int i=0;i<m;i++) ds[u[i]]--,ds[v[i]]--,a[u[i]][v[i]]=a[v[i]][u[i]]=0;
        vector<int> jd;
        for(int i=1;i<=n;i++){
            if(ds[i]&1) jd.push_back(i);
        }
        report(n*(n-1)/2-jd.size()/2);
        for(int i=0;i<jd.size();i+=2){
            int x=jd[i],y=jd[i+1];
            a[x][y]^=1;
            a[y][x]^=1;
        }
        while(!ans.empty()) ans.pop();
        dfs(1,n);
        jd.clear();
        while(!ans.empty()){
            jd.push_back(ans.top());
            ans.pop();
        }
        int l=jd[0],r=jd[1];
        for(int i=2;i<jd.size()-1;i++){
            if(jd[i]!=l){
                vector<int> s;
                s.push_back(l);
                s.push_back(r);
                s.push_back(jd[i]);
                invert(s);
                r=jd[i];
            }else{
                l=jd[i],r=jd[i+1];
                i++;
            }
        }
    }
}
