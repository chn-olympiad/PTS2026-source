#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int a[510][510],b[510][510];
void report(int c);
void invert(std::vector<int> s);
void init(int c, int t){
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            a[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        a[u[i]][v[i]]=1;
    }
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            b[i][j]=a[i][j];
        }
    }
    vector<int>s;
    s.resize(k);
    s[0]=1;
    for(int i=k-1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(!a[i][j]){
                a[1][i]^=1;
                a[1][j]^=1;
                a[i][j]^=1;
            }
        }
    }
    int pp=-1;
    for(int i=2;i<=n;i++){
        if(!a[1][i]){
            if(pp==-1){
                pp=i;
            }
            else{
                a[1][i]=1;
                a[1][pp]=1;
                a[pp][i]=0;
                pp=-1;
            }
        }
    }
    int cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(a[i][j])cnt++;
            a[i][j]=b[i][j];
        }
    }
    report(cnt);
    for(int i=k-1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(!a[i][j]){
                s[1]=i;
                s[2]=j;
                invert(s);
                a[1][i]^=1;
                a[1][j]^=1;
                a[i][j]^=1;
            }
        }
    }
    pp=-1;
    for(int i=2;i<=n;i++){
        if(!a[1][i]){
            if(pp==-1){
                pp=i;
            }
            else{
                s[1]=pp;
                s[2]=i;
                invert(s);
                a[1][i]=1;
                a[1][pp]=1;
                a[pp][i]=0;
                pp=-1;
            }
        }
    }
}
