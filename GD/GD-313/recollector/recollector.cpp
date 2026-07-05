#include<bits/stdc++.h>
using namespace std;
const int N=5050;
typedef long long ll;
const ll mod=998244353;
int C,T;
int n;
vector<int> G[N];
ll qb[N],siz[N];
ll f[N][N],g[N][N][2],maf[N],mag[N],mif[N],mig[N];//点 i 重链为 j 的概率，累计长链和为 j 的概率 
ll rg[N],cg[N];
int zt[N];
ll ans=0;
ll Inv[1000050];
inline ll inv(ll a){
	if(a<=1000000 && Inv[a]!=0) return Inv[a];
	ll b=mod-2,res=1;
	while(b){
		if(b&1) res=res*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return res;
}
inline void check(ll x){
	for(ll i=2;i<20000;i++){
		ll d=x*i%mod;
		if(d<=20000){
			cout<<d<<"/"<<i<<" ";
			return;
		}
	}
}
inline void ddd(int p){
	cout<<p<<'\n';
	cout<<mif[p]<<" "<<maf[p]<<" "<<mig[p]<<" "<<mag[p]<<'\n';
	for(int i=mif[p];i<=maf[p];i++) check(f[p][i]);
	cout<<'\n';
	for(int i=mig[p];i<=mag[p];i++) check(g[p][i][zt[p]]);
	cout<<'\n'<<'\n';
}
void dfs(int p,int fa){
//	cout<<"IN:"<<p<<endl;
	qb[p]=0;
	zt[p]=0;
	f[p][1]=1;
	maf[p]=mif[p]=1;
	g[p][0][zt[p]]=1;
	mag[p]=mig[p]=0;
	siz[p]=1;
//	cout<<"ZT:"<<p<<" "<<zt[p]<<'\n';
	for(auto v:G[p]){
		if(v==fa) continue;
		dfs(v,p);
		siz[p]+=siz[v];
		for(int i=mif[v];i<=maf[v];i++){
			for(int j=mig[p];j<=mag[p];j++){
				g[p][i+j][zt[p]^1]=(g[p][i+j][zt[p]^1]+f[v][i]*g[p][j][zt[p]]%mod)%mod;
//				cout<<"HELLO:"<<p<<" "<<zt[p]<<" "<<v<<" "<<i<<" "<<j<<" "<<f[v][i]<<" "<<g[p][j][zt[p]]<<'\n';
			}
		}
		mag[p]+=maf[v];
		zt[p]^=1;
		if(mif[p]==1) mif[p]=mif[v]+1;
		else mif[p]=min(mif[p],mif[v]+1);
		mig[p]+=mif[v];
		maf[p]=max(maf[p],maf[v]+1);
//		ddd(p);
	}
//	ddd(p);
	for(auto v:G[p]){
		if(v==fa) continue;
		for(int i=0;i<=mag[p];i++){
			rg[i]=0;
			cg[i]=g[p][i][zt[p]];
		}
		for(int i=mig[p];i<=mag[p]-maf[v]+mif[v];i++){
			rg[i-mif[v]]=cg[i]*inv(f[v][mif[v]])%mod;
			for(int j=mif[v]+1;j<=maf[v];j++){
				cg[i-mif[v]+j]=((cg[i-mif[v]+j]-rg[i-mif[v]]*f[v][j]%mod)%mod+mod)%mod;
			}
		}
		for(int i=mif[v];i<=maf[v];i++){
			for(int j=mig[p]-mif[v];j<=mag[p]-maf[v];j++){
				ll tmp=f[v][i]*rg[j]%mod*(ll)(i)%mod*inv(i+j)%mod;
				f[p][i+1]=(f[p][i+1]+tmp)%mod;
				qb[v]=(qb[v]+tmp)%mod;
			}
		}
		ans=(ans+siz[v]*(1+mod-qb[v])%mod)%mod;
//		cout<<"GX:"<<v<<" "<<siz[v]<<" ";
//		check((1+mod-qb[v])%mod);
//		cout<<'\n';
	}
//	ddd(p);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	for(int i=1;i<=1000000;i++) Inv[i]=inv(i);
//	cout<<35*inv(6)%mod<<'\n';
	while(T--){
		cin>>n;
		memset(f,0,sizeof f);
		memset(g,0,sizeof g);
		ans=0;
		for(int i=1;i<=n;i++) G[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].emplace_back(v);
			G[v].emplace_back(u);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
/*
0 1
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 193
5 9

0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4

*/
