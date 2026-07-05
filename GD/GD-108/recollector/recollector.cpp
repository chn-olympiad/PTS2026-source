#include<bits/stdc++.h>
#define ll long long 
#define mod 998244353
using namespace std;
const int N=1505;
int cid,T;
int n;
ll f[N][N];
ll a[N];
ll s[N];
ll ans;
ll siz[N];
ll t[N];
vector<int> son[N];
vector<ll> g[N][N],h[N][N];
int e[2*N],ls[N],nx[2*N],em;
int inv[N];
void air(){
	return;
}
void insert(int x,int y){
	e[++em]=y;
	nx[em]=ls[x];
	ls[x]=em;
	return;
}
ll qpow(ll x,int y){
	ll res=1;
	while(y){
		if(y&1){
			res=res*x%mod;
		}
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
void dfs(int x,int fa){
	siz[x]=1;
	for(int i=ls[x]; i; i=nx[i]){
		if(e[i]==fa) continue;
		son[x].push_back(e[i]);
		dfs(e[i],x);
		siz[x]+=siz[e[i]];
	}
	for(int i=ls[x]; i; i=nx[i]){
		if(e[i]==fa) continue;
		for(int j=0; j<=siz[x]; j++){
			g[x][j].push_back(0);
			h[x][j].push_back(0);
		}
	}
	int res=0;
	for(int i=0; i<(int)son[x].size(); i++){
		int v=son[x][i];
		if(i==0){
			for(int j=1; j<=siz[v]; j++){
				if(!f[v][j]) continue;
				g[x][j][i]=f[v][j];
			}
			res=siz[v];
		}else{
			for(int k=1; k<=res; k++){
				if(!g[x][k][i-1]) continue;
				for(int j=1; j<=siz[v]; j++){
					if(!f[v][j]) continue;
					g[x][j+k][i]=(g[x][j+k][i]+g[x][k][i-1]*f[v][j])%mod;
				}
			}
			res+=siz[v];
		}
	}
	if(x==2){
		air();
	}
	res=0;
	for(int i=son[x].size()-1; i>=0; i--){
		int v=son[x][i];
		if(i==(int)son[x].size()-1){
			for(int j=1; j<=siz[v]; j++){
				h[x][j][i]=f[v][j];
			}
			res=siz[v];
		}else{
			for(int k=1; k<=res; k++){
				if(!h[x][k][i+1]) continue;
				for(int j=1; j<=siz[v]; j++){
					if(!f[v][j]) continue;
					h[x][j+k][i]=(h[x][j+k][i]+h[x][k][i+1]*f[v][j])%mod;
				}
			}
			res+=siz[v];
		}
	}
	res=0;
	for(int i=0; i<(int)son[x].size(); i++){
		int v=son[x][i];
		if(son[x].size()==1){
			for(int j=1; j<=siz[v]; j++){
				f[x][j+1]=f[v][j];
				a[v]=(a[v]+f[v][j])%mod;
			}
			continue;
		}
		for(int j=1; j<=siz[x]; j++){
			t[j]=0;
		}
		if(i==0){
			for(int j=1; j<=siz[x]-1-siz[v]; j++){
				t[j]=h[x][j][i+1];
			}
		}else{
			if(i==(int)son[x].size()-1){
				for(int j=1; j<=siz[x]-1-siz[v]; j++){
					t[j]=g[x][j][i-1];
				}
			}else{
				for(int j=1; j<=res; j++){
					if(!g[x][j][i-1]) continue;
					for(int k=1; k<=siz[x]-1-siz[v]-res; k++){
						if(!h[x][k][i+1]) continue;
						t[j+k]=(t[j+k]+g[x][j][i-1]*h[x][k][i+1])%mod;
					}
				}
			}
		}
		res+=siz[v];
		for(int j=1; j<=siz[x]-1-siz[v]; j++){
			if(!t[j]) continue;
			for(int k=1; k<=siz[v]; k++){
				ll Res=f[v][k]*k%mod*t[j]%mod*inv[j+k]%mod;
				f[x][k+1]=(f[x][k+1]+Res)%mod;
				a[v]=(a[v]+Res)%mod;
			}
		}
	}
	f[x][1]=1;
	for(int i=2; i<=n; i++){
		f[x][1]=(f[x][1]-f[x][i]+mod)%mod;
	}
	return;
}
void calc(int x,int fa){
	s[x]=s[fa]+a[x];
	for(int i=ls[x]; i; i=nx[i]){
		if(e[i]==fa) continue;
		calc(e[i],x);
	}
	return;
}
void main_(){
	for(int i=1; i<=em; i++){
		e[i]=nx[i]=0;
	}
	em=0;
	for(int i=1; i<=n; i++){
		ls[i]=0;
		for(int j=1; j<=n; j++){
			f[i][j]=0;
			g[i][j].clear();
			g[i][j].shrink_to_fit();
			h[i][j].clear();
			h[i][j].shrink_to_fit();
		}
		son[i].clear();
		son[i].shrink_to_fit();
		a[i]=s[i]=0;
	}
	ans=0;
	scanf("%d",&n);
	for(int i=1; i<n; i++){
		int u,v;
		scanf("%d%d",&u,&v);
		insert(u,v);
		insert(v,u);
	}
	dfs(1,0);
	for(int i=2; i<=n; i++){
		a[i]=(1-a[i]+mod)%mod;
	}
	calc(1,0);
	for(int i=1; i<=n; i++){
		ans=(ans+s[i])%mod;
	}
	printf("%lld\n",ans);
	return;
}
void init(){
	for(int i=1; i<=1500; i++){
		inv[i]=qpow(i,mod-2);
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&cid,&T);
	init();
	while(T--){
		main_();
	}
	// while(1){

	// }
	// printf("%d\n",clock());
	return 0;
}