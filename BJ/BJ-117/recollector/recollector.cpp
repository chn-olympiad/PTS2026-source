#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
#define cin slkdfjs
#define cout lksjfds
ifstream cin("recollector.in");
ofstream cout("recollector.out");
const int MOD=998244353;
const int MAXN=5002;
int tc,T;
int ksm(int a,int b){
	int ans=1;
	while(b){
		if(b&1){
			ans=1ll*ans*a%MOD;
		}
		a=1ll*a*a%MOD;
		b>>=1;
	}
	return ans;
}
int inv(int x){
	return ksm(x,MOD-2);
}
ll frac(int a,int b){
	return 1ll*a*inv(b)%MOD;
}
int n,sz[MAXN],ln[MAXN],g[MAXN],gg[MAXN];
std::vector<int>adj[MAXN];
int Inv[MAXN*2],nm[MAXN];
int ans;
vector<pair<int,int>>f[MAXN];
void dfs(int u,int fa){
	sz[u]=1;
	ln[u]=1;
	int sml=0;
	for(auto v:adj[u]){
		if(v==fa){
			continue;
		}
		dfs(v,u);
		sml+=ln[v];
		sz[u]+=sz[v];
		ln[u]=max(ln[u],ln[v]+1);
	}
	if(sz[u]==1){
		f[u].push_back({1,1});
		return;
	}
	rep(i,1,ln[u]){
		nm[i]=0;
	}
	for(auto v:adj[u]){
		if(v==fa){
			continue;
		}
		sml=0;
		g[0]=1;
		vector<int>yz;
		yz.push_back(0);
		for(auto k:adj[u]){
			if(k==fa||k==v){
				continue;
			}
			sml+=ln[k];
			vector<int>nyz;
			for(auto pl:f[k]){
				int i=pl.first;
				for(auto j:yz){
					if(j<=sml-i){
						gg[i+j]+=(1ll*g[j]*pl.second)%MOD;
						if(gg[i+j]>=MOD){
							gg[i+j]-=MOD;
						}
						nyz.push_back(i+j);
					}
				}
			}
			if(nyz.size()!=1){
				sort(nyz.begin(),nyz.end());
				nyz.erase(unique(nyz.begin(),nyz.end()),nyz.end());
			}
			for(auto p:yz){
				g[p]=0;
			}
			for(auto p:nyz){
				g[p]=gg[p];
				gg[p]=0;
			}
			yz=nyz;
		}
		int gl=0;
		// rep(i,0,sml){
		// 	cout<<u<<" "<<v<<" "<<i<<" "<<g[i]<<"\n";
		// }
		for(auto pl:f[v]){
			int zl=0,i=pl.first;
			for(auto j:yz){
				zl+=1ll*g[j]*pl.second%MOD*i%MOD*Inv[j+i]%MOD;
				// cout<<j<<" "<<i<<" "<<g[j]<<" "<<f[v][i]<<" "<<i<<"/"<<i+j<<" "<<1ll*i%MOD*inv(j+i)%MOD<<"\n";
				if(zl>=MOD){
					zl-=MOD;
				}
			}
			nm[i+1]+=zl;
			if(nm[i+1]>=MOD){
				nm[i+1]-=MOD;
			}
			gl+=zl;
			if(gl>=MOD){
				gl-=MOD;
			}
		}
		rep(i,0,sml){
			g[i]=0;
			gg[i]=0;
		}
		// cout<<v<<" "<<gl<<"\n";
		ans+=(1ll*(1-gl+MOD)%MOD*sz[v]%MOD);
		ans%=MOD;
	}
	rep(i,1,ln[u]){
		if(nm[i]){
			f[u].push_back({i,nm[i]});
		}
		// cout<<"A"<<u<<" "<<i<<" "<<f[u][i]<<"\n";
	}
	for(auto v:adj[u]){
		if(v!=fa){
			f[v].clear();
		}
	}
}
map<int,int>nv;
void Do(int tt){
	n=4995;
	cin>>n;
	if(n==1){
		cout<<0<<"\n";
		return;
	}
	rep(i,1,n){
		adj[i].clear();
	}
	ans=0;
	memset(g,0,sizeof g);
	memset(gg,0,sizeof gg);
	memset(f,0,sizeof f);
	memset(sz,0,sizeof sz);
	memset(ln,0,sizeof ln);
	rep(i,1,n-1){
		int u,v;
		u=1,v=i+1;
		cin>>u>>v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	if(adj[1].size()==n-1){
		cout<<n-2<<"\n";
		return;
	}
	dfs(1,0);
	cout<<ans<<"\n";
}
int main(){
	rep(i,1,MAXN*2-1){
		Inv[i]=inv(i);
	}
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	// T=5;
	cin>>tc>>T;
	rep(i,1,T){
		Do(i);
	}
	return 0;
}
