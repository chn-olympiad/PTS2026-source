#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector <int> u,vector <int> v) {
    int a[505],b[505][505];
    memset(b,0,sizeof(b));
    memset(a,0,sizeof(a));
    vector<pair<int,pair<int,int> > >ans1;ans1.clear();
    for(int i=0;i<m;i++){
        a[u[i]]++;a[v[i]]++;
        b[u[i]][v[i]]=1;
    }
    int g;
    if((n-2)%2==0){
        int mx=0;
        for(int i=1;i<=n;i++){
            if(a[i]>mx){g=i,mx=a[i];}
        }
    }else{
        int mn=1000000;
        for(int i=1;i<=n;i++){
            if(a[i]<mn){g=i,mn=a[i];}
        }
    }for(int i=1;i<n;i++){
        if(i==g)continue;
        for(int j=i+1;j<=n;j++){
            if(j==g)continue;
            if(!b[i][j])ans1.push_back({i,{j,g}}),b[i][j]=1,b[min(i,g)][max(i,g)]^=1,b[min(j,g)][max(j,g)]^=1;
        }
    }vector<int>vv;
    for(int i=1;i<=n;i++){
        if(i==g)continue;
        if(!b[min(i,g)][max(i,g)]){vv.push_back(i);}
    }
    for(int i=0;i<vv.size();i+=2){
        ans1.push_back({vv[i],{vv[i+1],g}});
        b[min(vv[i],g)][max(vv[i],g)]=1;
        b[min(vv[i+1],g)][max(vv[i+1],g)]=1;
        b[min(vv[i],vv[i+1])][max(vv[i],vv[i+1])]=0;
    }
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            for(int k=j+1;k<=n;k++){
                if(!b[i][j]&&!b[i][k]&&!b[j][k])ans1.push_back({i,{j,k}}),b[i][j]=1,b[i][k]=1,b[j][k]=1;
            }
        }
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(b[i][j])ans++;
        }
    }
    report(ans);
    for(pair<int,pair<int,int> >i :ans1){
        invert(vector<int>{i.first,i.second.first,i.second.second});
    }return ;
}