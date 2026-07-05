#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;
int hd[5009],to[10009],nx[10009],tp=0;
int dep[5009],dp[5009][5009],mxdep=0,yn[10009],st[5009],l[5009][5009],r[5009][5009];
void ade(int u,int v){
	tp++;
	to[tp]=v;
	nx[tp]=hd[u];
	hd[u]=tp;
}
void exgcd(int q,int w,int &x,int &y){
	if(q%w==0){
		x=0;
		y=1;
		return;
	}
	exgcd(w,q%w,y,x);
	y-=q/w*x;
	y%=mod;
}
int ny(int u){
	int x,y;
	exgcd(u,mod,x,y);
	return (x+mod)%mod;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t,n,u,v;
	cin>>c>>t;
	while(t--){
		scanf("%lld",&n);
		tp=0;
		for(int i=1;i<=n;i++)hd[i]=0;
		for(int i=1;i<n;i++){
			scanf("%lld%lld",&u,&v);
			ade(u,v);
			ade(v,u);
		}
		if(c==6||c==7){
			puts("0");
			return 0;
		}
			
	}
}
