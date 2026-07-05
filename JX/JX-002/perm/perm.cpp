#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
    return ;
}
int qry[12][12],a[12],g[12];
bool stop,mem[12];
void dfs(int k,int n){
    if(stop)return ;
    if(k==n){
        bool flg=1;
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                int minv=n+100;
                for(int k=0;k<i;k++)minv=min(minv,a[k]);
                for(int k=j+1;k<n;k++)minv=min(minv,a[k]);
                if(minv!=qry[i][j]){
                    flg=0;
                    break;
                }
            }
        }
        if(flg){
            for(int i=1;i<n-1;i++)g[i]=a[i];
            stop=1;
        }
    }
    else{
        for(int i=0;i<n;i++){
            if(!mem[i]){
                a[k]=i;
                mem[i]=1;
                dfs(k+1,n);
                mem[i]=0;
            }
        }
    }
}
std::vector<int> perm(int n){
    if(n<=11){
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++)qry[i][j]=query(i,j);
        }
        a[0]=g[0]=qry[1][n-1],a[n-1]=g[n-1]=qry[0][n-2];
        stop=0;
        for(int i=0;i<n;i++)mem[i]=0;
        dfs(1,n-1);
        std::vector<int> res;
        for(int i=0;i<n;i++)res.push_back(g[i]);
        return res;
    }
    else{
        int ans[n+5],tmp=n;
        bool memo[n+5];
        for(int i=0;i<n;i++)memo[i]=0;
        for(int i=0;i<n-1;i++){
            int x=query(i+1,n-1);
            if(i==0||x<ans[i-1])ans[i]=x,memo[x]=1;
            else{
                tmp=i;
                break;
            }
        }
        for(int i=n-1;i>tmp;i--){
            int x=query(0,i-1);
            if(i==n-1||x<ans[i+1])ans[i]=x,memo[x]=1;
            else{
                break;
            }
        }
        for(int i=0;i<n;i++){
            if(!memo[i]){
                ans[tmp]=i;
                break;
            }
        }
        std::vector<int> res;
        for(int i=0;i<n;i++)res.push_back(ans[i]);
        return res;
    }
}