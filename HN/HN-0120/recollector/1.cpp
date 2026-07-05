#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;

struct node{
	int to,next;
}e[N<<1];
int h[N],cnt;

int n,ans;
int siz[N],l[N],p[N],sum[N];

void Link(int u,int v){
	e[++cnt]={v,h[u]};
	h[u]=cnt;
}

int qpow(int a,int b){
	int res=1,x=a;
	while(b){
		if(b&1)res=1ll*res*x%mod;
		x=1ll*x*x%mod;
		b>>=1;
	}
	return res;
}

void dfs(int x,int fa){
	l[x]=siz[x]=1;
	sum[x]=0;
	for(int i=h[x];i;i=e[i].next){
		int y=e[i].to;
		if(y==fa)continue;
		dfs(y,x);
		(sum[x]+=l[y])%=mod;
		siz[x]+=siz[y];
	}
	for(int i=h[x];i;i=e[i].next){
		int y=e[i].to;
		if(y==fa)continue;
		p[y]=1ll*l[y]*qpow(sum[x],mod-2)%mod;
		(ans+=1ll*(1+mod-p[y])%mod*siz[y]%mod)%=mod;
		(l[x]+=1ll*l[y]*p[y]%mod)%=mod;
	}
}

void Solve(){
	cnt=ans=0;
	cin>>n;
	for(int i=1;i<=n;i++){
		h[i]=0;
	}
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		Link(u,v);
		Link(v,u);
	}
	dfs(1,0);
	// for(int i=1;i<=n;i++){
	// 	cout<<l[i]<<' '<<p[i]<<' '<<sum[i]<<endl;
	// }
	cout<<ans<<'\n';
}

int main(){
	freopen("recollector2.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		Solve();
	}
	return 0;
}