#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
bitset<505>bs[505];
bitset<505>s;
int ans=0;
void init(int c, int t){
}
vector<bitset<505>>stk;
void dfs1(int n,int k,int z ,bitset<505>st,int lst){
if(z+n-1-lst<k-1)return;
if(z==k){
    stk.push_back(st);
    return;
}
for(int i=lst+1;i<n;i++){
        st[i]=1;
    dfs1(n,k,z+1,st,i);
        st[i]=0;
}
}

void dfs(int x,int p,int n,int sum,int k,int lst){
        ans=max(ans,sum);
    if(lst+1==stk.size())return;
    if(x==p){
            return;
    }

    for(int i=lst+1;i<stk.size();i++){
        int su=0;
        for(int j=0;j<n;j++){
            if(stk[i][j]==1){
                su-=bs[j].count();
                bs[j]^=stk[i];
                bs[j][j]=0;
                su+=bs[j].count();
            }
        }
        dfs(x+1,p,n,sum+su/2,k,i);
        for(int j=0;j<n;j++){
            if(stk[i][j]==1){
                bs[j]^=stk[i];
                bs[j][j]=0;
            }
        }
    }
}
bool fl;
stack<bitset<505>>res;
void dfs2(int x,int p,int n,int sum,int k,int lst){
    if(fl)return;
    if(x<=p){
    if(sum==ans){
        while(!res.empty()){
                auto v=res.top();
                res.pop();
                vector<int>Ans;
            for(int i=0;i<n;i++){
                if(v[i]==1){
                    Ans.push_back(i+1);
                }
            }
            invert(Ans);
        }
        fl=1;
        return;
    }
    if(x==p)
            return;
    }
    for(int i=lst+1;i<stk.size();i++){
        int su=0;
        for(int j=0;j<n;j++){
            if(stk[i][j]==1){
                su-=bs[j].count();
                bs[j]^=stk[i];
                bs[j][j]=0;
                su+=bs[j].count();
            }
        }
        if(!fl)
         res.push(stk[i]);
        dfs2(x+1,p,n,sum+su/2,k,i);
        if(!fl&&!res.empty())
         res.pop();
        for(int j=0;j<n;j++){
            if(stk[i][j]==1){
                bs[j]^=stk[i];
                bs[j][j]=0;
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
  for(int i=0;i<=500;i++){
    for(int j=0;j<=500;j++){
        bs[i][j]=0;
    }
  }
  while(!res.empty())res.pop();
    ans=0;
    stk.clear();
    dfs1(n,k,0,s,-1);
    for(int i=0;i<m;i++){
            u[i]--;
            v[i]--;
        bs[u[i]][v[i]]=1;
        bs[v[i]][u[i]]=1;
    }
    dfs(0,p,n,m,k,-1);
    report(ans);
    fl=0;
    dfs2(0,p,n,m,k,-1);
}
