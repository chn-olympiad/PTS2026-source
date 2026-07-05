#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define ro(i,r,l) for(int i=r;i>=l;i--)
void init(int c, int t) {
    return;
}
const int N=505;
int n,m,k,a[N][N],vis[N],p;
vector<int>e;
vector<vector<int> >rs;
void dfs(int w){
    if (rs.size()>=p)
        return;
    if (w==k){
        int c=0;
        fo(i,0,k-1)
            fo(j,i+1,k-1)
                if (a[i][j])
                    c++;
        if (c<(n-1)*n/2){
            fo(i,0,k-1)
                fo(j,i+1,k-1)
                    a[e[i]][e[j]]^=1;
            rs.push_back(e);
        }
        return;
    }
    fo(i,1,n)
        if (!vis[i]){
            vis[i]=1,e[w]=i;
            dfs(w+1);
            vis[i]=0;
        }
}
void starmap(int nn,int mm,int kk,int pp,vector<int>u,vector<int>v){
    n=nn,m=mm,k=kk,p=pp;
    e.clear(),rs.clear();
    e.resize(k,0);
    fo(i,1,n)
        fo(j,1,n)
            a[i][j]=0;
    fo(i,0,m-1)
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    while (rs.size()<p){
        int lst=rs.size();
        dfs(0);
        if (rs.size()==lst)
            break;
    }
    int s=0;
    fo(i,1,n)
        fo(j,i+1,n)
            s+=a[i][j];
    report(s);
    for (auto i:rs)
        invert(i);
}