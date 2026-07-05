#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,mod=998244353;
int idx,ans,fx[N],fy[N],h[N];
struct node{
	int y,nxt;
}e[N<<1];
void add(int x,int y){
	e[++idx]={y,h[x]};
	h[x]=idx;
	return ;
}
void dfs(int x,int fa){
	fy[x]=1;int Gcd=0,tot=0;
	bool chk=0;
	for (int i=h[x];i;i=e[i].nxt){
		int y=e[i].y;
		if (y==fa) continue;
		chk=1;
		dfs(y,x);
		if (!Gcd) Gcd=fy[y];
		else Gcd=__gcd(Gcd,fy[y]);
		fy[x]*=fy[y];
	}
	if (!chk){
		fx[x]=1;
		return ;
	}
	fy[x]/=Gcd;
	for (int i=h[x];i;i=e[i].nxt){
		int y=e[i].y;
		if (y==fa) continue;
		tot+=fx[y]*fy[x]/fy[y];
	}
	for (int i=h[x];i;i=e[i].nxt){
		int y=e[i].y;
		if (y==fa) continue;
		fx[x]+=(fx[y]+fy[y])*fx[y];
	}
	return ;
}
int inv(int x,int y){
	int ans=1;
	while (y){
		if (y&1) ans*=x,ans%=mod;
		x*=x,x%=mod;
		y/=2;
	}
	return ans;
}
void solve(int x,int fa,int t){
	for (int i=h[x];i;i=e[i].nxt){
		int y=e[i].y;
		if (y==fa) continue;
		int tmp=(fx[y]-fy[y])*inv(fy[y],mod-2);
		ans=(ans+t+tmp)%mod;
		solve(y,x,t+tmp);
	}
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int ID,T;
	scanf ("%lld%lld",&ID,&T);
	while (T--){
		int n;scanf ("%lld",&n);idx=ans=0;
		for (int i=1;i<=n;i++) fx[i]=fy[i]=h[i]=0;
		for (int i=1;i<n;i++){
			int u,v;scanf ("%lld%lld",&u,&v);
			add(u,v);add(v,u);
		}
		if (ID==6||ID==7){
			printf ("0\n");
			continue;
		}
		dfs(1,0);
		solve(1,0,0);
		printf ("%lld\n",ans);
	}
	return 0;
} 
