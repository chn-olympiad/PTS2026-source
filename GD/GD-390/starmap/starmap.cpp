#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30,V=5e5+5;
int ppcnt(int p) {
    int res=0;
    while(p&-p) res++,p-=(p&-p);
    return res;
}
int pc[V];
void init(int c, int t) {
    for(int i=0;i<V;i++) {
        //cout<<i<<endl;
        pc[i]=ppcnt(i);
    }
    return;
}
vector<int> G[N];
int s[N],ans,rs[N],lgt;
void dfs(int st,int lm,int h,int w) {
    //cout<<st<<endl;
    int res=0;
    for(int i=1;i<=h;i++) res+=pc[s[i]];
    if(res>ans) lgt=st,ans=res;
    if(st==lm||ans==h*(h-1)) return;
    for(int i=0;i<=(1<<h);i++) {
        if(pc[i]!=w) continue;
        for(int j=1;j<=h;j++) {
            if(i&(1<<(j-1))) s[j]^=i;
            s[j]^=(1<<(j-1));
        }
        rs[st+1]=i;
        dfs(st+1,lm,h,w);
        if(ans==h*(h-1)) return;
        for(int j=1;j<=h;j++) {
            if(i&(1<<(j-1))) s[j]^=i;
            s[j]^=(1<<(j-1));
        }
    }
}
vector<int> lc;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++) s[i]=0;
    for(int i=0;i<m;i++) {
        s[u[i]]+=(1<<(v[i]-1));
        s[v[i]]+=(1<<(u[i]-1));
    }
    ans=-1;
    dfs(0,p,n,k);
    cout<<ans/2<<endl;
    for(int i=1;i<=lgt;i++) {
        lc.clear();
        for(int j=1;j<=n;j++) {
            if((1<<(j-1))&rs[i]) lc.push_back(j);
        }
        invert(lc);
    }
}
//int n,m,k,p,x,y;
//vector<int> u,v;
//int main() {
//	init(0,0);
//	cin>>n>>m>>k>>p;
//	for(int i=1;i<=m;i++) {
//		cin>>x>>y;
//		u.push_back(x);v.push_back(y);
//        cout<<i<<endl;
//	}
//	starmap(n,m,k,p,u,v);
//}
