#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define maxn 505
#define ll long long
#define frp freopen
#define fio(in,out) frp(in,"r",stdin),frp(out,"w",stdout)
void bug(){cout<<endl;}
template<typename T,typename ... Ts>
void bug(T x,Ts ... y){cout<<x<<" ",bug(y...);}
template<typename T=int>
T read(){
    T res=0,f=1;char c;
    for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+c-'0',c=getchar();
    return res*f;
}
bitset<maxn>g[maxn];
vector<vector<int> >op;
void init(int c,int t){

}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    int i;
    for(i=0;i<m;++i)g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    for(i=1;i<=n;++i)
}