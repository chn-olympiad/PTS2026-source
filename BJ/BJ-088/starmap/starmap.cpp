#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int maxn=505;
int C,T,cnt=0,mp[maxn][maxn],p[maxn],B;
void init(int c,int t){
    srand(time(NULL));C=c,T=t;
}
bool vis[maxn];

int calc(int n){
    int res=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            res+=mp[i][j];
        }
    }
    return res;
}
void change(int n,int k){
    for(int i=1;i<=k;i++){
        for(int j=i+1;j<=k;j++){
            int a=p[i],b=p[j];
            if(a>b) swap(a,b);
            mp[a][b]=1-mp[a][b];
        }
    }
}
void make(int n,int k){
    for(int i=1;i<=n;i++) vis[i]=0;
    for(int i=1;i<=k;i++){
        p[i]=rand()%n+1;
        while(vis[p[i]]==1) p[i]=rand()%n+1;
        vis[p[i]]=1;
    }
}
int tmp=0,ccnt=0,ch[maxn][maxn];

void cop(int n,int k){
    for(int i=1;i<=k;i++) ch[n][i]=p[i];
}
void dfs(int n,int k,int b,int ans){
    tmp=max(tmp,ans);
    if(b>=B+1) return;

    int res=0;
    for(int i=1;i<=10000;i++){
        make(n,k);
        change(n,k);
        if(res<=calc(n)) res=calc(n),cop(b,k);
        change(n,k);
    }
    if(res<ans){
        ccnt=b-1;
        return;
    }
    for(int i=1;i<=k;i++) p[i]=ch[b][i];
    change(n,k),dfs(n,k,b+1,calc(n));
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            mp[i][j]=0;
        }
    }
    B=p;
    for(int i=0;i<=m-1;i++){
        int a=u[i],b=v[i];
        if(a>b) swap(a,b);
        mp[a][b]=1;
    }
    tmp=0,dfs(n,k,1,m);
    report(tmp);
    for(int i=1;i<=ccnt;i++){
        vector<int> vec;vec.clear();
        for(int j=1;j<=k;j++) vec.push_back(ch[i][j]);
        invert(vec);
    }
}
