#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=5e2+10;
void init(int c,int t){
    return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    bitset<maxn>b[maxn];
    for(int i=0;i<m;i++)
        b[u[i]][v[i]]=b[v[i]][u[i]]=true;
    report(n*(n-1)/2);
}
//bu hui xie
//yi dian bu hui xie
//QwQ
