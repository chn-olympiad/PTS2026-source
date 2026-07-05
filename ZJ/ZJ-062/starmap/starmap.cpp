#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=505;
const int maxm=2.5e4+5;
void init(int c,int t){
    return;
}
struct edge{int v,next;}e[maxm];int head[maxn],cnt;
inline void add(int u,int v){
    e[++cnt]=(edge){v,head[u]};
    head[u]=cnt;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    cnt=0;
    for(int i=1;i<=n;++i) head[i]=0;
    for(int i=0;i<m;++i){
        add(u[i],v[i]);add(v[i],u[i]);
    }
    report(n*(n-1)/2-!!(k%2==0&&(n*(n-1)/2-m)%2!=0));
}
//依旧不知道怎么写freopen，应该是在grader里面已经写好的吧
