#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int C,K,N;
void init(int c, int t) {
    freopen("starmap.in","r",stdin);
    freopen("starmap.out","w",stdout);
    C=c;
    return;
}
int a[505][505];
vector<vector<int>> ans;
bool check(vector<int> x){
    int sum=0;
    for(int i=0;i<x.size();i++){
        for(int j=i+1;j<x.size();j++){
            sum+=(a[x[i]][x[j]]==0?1:-1);
        }
    }return (sum>0);
}
void dfs(int u,int sum,vector<int> x){
    if(sum==K+1){
        if(check(x)){
            for(int i=0;i<x.size();i++){
                for(int j=0;j<x.size();j++){
                    a[x[i]][x[j]]^=1;
                }
            }ans.push_back(x);
        }
        return;
    }
    for(int i=u+1;i<=N;i++){
        x.push_back(i);
        dfs(i,sum+1,x);
        x.pop_back();
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    N=n;
    K=k;
    ans.clear();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            a[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    }
    
    for(int t=1;t<=5;t++){
        if(C==1||C==2){
            vector<int> x;
            dfs(0,1,x);
            continue;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<i;j++){
                for(int k=1;k<j;k++){
                    if(a[i][j]+a[j][k]+a[k][i]<=1){
                        ans.push_back(vector<int>{i,j,k});
                        a[i][j]^=1,a[j][i]^=1;
                        a[j][k]^=1,a[k][j]^=1;
                        a[k][i]^=1,a[i][k]^=1;
                    }
                }
            }
        }
    }
   
    int sum=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++){
            sum+=a[i][j];
        }
    }report(sum);
    if(ans.size()<=p){
        for(int i=0;i<ans.size();i++){
            invert(ans[i]);
        }
    }
    
}
