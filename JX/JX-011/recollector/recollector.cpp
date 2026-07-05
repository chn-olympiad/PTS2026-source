#include <bits/stdc++.h>
#define ls p<<1
#define rs p<<1|1
#define il inline
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
const int SZ=5e3+5;
const int INF=0x3f;
const int NUM_INF=(1LL<<31)-1;
const int MOD=998244353;
const double EPS=1e-9;

int c,t,n,E_len[SZ],ans,siz[SZ],len[SZ],p,son[SZ],f[SZ],cnt;
vector<int> G[SZ];

il ll read(){
	ll res=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		res=(res<<3)+(res<<1)+(c^48);
		c=getchar();
	}
	return res*f;
}
il void init(){
	for(int i=1;i<=n;i++) G[i].clear(),son[i]=0;
	ans=0;
}
il int fastpow(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=1LL*res*x%MOD;
		x=1LL*x*x%MOD;
		y>>=1;
	}
	return res;
}
il void dfs(int x,int fa){
	siz[x]=1;
	E_len[x]=1;
	int tot=0;
	for(int y:G[x]){
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
		tot=(1LL*tot+E_len[y])%MOD;
	}
	int inv;
	if(tot) inv=fastpow(tot,MOD-2);
	for(int y:G[x]){
		if(y==fa) continue;
		int p,p2;
		p=1LL*E_len[y]*inv%MOD;
		p2=1LL*((1LL*tot-E_len[y]+MOD)%MOD)*inv%MOD;
		ans=(1LL*ans+1LL*p2*siz[y]%MOD)%MOD;
		E_len[x]=(1LL*E_len[x]+1LL*p*E_len[y]%MOD)%MOD;
	}
	//printf("x=%d,len=%d,ans=%d\n",x,E_len[x],ans);
}
il void solve(){
	dfs(1,0);
	printf("%d\n",ans);
}
il void dfs1(int x,int fa){
	siz[x]=1;
	f[x]=fa;
	for(int y:G[x]){
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
	}
}
il void dfs3(int x){
	len[x]=1;
	int tot=0;
	for(int y:G[x]){
		if(y==f[x]) continue;
		dfs3(y);
		tot=(1LL*tot+len[y])%MOD;
		if(y!=son[x]) cnt=(1LL*cnt+siz[y])%MOD;
	}
	len[x]+=len[son[x]];
	if(son[x]) p=1LL*p*len[son[x]]%MOD*fastpow(tot,MOD-2)%MOD;
	//printf("x=%d,p=%d\n",x,p);
}
il void dfs2(int x){
	if(x>n){
		cnt=0,p=1,dfs3(1),ans=(1LL*ans+1LL*p*cnt%MOD)%MOD;
		return;
	}
	for(int y:G[x]) if(y!=f[x]) son[x]=y,dfs2(x+1);
	if(!son[x]) dfs2(x+1);
}
il void solve0(){
	dfs1(1,0);
	dfs2(1);
	printf("%d\n",ans);
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();t=read();
	while(t--){
		n=read();
		for(int i=1,u,v;i<n;i++){
			u=read();v=read();
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(c<=5) solve0();
		else if(c<=7) puts("0");
		else solve();
		init();
	}
	return 0;
}
