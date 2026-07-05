#include <bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
const int NR=1e5+5;
int c,n,m,s,t,ox,oy,r,u,v;
int pre[NR<<1],to[NR<<1],h[NR],ecnt=0;
void newedge(int x,int y){
	to[++ecnt]=y;
	pre[ecnt]=h[x];
	h[x]=ecnt;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n>>m;
	rep(i,1,n-1){
		cin>>u>>v;
		newedge(u,v);
		newedge(v,u);
	}
	return 0;
}