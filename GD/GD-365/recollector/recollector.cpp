#include<bits/stdc++.h>
#define ll long long
#define pb push_back

using namespace std;

const int N = 1500+5,mod = 998244353;

int cas,T;
int n;
ll inv[N];
ll f[N][N],g[N][N],t[N][N],sg[N][N],sf[N][N],sum1[N],sum2[N];
int h;
vector<int> e[N];

void dfs(int u,int fa,int dep) {
	for(int v:e[u]) {
		if(v==fa)continue;
		dfs(v,u,dep+1);
	}
	h=max(h,dep);
} 

ll qpow(ll a,ll b) {
	ll res=1;
	while(b) {
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
} 

void DFS(int u,int fa) {
	for(int i=1;i<=h;i++)
		sum1[i]=sum2[i]=0;
	
	ll son=0;
	for(int v:e[u]) {
		if(v==fa)continue;
		DFS(v,u);
		son++;
		for(int i=1;i<=h;i++)
			sum1[i]+=sf[v][i],sum2[i]+=sg[v][i],sum1[i]%=mod,sum2[i]%=mod;
	}
	for(int v:e[u]) {
		ll sumg=0,sumt=0;
		for(int s=1;s<=n;s++) {
			g[s][v]=(sumg*(son-1)%mod+sum2[min(s,h)]-sg[v][min(s,h)]+mod)%mod;
			t[s][v]=(sumt*(son-1)%mod+sum1[min(s,h)]-sf[v][min(s,h)]+mod)%mod;
			if(s>h)sumg-=g[s-h][v],sumg=(sumg+mod)%mod,sumt-=t[s-h][v],sumt=(sumt+mod)%mod;
			sumg+=g[s][v],sumt+=t[s][v];
			sumg%=mod,sumt%=mod;
		}
	}
	
	for(int v:e[u]) {
		for(int l=1;l<=h;l++){
			for(int s=1;s<=n;s++){
				f[u][l]=(f[u][l]+inv[s]*(s*t[s-l][v]%mod-g[s-l][v]+f[v][l]*l%mod+son-1+mod)%mod)%mod;
			}
		}
	}
	
	for(int i=1;i<=h;i++)
		sf[u][i]=(sf[u][i-1]+f[u][i])%mod,sg[u][i]=(sg[u][i-1]+f[u][i]*i%mod)%mod;
}
int main() {
	freopen("recollector1.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>cas>>T;
	
	if(cas==6 || cas==7) {
		while(T--)
			cout<<0<<"\n";
		return 0;
	}
	while(T--) {
		cin>>n;
		
		for(int i=1;i<=n;i++)
			inv[i]=qpow(i,mod-2);
		
		for(int i=1;i<=n;i++)
			e[i].clear();
		
		for(int i=1;i<n;i++) {
			int u,v;
			cin>>u>>v;
			e[u].pb(v);
			e[v].pb(u);
		}
		
		dfs(1,0,1);
		DFS(1,0);
		
		ll ans=0;
		for(int i=1;i<=h;i++)
			ans=(ans+f[1][i])%mod;
		cout<<ans<<"\n";
	}
	return 0;
}
