#include "perm.h"
#include<bits/stdc++.h>
const int N=300;
int mex[N][N];
bool iff[N][N],st[N];
bool flag;
int ans[N],anss[N];
void init(int c,int t){
    return;
}
void dfs(int u,int m){
    if(flag)return;
    if(u==m){
        bool a=1;
        bool b[N];
        for(int i=0;i<m;i++){
            for(int j=i;j<m;j++){
                for(int k=0;k<m;k++)b[k]=0;
                for(int k=i;k<=j;k++)b[ans[k]]=1;
                int tmp=m;
                for(int k=0;k<m;k++){
                    if(!b[k]){
                        tmp=k;
                        break;
                    }
                }
                if(tmp!=mex[i][j]){
                    a=0;
                    break;
                }
            }
            if(!a)break;
        }
        if(a){
            for(int i=0;i<m;i++){
                anss[i]=ans[i];
                flag=1;
            }
        }
        return;
    }
    for(int i=0;i<m;i++){
        if(st[i])continue;
        if(!iff[i][u])continue;
        st[i]=1;
        ans[u]=i;
        dfs(u+1,m);
        st[i]=0;
    }
}
std::vector<int> perm(int n){
    flag=0;
    std::vector<int> res;
    res.clear();
    for(int i=0;i<n;i++){
        st[i]=0;
        for(int j=0;j<n;j++)iff[i][j]=1;
    }
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            mex[i][j]=query(i,j);
            for(int k=i;k<=j;k++)iff[mex[i][j]][k]=0;
        }
    }
    dfs(0,n);
    for(int i=0;i<n;i++){
        res.push_back(anss[i]);
    }
    return res;
}