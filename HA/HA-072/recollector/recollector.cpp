#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int maxn=5003,mod=998244353;

int read(){
	int x=0,f=1,ch=getchar();
	while(ch<48||ch>57){
		if(ch==45){
			f=-1;
		}
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}

ll qpow(ll a,ll b=mod-2){
	ll res=1;
	while(b){
		if(b&1){
			res=res*a%mod;
		}
		a=a*a%mod;
		b>>=1;
	}
	return res;
}

int T,C,n,nxt[maxn<<1],to[maxn<<1],tot=1,hd[maxn],f[maxn][maxn],dep[maxn],siz[maxn],tmp[maxn],b[maxn];

ll ans;

vector<pair<int,int> >vec[maxn],g[maxn];

void add(int u,int v){
	tot++;
	to[tot]=v;
	nxt[tot]=hd[u];
	hd[u]=tot;
	return;
}

void init(){
	ans=0,tot=1,dep[0]=-1;
	for(int i=1;i<=2*n;i++){
		to[i]=nxt[i]=0;
	}
	for(int i=1;i<=n;i++){
		siz[i]=hd[i]=dep[i]=0;
		vec[i].clear();
		for(int j=1;j<=n;j++){
			f[i][j]=0;
		}
	}
	return;
}

void dfs1(int u,int x,int y){
	if(x>y){
		ll sum=0,gl=1;
		for(int i=1;i<=y;i++){
			sum=(sum+g[i][tmp[i]].first)%mod;
			gl=gl*g[i][tmp[i]].second%mod;
		}
		ll inv=qpow(sum);
		for(int i=1;i<=y;i++){
			int xxx=g[i][tmp[i]].first;
			f[u][xxx+1]=(f[u][xxx+1]+gl*xxx%mod*inv%mod)%mod;
			b[i]=(b[i]+gl*xxx%mod*inv%mod)%mod;
		}
		return;
	}
	for(int i=0;i<g[x].size();i++){
		tmp[x]=i;
		dfs1(u,x+1,y);
	}
	return;
}

void dfs(int u,int father){
	dep[u]=dep[father]+1;
	ans=(ans+dep[u])%mod;
	siz[u]=1;
	for(int i=hd[u];i;i=nxt[i]){
		int v=to[i];
		if(v!=father){
			dfs(v,u);
			siz[u]+=siz[v];
		}
	}
	int cnt=0;
	for(int i=hd[u];i;i=nxt[i]){
		int v=to[i];
		if(v==father){
			continue;
		}
		g[++cnt]=vec[v];
	}
	for(int i=1;i<=cnt;i++){
		tmp[i]=b[i]=0;
	}
	dfs1(u,1,cnt);
	for(int i=1;i<=cnt;i++){
		g[i].clear();
	}
	cnt=0;
	for(int i=hd[u];i;i=nxt[i]){
		int v=to[i];
		if(v!=father){
			cnt++;
			ans=(ans-1LL*b[cnt]*siz[v]%mod+mod)%mod;
		}
	}
	for(int i=1;i<=n;i++){
		if(f[u][i]){
			vec[u].push_back(make_pair(i,f[u][i]));
		}
	}
	if(vec[u].empty()){
		f[u][1]=1;
		vec[u].push_back(make_pair(1,1));
	}
	return;
}

void solve(){
	dfs(1,0);
	cout<<ans<<'\n';
	return;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	C=read(),T=read();
	while(T--){
		n=read();
		init();
		for(int i=1;i<n;i++){
			int u=read(),v=read();
			add(u,v);
			add(v,u);
		}
		solve();
	}
	return 0;
}