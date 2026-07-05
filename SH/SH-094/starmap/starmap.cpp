#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

#define loop(i,a,b) for(int i=a;i<=b;i++)
#define roop(i,a,b) for(int i=a;i>=b;i--)

void init(int c,int t){
    return ;
}

const int N=505;
int a[N][N];

void starmap(int n,int m,int k,int p,vector<int> u,vector<int>v){
    memset(a,0,sizeof a);
    if(k==2){
        report(n*(n-1)/2);
        loop(i,0,m-1){
            a[u[i]][v[i]]=1;
            a[v[i]][u[i]]=1;
        }
        loop(i,1,n){
            loop(j,i+1,n){
                if(a[i][j]==0){
                    invert(vector <int> {i,j});
                }
            }
        }
    }
    return ;
}
