#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=510;
void init(int c, int t) {
    return;
}
int g[N][N],stop,m,ans[N*N][N];
vector<int> b(N),w(N);
int btop,wtop,k;
void S(int s[N]){
    for(int i=1;i<=k;i++)
        for(int j=i+1;j<=k;j++){
            if(g[s[i]][s[j]]==1) g[s[i]][s[j]]=g[s[j]][s[i]]=0,m--;
            else g[s[i]][s[j]]=g[s[j]][s[i]]=1,m++;}
    return ;
}
void starmap(int n, int m2, int k2, int p,vector<int> u,vector<int> v) {
    k=k2;m=m2;
    vector<int> ans1(k);
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            g[i][j]=0;
    stop=0;
    for(int i=0;i<m;i++)
        g[u[i]][v[i]]=1,g[v[i]][u[i]]=1;
    for(int i=1;i<=n-k+1;i++){
        btop=0,wtop=0;
        for(int j=i+1;j<=n;j++)
            if(g[i][j]) b[++btop]=j;
            else w[++wtop]=j;
        int x,y,o=0;
        if(k%2==1)
            x=(k-3)/2,y=x+2;
        else x=(k-2)/2,y=x+1;
        while(wtop!=0&&(k%2==0||wtop!=1)){
            if(btop<x&&wtop<k-1||wtop<y)
                break;
            if(btop<x&&wtop>=k-1){
                ans[++stop][1]=i;
                for(int j=2;j<=k;j++)
                    ans[stop][j]=w[wtop--];
                for(int j=2;j<=k;j++)
                    b[btop++]=ans[stop][j];
                S(ans[stop]);}
            else{
                ans[++stop][1]=i;
                for(int j=2;j<=1+x;j++)
                    ans[stop][j]=b[btop--];
                for(int j=2+x;j<=1+x+y;j++)
                    ans[stop][j]=w[wtop--];
                for(int j=2;j<=1+x;j++)
                    w[wtop++]=ans[stop][j];
                for(int j=2+x;j<=1+x+y;j++)
                    b[btop++]=ans[stop][j];
                S(ans[stop]);}
        }
        if(k-wtop<wtop){
            ans[++stop][1]=i;
            int ww=wtop;
            for(int j=2;j<=1+ww;j++)
                ans[stop][j]=w[wtop--];
            for(int j=2+ww;j<=k;j++)
                ans[stop][j]=b[btop--];
            S(ans[stop]);}
    }
    report(m);
    for(int i=1;i<=stop;i++){
        for(int j=0;j<k;j++)
            ans1[j]=ans[i][j+1];
        invert(ans1);}
}
//g++ 2.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
/*
0 1
6 1 3 20
1 2
czh %%%*/