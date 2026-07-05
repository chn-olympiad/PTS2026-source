#include "starmap.h"
#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
int nn;
const int N=110;
vector<int>e[N];
int a[N][N],vis[20],dis[N];
int ans;
ll ans1;
void init(int c, int t) {
    return;
}
void dfs(int x,int flag,int len,ll dep) {
    if(len==0) {
        if(flag>ans) {
            ans=flag;
            ans1=dep;
        }
        return ;
    }
    for(int i=1;i<=nn;i++) {
        if(vis[i]==0) {
            int val=0;
            for(int j=1;j<=nn;j++) {
                if(vis[j]) {
                    val=val+(a[j][i]?-1:1);
                }
            }
            if(val<0) continue;//如果现在这个还是负贡献的话，我们就不要了
            vis[i]=1;
            dfs(i,flag+val,len-1,1ll*dep*10+i);
            vis[i]=0;
        }
    }
}//应该还可以判重来剪枝一下，但是具体怎么写就不会了
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
    nn=n;
    for(int i=1;i<=n;i++) {
        for(int j=1;j<=n;j++) {
            a[i][j]=0;
        }
    }
    for(int i=1;i<=m;i++) {
        a[u[i-1]][v[i-1]]=a[v[i-1]][u[i-1]]=1;
    }
    vector<ll>o;
    int anss=m;
    for(int i=1;i<=p;i++) {
        ans=0,ans1=0;
        for(int j=1;j<=n;j++) {
            vis[j]=1;
            dfs(j,0,k-1,j);
            vis[j]=0;
        }
        if(ans<=0) break;
        o.push_back(ans1);
        vector<int>X;
        while(ans1) {
            X.push_back(ans1%10);
            ans1/=10;
        }
        for(int i=0;i<X.size();i++) {
            for(int j=0;j<i;j++) {
                a[X[i]][X[j]]^=1;
                a[X[j]][X[i]]^=1;
            }
        }
        anss+=ans;
    }
    report(anss);
    for(auto y:o) {
        vector<int>X;
        while(y) {
            X.push_back(y%10);
            y/=10;
        }
        invert(X);
    }
    return ;
}