#include <bits/stdc++.h>
#define ll long long
#define lowbit(x) (x&-x)
#define mk make_pair
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define PIL pair<int,ll>
#define PLI pair<ll,int>
#define N 5005
#define mod 998244353
using namespace std;
struct mint{
	int x;
	mint(ll y=0,int fg=0){
		if(fg)x=(int)(y);
		else x=(int)((y%mod+mod)%mod);
	}
	friend mint ksm(mint a,ll b);
	const mint inv(){
		return ksm(*this,mod-2);
	}
};
mint operator +(const mint a,const mint b){
	int res=a.x+b.x;
	if(res>=mod)res-=mod;
	return mint(res,1);
}
mint operator -(const mint a,const mint b){
	int res=a.x-b.x;
	if(res<0)res+=mod;
	return mint(res,1);
}
mint operator *(const mint a,const mint b){
	return mint(1ll*a.x*b.x%mod,1);
}

mint operator +=(mint &a,const mint b){
	a=a+b;
	return a;
}
mint operator -=(mint &a,const mint b){
	a=a-b;
	return a;
}
mint operator *=(mint &a,const mint b){
	a=a*b;
	return a;
}
mint ksm(mint a,ll b){
	mint res(1,1);
	for(;b;b>>=1,a*=a)
		if(b&1)res*=a;
	return res;
}
istream& operator >>(istream& in,mint &b){
	ll y;
	in>>y;
	b=mint(y);
	return in;
}
ostream& operator <<(ostream& out,mint b){
	return out<<b.x;
}
int n;
vector<int> mp[N];
mint f[N][N],g[N][N];
mint ni[N];
mint g1[N],g2[N],g3[N],g4[N]; 
int len[N],son[N];
int siz[N];
ll ans;
void dfs(int u,int fa){
	len[u]=1;
	siz[u]=1;
	son[u]=0;
	int t=0;
	int he=0;
	for(int v:mp[u]){
		if(v==fa)continue;
		dfs(v,u);
		he+=len[v];
		siz[u]+=siz[v];
		t+=siz[v];
		if(len[v]+1>len[u]){
			len[u]=len[v]+1;
			son[u]=v;
		}
	}
	if(len[u]==1){
		f[u][1]=0;
		g[u][1]=1;
		return ;
	}
	memset(g1,0,sizeof(g1));
	memset(g2,0,sizeof(g2));
	g2[0]=1;
	int s=0;
	for(int v:mp[u]){
		if(v==fa)continue;
		memset(g3,0,sizeof(g3));
		memset(g4,0,sizeof(g4));
		for(int j=0;j<=s;++j){
			for(int k=1;k<=len[v];++k){
				g4[j+k]+=g2[j]*g[v][k];
				g3[j+k]+=g1[j]*g[v][k]+g2[j]*f[v][k];
			}
		}
		s+=len[v];
		for(int j=0;j<=s;++j){
			g1[j]=g3[j],g2[j]=g4[j];
		}
	}
//	cerr<<u<<' '<<t<<"::\n";
//	for(int j=0;j<=s;++j){
//		cerr<<j<<' '<<g1[j]<<' '<<g2[j]<<"[[\n";
//	}
	for(int v:mp[u]){
		if(v==fa)continue;
		int wei=-1;
		for(int k=1;k<=len[v];++k){
			if(g[v][k].x!=0){
				wei=k;
				break;
			}
		}
		if(wei==-1){
//			cerr<<"gg\n";
			continue;
		}
		mint nn=g[v][wei].inv();
		for(int j=0;j<=s-len[v];++j){
			g1[j]=g2[j]=0;
			
			mint sum=g2[j+wei];
			for(int k=wei+1;k<=len[v];++k){
				sum-=g2[j+wei-k]*g[v][k];
			}
			
			sum*=nn;
			g2[j]=sum;
			mint sum2=g1[j+wei];
			for(int k=wei+1;k<=len[v];++k){
				sum2-=g1[j+wei-k]*g[v][k]+g2[j+wei-k]*f[v][k];
			}
			sum2-=g2[j]*f[v][wei];
			sum2*=nn;
			g1[j]=sum2;
		}
//		cerr<<u<<' '<<v<<"::\n";
//		for(int j=0;j<=s;++j){
//			cerr<<j<<' '<<g1[j]<<' '<<g2[j]<<"[[\n";
//		}
		for(int j=0;j<=s-len[v];++j){
			for(int k=1;k<=len[v];++k){
				g[u][k+1]+=g2[j]*g[v][k]*ni[j+k]*k;
				f[u][k+1]+=ni[j+k]*k*(g1[j]*g[v][k]+g2[j]*f[v][k]+g2[j]*g[v][k]*(t-siz[v]));
			}
		}
		memset(g3,0,sizeof(g3));
		memset(g4,0,sizeof(g4));
		for(int j=0;j<=s-len[v];++j){
			for(int k=1;k<=len[v];++k){
				g4[j+k]+=g2[j]*g[v][k];
				g3[j+k]+=g1[j]*g[v][k]+g2[j]*f[v][k];
			}
		}
		for(int j=0;j<=s;++j){
			g1[j]=g3[j],g2[j]=g4[j];
		}
	}
}

void solve(){
	cin>>n;
	for(int i=1;i<n;++i){
		int u,v;
		cin>>u>>v;
		mp[u].push_back(v);
		mp[v].push_back(u);
	}
	ni[0]=1;
	for(int i=1;i<=n+1;++i){
		ni[i]=ksm(mint(i),mod-2);
	}
//	ans=0;
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	dfs(1,0);
	mint ans=0;
	for(int i=1;i<=n;++i){
		ans+=f[1][i];
	}
//	cerr<<4*ksm(mint(3),mod-2)<<"oo\n";
	cout<<ans<<'\n';
//	for(int i=1;i<=n;++i){
//		cerr<<i<<' '<<len[i]<<"::\n";
//		for(int j=1;j<=len[i];++j){
//			cerr<<i<<" "<<j<<" "<<f[i][j]<<' '<<g[i][j]<<"oo\n";
//		}
//	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int tt;
	cin>>tt>>tt;
	while(tt--){
		solve();
		for(int i=1;i<=n;++i){
			mp[i].clear();
		}
	}
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
