#include<bits/stdc++.h>
#define int long long
using namespace std;using ll=long long;const int N=5e3+2,MOD=998244353;
int inv[N],n,dp[N][N],ans,sz[N];vector<int> v[N],g[N];
inline void add(int &x,int y){(((x+=y)>=MOD)?x-=MOD:0);}
inline int qpow(ll x,int y=MOD-2){
	ll res=1;
	while(y){
		if(y&1)(res*=x)%=MOD;
		(x*=x)%=MOD,y>>=1;
	}
	return res;
}
inline void init(int _n){for(int i=1;i<=_n;i++)inv[i]=qpow(i);}
struct Node{
	int L,sz,f[N];
	inline void copy(Node &t){
		L=t.L,sz=t.sz;
		for(int i=L;i<=sz;i++)f[i]=t.f[i];
	}
	inline void ins(Node &t){
		for(int i=sz+1;i<=sz+t.sz;i++)f[i]=0;
		for(int i=sz;i>=L;i--)if(f[i]){
			for(int j=t.L;j<=t.sz;j++)if(t.f[j])add(f[i+j],1LL*f[i]*t.f[j]%MOD);
			f[i]=0;
		}
		sz+=t.sz,L+=t.L;
	}
}F[22],T[N];
inline void solve(int x,int l,int r,int dep){
	if(l==r){
		int t=g[x][l];
		for(int i=F[dep-1].L;i<=F[dep-1].sz;i++)if(F[dep-1].f[i])for(int j=T[t].L;j<=T[t].sz;j++)if(dp[t][j])
			add(dp[x][j+1],(1LL*dp[t][j]*F[dep-1].f[i]%MOD*j%MOD*inv[i+j]%MOD));
		return;
	}
	int SZ=0,mid=l;
	for(int i=l;i<=r;i++)SZ+=sz[g[x][i]];
	int now=0;
	for(int i=l;i<=r;i++){
		now+=sz[g[x][i]];
		if(i==r-1||(now<=SZ/2&&now+sz[g[x][i+1]]>SZ/2)){mid=i;break;}
	}
	F[dep].copy(F[dep-1]);
	for(int i=l;i<=mid;i++)F[dep].ins(T[g[x][i]]);
	solve(x,mid+1,r,dep+1),F[dep].copy(F[dep-1]);
	for(int i=mid+1;i<=r;i++)F[dep].ins(T[g[x][i]]);
	solve(x,l,mid,dep+1);
}
inline void dfs(int x,int fa){
	memset(dp[x],0,sizeof(dp[x]));
	if(!(v[x].size()-(fa>0))){sz[x]=dp[x][1]=1;return;}
	int p[2][N],S[2][N];memset(p,0,sizeof(p)),memset(S,0,sizeof(S)),p[1][0]=1,sz[x]=1;
	for(int t:v[x])if(t!=fa)g[x].emplace_back(t),dfs(t,x);
	for(int t:v[x])if(t!=fa){
		add(ans,sz[t]),swap(p[0],p[1]),swap(S[0],S[1]),
		memset(p[1],0,sizeof(p[1])),memset(S[1],0,sizeof(S[1]));
		for(int i=0;i<=sz[x];i++)if(p[0][i])for(int j=1;j<=sz[t];j++)if(dp[t][j]){
			add(p[1][i+j],(1LL*p[0][i]*dp[t][j]%MOD)),
			add(S[1][i+j],(1LL*dp[t][j]*(S[0][i]+1LL*p[0][i]*j%MOD*sz[t]%MOD))%MOD);
		}
		sz[x]+=sz[t];
	}
	for(int i=0;i<(int)g[x].size();i++){
		int t=g[x][i];T[t].sz=-1e9,T[t].L=1e9;
		for(int j=1;j<=sz[t];j++){
			T[t].f[j]=dp[t][j];
			if(dp[t][j])T[t].L=min(T[t].L,j),T[t].sz=max(T[t].sz,j);
		}
	}
	F[0].L=F[0].sz=0,F[0].f[0]=1,solve(x,0,g[x].size()-1,1);
	for(int i=1;i<=sz[x];i++)add(ans,MOD-(1LL*S[1][i]*inv[i])%MOD);
}
signed main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	init(5e3);int _C,_T;cin>>_C>>_T;
	while(_T--){
		cin>>n;
		for(int i=1;i<=n;i++)v[i].clear(),g[i].clear();
		for(int i=1,x,y;i<n;i++)cin>>x>>y,v[x].emplace_back(y),v[y].emplace_back(x);
		ans=0,dfs(1,0),cout<<ans<<"\n";
	}
	return 0;
}