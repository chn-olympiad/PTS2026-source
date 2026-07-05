#include "starmap.h"
#include<bits/stdc++.h>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
using namespace std;
const int maxn=505;
int CC;
void init(int c, int t) {
    CC=c;
}
int vis[maxn][maxn],id[maxn][maxn];
int Que[maxn];
bool used[maxn];
int P[maxn];
bool ins(int t){
    for(int i=30;i>=0;i--)
     if(t>>i&1){
         if(!P[i]){P[i]=t;return 1;}
         t^=P[i];
     }
    return 0;
}

void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    memset(vis,0,sizeof vis);
    memset(P,0,sizeof P);
    if(k==2){
        for(int i=0;i<m;i++) vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
         for(int j=i+1;j<=n;j++)
          if(!vis[i][j]) {
              vector<int> xx;xx.clear();
              xx.pb(i),xx.pb(j);
              invert(xx);
          }
    }
    else if(k==3){
        vector<vector<int>> S;
        for(int i=0;i<m;i++) vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
        int hed=0,til=0;
        for(int i=1;i<=n;i++) used[i]=1,Que[++til]=i;
        while(hed^til){
            hed=(hed+1)%maxn;
            int x=Que[hed];used[x]=0;
            int lst=-1;
            for(int i=1;i<=n;i++)
             if(i!=x&&!vis[i][x]){
                 if(lst==-1) lst=i;
                 else{
                     S.pb({x,lst,i});
                     vis[x][i]^=1;
                     vis[x][lst]^=1;
                     vis[lst][i]^=1;
                     vis[i][x]^=1;
                     vis[lst][x]^=1;
                     vis[i][lst]^=1;
                     if(!used[i]) Que[til=(til+1)%maxn]=i,used[i]=1;
                     if(!used[lst]) Que[til=(til+1)%maxn]=lst,used[lst]=1;
                     if(!used[x]) Que[til=(til+1)%maxn]=x,used[x]=1;
                     break;
                 }
             }
        }
        int sum=0;
        for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
         if(vis[i][j]) sum++;
        report(sum);
        for(auto p:S) invert(p);
    }
    else{
        int tot=0;
        for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
         id[i][j]=tot++;
        vector<vector<int>> A;
        vector<int> B;A.clear(),B.clear();
        for(int s=0;s<1<<n;s++) if(__builtin_popcount(s)==k){
            vector<int> a;
            for(int i=0;i<n;i++) if(s>>i&1) a.pb(i+1);
            int ret=0;
            for(int i:a) for(int j:a) if(i<j) ret|=1<<id[i][j];
            if(ins(ret)) A.pb(a),B.pb(ret);
        }
        int hh=0;
        for(int i=0;i<m;i++) if(u[i]<v[i]) hh|=1<<id[u[i]][v[i]];else hh|=1<<id[v[i]][u[i]];
        int ans=m,id=0;
        for(int s=0;s<1<<B.size();s++){
            int ret=hh;
            for(int i=0;i<B.size();i++) if(s>>i&1) ret^=B[i];
            if(__builtin_popcount(ret)>ans) ans=__builtin_popcount(ret),id=s;
            // if(ans==n*(n-1)/2) break;
        }
        report(ans);
        for(int i=0;i<B.size();i++) if(id>>i&1) invert(A[i]);
    }
}
