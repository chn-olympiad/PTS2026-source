#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define int long long

void init(int c,int t){
    return ;
}

vector <int> q;
int a[15][15];
int res[30005];
bool used[15];

void dfs(int g[],int num,int n){
    if(num==n){
        bool flag=1;
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                bool vis[n+5];
                memset(vis,0,sizeof vis);
                for(int k=i;k<=j;k++){
                    vis[g[k]]=1;
                }
                int tmp=0;
                for(int k=0;k<=n;k++){
                    if(vis[k]==0){
                        tmp=k;
                        break;
                    }
                }
                if(tmp!=a[i][j]){
                    flag=0;
                    break;
                }
            }
            if(flag==0) break;
        }
        if(flag==1){
            for(int i=0;i<n;i++){
                res[i]=g[i];
            }
        }
        return ;
    }
    for(int i=0;i<n;i++){
        if(used[i]==0){
            used[i]=1;
            g[num]=i;
            dfs(g,num+1,n);
            used[i]=0;
        }
    }
    return ;
}

vector <int> perm(int n){
    q.clear();
    memset(res,0,sizeof res);
    memset(a,0,sizeof a);
    memset(used,0,sizeof used);
    if(n<=10){
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                a[i][j]=query(i,j);
            }
        }
        int tmp[n+5];memset(tmp,0,sizeof tmp);
        dfs(tmp,0,n);
        for(int i=0;i<n;i++){
            q.push_back(res[i]);
        }
    }
    else{
        int l=0,r=0;
        for(int i=0;i<n;i++){
            if(query(i,i)==1){
                l=i,r=i;
                break;
            }
        }
        res[l]=0;
        int cnt=1;
        while(l!=0 or r!=n-1){
            if(l>0 and query(l-1,r)==cnt+1){
                l--;
                res[l]=cnt;
                cnt++;
            }
            else{
                r++;
                res[r]=cnt;
                cnt++;
            }
        }
        for(int i=0;i<n;i++){
            q.push_back(res[i]);
        }
    }
    return q;
}
