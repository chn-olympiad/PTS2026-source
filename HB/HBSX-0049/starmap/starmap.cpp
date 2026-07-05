#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
constexpr int X=505;

int C,T;
int N,M,K,P;
vector<int> G[X];
bool M[X][X];

void init(int c,int t)
{
    C=c, T=t;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    N=n, M=m, K=k, P=p;
    for(int i=1;i<=N;i++) G[i].clear();
    for(int i=0;i<M;i++){
        G[u[i]].push_back(v[i]);
        G[v[i]].push_back(u[i]);
    }
    
}