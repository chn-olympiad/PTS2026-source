#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c,_,a[30004],b[15][15],t[15],f[15];
vector<int> ans;
void init(int x,int y){
    c=x;
    return;
}
void dfs(int x,int n){
    if(x>n){
        for(int i=1;i<=n;i++){
            for(int j=i;j<=n;j++){
                vector<int> t;
                for(int k=i;k<=j;k++)t.push_back(t[k]);
                sort(t.begin(),t.end());
                int ret=t.size();
                for(int k=0;k<t.size();k++)if(k!=t[k]){
                    ret=k;
                    break;
                }
                if(ret!=b[i][j]){
                    return;
                }
            }
        }
        ans.clear();
        for(int i=1;i<=n;i++)ans.push_back(t[i]);
        return;
    }
    for(int i=0;i<n;i++){
        if(f[i]==0){
            f[i]=1;
            t[x]=i;
            dfs(x+1,n);
            f[i]=0;
        }
    }
}
vector<int> perm(int n){
    if(1<=c&&c<=3){
        for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)b[i][j]=query(i-1,j-1);
        ans.clear();
        dfs(1,n);
        return ans;
    }
    for(int i=1;i<=n;i++)a[i]=query(0,i-1);
    ans.clear();
    for(int i=1;i<=n;i++)ans.push_back(-1);
    int f[3005]={0};
    for(int i=1;i<=n;i++)if(a[i]!=a[i-1]){
        ans[i-1]=a[i-1];
        f[a[i-1]]=1;
    }
    vector<int> t;
    for(int i=0;i<n;i++)if(f[i]==0)t.push_back(i);
    int cnt=0;
    for(int i=0;i<n;i++)if(ans[i]==-1)ans[i]=t[cnt++];
    return ans;
}
