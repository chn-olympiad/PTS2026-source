#include <bits/stdc++.h>
#define fi first
#define se second
#define mk make_pair
#define pr pair<int,int>
#define ls(rt) s[rt].ls
#define rs(rt) s[rt].rs
#define lb(x) ((x)&-(x))
#define pct(x) __builtin_popcountll(x)
#define wei(x) (63-__builtin_clz(x))
#define ll long long
#define For(i,l,r) for(int i=(l);i<=(r);i++)
#define Rep(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
const int N=5003,mod=998244353;
int n,cid,T,len[N],siz[N],inv[N];
vector<int>son[N];
ll g[N],h[N],f[N][N],ans;
ll qsm(ll x,int op=mod-2){
	ll sum=1;
	while(op){
		if(op&1) sum=sum*x%mod;
		x=x*x%mod,op>>=1;
	}return sum;
}
void dfs(int u,int fa){
	len[u]=0;
	siz[u]=1;
	for(int i:son[u])
		if(i!=fa) dfs(i,u),len[u]=max(len[u],len[i]),siz[u]+=siz[i];
	++len[u];
	if(len[u]==1) return f[u][1]=1,void();
	int sum=0,v,mxlen=0,now;
	for(int now:son[u])if(now!=fa){
		sum=0;
		g[0]=1;
		for(int v:son[u])
			if(v!=now&&v!=fa){
				For(i,1,len[v])
				if(f[v][i])
				For(j,0,sum)	
					h[j+i]+=g[j]*f[v][i]%mod;
				sum+=len[v];
				For(j,0,sum) g[j]=h[j]%mod,h[j]=0;
			}
		For(i,1,len[now])
		For(j,0,sum)
			f[u][i+1]+=g[j]*i%mod*inv[i+j]%mod*f[now][i]%mod,ans=(ans+g[j]*i%mod*inv[i+j]%mod*f[now][i]%mod*siz[now])%mod;
		For(i,0,sum) g[i]=0;
	}For(i,1,len[u]) f[u][i]%=mod; 
//	cout<<u<<":\n";
//	For(i,1,len[u]) cout<<f[u][i]<<"\n";
////	cout<<"\n";
}
void MAIN_solve(){
	cin>>n;
	ans=0;
	int x,y;
	For(i,2,n){
		cin>>x>>y;
		son[x].push_back(y);
		son[y].push_back(x);
	}
	dfs(1,0);
	For(i,1,n)
	For(j,0,len[i])
		f[i][j]=0;
	ans=(mod-ans)%mod;
	For(i,1,n) ans=(ans+siz[i]-1)%mod,son[i].clear();
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	For(i,1,5000) inv[i]=qsm(i);
	cin>>cid>>T;
	while(T--) MAIN_solve();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
