#include "perm.h"
#include <bits/stdc++.h>
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define vint vector<int>
using namespace std;
const int N=3e4+10;
int C,T;

void init(int c,int t){
    C=c,T=t;
    return;
}
int pos_0,pos_1;
int solve(int l,int r){//find 0
    if(l==r) return l;
    // cout<<l<<" "<<r<<endl;
    int mid=(l+r)>>1;
    int val1=query(l,mid),val2=query(mid+1,r);
    if(val1>0) return solve(l,mid);
    else return solve(mid+1,r);
}
int vis[N],match[N];
vint G[N];
bool dfs(int u){
    for(auto v:G[u]){
        if(vis[v]) continue;
        vis[v]=1;
        if(match[v]==0||dfs(match[v])){
            match[v]=u;return 1;
        }
    }
    return 0;
}

vector<int> perm(int n){
    cout<<114514<<endl;
    if(C>=1&&C<=3){
        int a[n+1]={0},mex[n+1][n+1];
        int tar[n+1][n+1];
        memset(tar,0,sizeof(tar));
        rep(l,0,n-1) rep(r,l,n-1) tar[l][r]=query(l,r);
        memset(mex,0,sizeof(mex));
        rep(i,0,n-1) a[i]=i;
        do{
            rep(l,0,n-1){
                bool flag[n+1];memset(flag,0,sizeof(flag));
                int now=0;
                rep(r,l,n-1){
                    flag[a[r]]=1;
                    while(flag[now]) ++now;
                    mex[l][r]=now;
                }
            }
            bool valid=1;
            rep(l,0,n-1){
                rep(r,l,n-1){
                    if(mex[l][r]!=tar[l][r]){
                        valid=0;break;
                    } 
                }
            }
            if(valid){
                vint res;
                rep(i,0,n-1) res.push_back(a[i]);
                return res; 
            }
        }while(next_permutation(a,a+n));
    }
    else{
        memset(match,0,sizeof(match));
        rep(i,0,n) G[i].clear();
        pos_0=solve(0,n-1);
        int l=0,r=pos_0-1,res=-1;
        while(l<=r){
            int mid=(l+r)>>1;
            if(query(mid,pos_0)>=2){
                res=mid,l=mid+1;
            }
            else r=mid-1;
        }
        if(res!=-1) pos_1=res;
        l=pos_0+1,r=n-1,res=-1;
        while(l<=r){
            int mid=(l+r)>>1;
            if(query(pos_0,mid)>=2){
                res=mid,r=mid-1;
            }
            else l=mid+1;
        }
        if(res!=-1) pos_1=res;

        l=min(pos_0,pos_1),r=max(pos_1,pos_0);
        G[0+1].push_back(pos_0+1),G[1+1].push_back(pos_1+1);
        rep(tar,2,n-1){
            if(query(l,r)>tar){
                if(l+1<=r-1) rep(k,l+1,r-1) G[tar+1].push_back(k+1);
            }
            else{
                int ql=0,qr=l-1,res=-1;
                while(ql<=qr){
                    int mid=(ql+qr)>>1;
                    if(query(mid,r)>tar){
                        res=mid,ql=mid+1;
                    }
                    else qr=mid-1;
                }
                if(res!=-1) l=min(l,res),r=max(r,res),G[tar+1].push_back(res+1);
                ql=r+1,qr=n-1,res=-1;
                while(ql<=qr){
                    int mid=(ql+qr)>>1;
                    if(query(l,mid)>tar){
                        res=mid,qr=mid-1;
                    }
                    else ql=mid+1;
                }
                if(res!=-1) l=min(l,res),r=max(r,res),G[tar+1].push_back(res+1);
            }
        }
        vint ans;
        rep(i,1,n){
            memset(vis,0,sizeof(vis));
            dfs(i);
        }
        rep(i,1,n){
            ans.push_back(match[i]-1);
        } 
        return ans;
    }
}
/*
4 1
6
4 2 3 5 0 1
*/