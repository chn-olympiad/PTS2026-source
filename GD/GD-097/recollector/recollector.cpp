#include<bits/stdc++.h>
#define ll long long
#define mod 998244353
using namespace std;
ll id,T;
ll n;
struct Edge{
	ll to,next;
}edg[10010];
ll tol=0,head[5010];
void add(ll u,ll v){
	tol++;
	edg[tol].to=v;
	edg[tol].next=head[u];
	head[u]=tol;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&id,&T);
	while(T--){
		scanf("%lld",&n);
		tol=0;
		memset(head,0,sizeof(head));
		for(ll i=1;i<n;i++){
			ll u,v;
			scanf("%lld%lld",&u,&v);
			add(u,v),add(v,u);
		}
		if(id==6||id==7) printf("0\n");//链情况 8pts
	}
	return 0;
}//本来还说要把T1做出来 结果是我最不会的期望题qwq 
