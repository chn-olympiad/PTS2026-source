#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=2e3+5;
int a[N][N],nn,aa[N],bb[N][N],mx[N],sm,tong[N];
vector<int>ans;
int mex(int sm){
    sort(mx,mx+sm);
    sm=unique(mx,mx+sm)-mx;
    for(int i=0;i<sm;++i)
        if(mx[i]!=i)return i;
    return sm;
}
void dfs(int x){
    if(x==nn){
        for(int i=0;i<nn;++i)
        for(int j=i;j<nn;++j){
            int sm=j-i+1;
            for(int k=0;k<sm;++k)mx[k]=aa[i+k];
            if(mex(sm)!=a[i][j])return ;
        }
        for(int i=0;i<nn;++i)
            ans.push_back(aa[i]);
        return ;
    }
    for(int i=0;i<nn;++i)
        if(!bb[x][i]&&!tong[i]){
            aa[x]=i,tong[i]=1,dfs(x+1),tong[i]=0;
            if(ans.size())return ;
        }
}
vector<int> perm(int n) {
    nn=n;ans.clear();
    for(int i=0;i<n;++i)
        for(int j=0;j<n;++j)bb[i][j]=0;
    for(int i=0;i<n;++i)
        for(int j=i;j<n;++j){
            a[i][j]=query(i,j);
            for(int k=i;k<=j;++k)
            bb[k][a[i][j]]=1;
        }
    dfs(0);
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static