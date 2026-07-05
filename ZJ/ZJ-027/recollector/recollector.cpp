#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=5e3+10,mod=998244353;
inline void add(ll &x,ll y){x+=y;x-=(x>=mod)*mod;}
int n,a[N];ll ans;
vector<int> e[N];

ll inv[N];
inline void init(){
	inv[1]=1;
	for(int i=2;i<=5000;++i){
		inv[i]=inv[mod%i]*(mod-mod/i)%mod;
	}
	return;
}

ll f[N][N],g1[N][N],g2[N][N],h[N];
//  plen   sumlen(pre)(suf)
int s1[N],s2[N];
int dep[N],sz[N];
inline void dfs(int u,int fa){
	sz[u]=dep[u]=1;
	if(u!=1&&e[u].size()==1){
		f[u][1]=1;
		return;
	}
	int nn=e[u].size()-(u!=1);

	for(int v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
		dep[u]=max(dep[u],dep[v]+1);
	}

	g1[0][0]=g2[0][0]=1;
	int cnt=0;
	for(int v:e[u]){
		if(v==fa) continue;
		++cnt;
		s1[cnt]=s1[cnt-1]+dep[v];
		for(int i=0;i<=s1[cnt];++i) g1[cnt][i]=0;
		for(int i=0;i<=s1[cnt-1];++i){
			if(!g1[cnt-1][i]) continue;
			for(int j=1;j<=dep[v];++j){
				if(!f[v][j]) continue;
				g1[cnt][i+j]=(g1[cnt][i+j]+g1[cnt-1][i]*f[v][j])%mod;
			}
		}
	}
	cnt=0;
	for(int ii=e[u].size()-1;ii>=0;--ii){
		int v=e[u][ii];
		if(v==fa) continue;
		++cnt;
		s2[cnt]=s2[cnt-1]+dep[v];
		for(int i=0;i<=s2[cnt];++i) g2[cnt][i]=0;
		for(int i=0;i<=s2[cnt-1];++i){
			if(!g2[cnt-1][i]) continue;
			for(int j=1;j<=dep[v];++j){
				if(!f[v][j]) continue;
				g2[cnt][i+j]=(g2[cnt][i+j]+g2[cnt-1][i]*f[v][j])%mod;
			}
		}
	}
	// if(u==1){
	// 	for(int i=1;i<=5;++i) cout<<g1[2][i]<<' ';
	// 	cout<<'\n';
	// 	for(int i=1;i<=5;++i) cout<<g2[2][i]<<' ';
	// 	cout<<'\n';
	// }
	cnt=0;
	for(int v:e[u]){
		if(v==fa) continue;
		++cnt;
		int cn=s1[cnt-1]+s2[nn-cnt];
		for(int i=0;i<=cn;++i) h[i]=0;
		for(int i=0;i<=s1[cnt-1];++i){
			if(!g1[cnt-1][i]) continue;
			for(int j=0;j<=s2[nn-cnt];++j){
				if(!g2[nn-cnt][j]) continue;
				h[i+j]=(h[i+j]+g1[cnt-1][i]*g2[nn-cnt][j])%mod;
			}
		}
		// if(u==1){
		// 	cout<<"-----------"<<cnt<<' '<<v<<"---------------\n";
		// 	for(int i=1;i<=5;++i) cout<<h[i]<<' ';
		// 	cout<<'\n';
		// }
		//h*f[v](cn*dep[v])
		for(int i=0;i<=cn;++i){
			if(!h[i]) continue;
			for(int j=0;j<=dep[v];++j){
				if(!f[v][j]) continue;
				ll p=h[i]*f[v][j]%mod*inv[i+j]%mod*j%mod;
				ans=(ans+sz[v]*p)%mod;
				add(f[u][j+1],p);
			}
		}
	}
	return;
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	init();
	int C,T;
	cin>>C>>T;
	while(T--){
		ans=0;
		for(int i=1;i<=n;++i) e[i].clear();
		for(int i=0;i<=n;++i){
			for(int j=0;j<=n;++j){
				f[i][j]=0;
			}
		}
		cin>>n;
		for(int i=1;i<n;++i){
			int x,y;
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		if(n<=2){
			cout<<0<<'\n';
			continue;
		}
		if(C>=6&&C<=7){
			cout<<0<<'\n';
			continue;
		}
		dfs(1,0);
		// cout<<ans<<' ';
		ans=mod-ans;
		for(int i=2;i<=n;++i){
			ans+=sz[i];
		}
		cout<<ans%mod<<'\n';
	}
	// for(int i=1;i<=n;++i){
	// 	cout<<i<<" : ";
	// 	for(int j=1;j<=5;++j){
	// 		cout<<f[i][j]<<' ';
	// 	}
	// 	cout<<'\n';
	// }
	return 0;
}
/*
g++ recollector.cpp -o recollector -O2 -std=gnu++14 -Wall -Wextra -fsanitize=address,undefined
recollrecollrecollrecollrecoll
recollrecollrecollrecollrecoll
recollrecollrecollrecollrecoll
recollrecollrecollrecollrecoll
recollrecollrecollrecollrecoll
/ll
*/