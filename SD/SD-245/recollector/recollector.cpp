#include<bits/stdc++.h>
using namespace std;
#define gc getchar
typedef long long ll;
#define int long long
typedef __int128 lll;
bool __(char ch){return ch>='0'&&ch<='9';}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gc();
	while(!__(ch)&&ch!=EOF)sgn|=(ch=='-'),ch=gc();
	while(__(ch))x=(x*10)+(ch^48),ch=gc();
	if(sgn==1)x=-x;
}
template<class T,class ...T1> inline void read(T &x,T1 &...x1){
	read(x);
	read(x1...);
}
int c,T,n;
const int N=5005;
const ll mod=998244353;
vector<int>V[N];
ll ksm(ll x,ll y,ll z){
	ll ans=1;
	while(y){
		if(y&1)ans=ans*x%z;
		x=x*x%z;
		y>>=1;
	}
	return ans;
}
void add_edge(int u,int v){
	V[u].push_back(v);
	V[v].push_back(u);
}
int siz[N],mx[N];
void dfs(int u,int fa){
	siz[u]=1;mx[u]=1;
	for(auto t:V[u]){
		if(t==fa)continue;
		dfs(t,u);
		siz[u]+=siz[t];
		mx[u]=max(mx[u],mx[t]+1);
	}
}
ll g[N][N],f[N],p[N],c2[N],c1[N],dp[N][N];
void dfs1(int u,int fa){
	for(auto t:V[u]){
		if(t==fa)continue;
		dfs1(t,u);
	}
	if(siz[u]==1){g[u][1]=0;dp[u][1]=1;return;}
	for(auto t:V[u]){
		if(t==fa)continue;
		int sz=0;
		for(int i=0;i<=mx[u];i++)p[i]=-0x3f3f3f3f,c1[i]=-0x3f3f3f3f;
		int ck=0;
		for(auto t1:V[u]){
			if(t==t1||t1==fa)continue;
			if(ck==0){
				for(int i=mx[t1];i>=1;i--)p[i]=g[t1][i],c1[i]=dp[t1][i];
				ck=1;
				sz=mx[t1];
				continue;
			}
			for(int c=0;c<=sz+mx[t1];c++){
				f[c]=-0x3f3f3f3f;c2[c]=-0x3f3f3f3f;
			}
			for(int i=sz;i>=1;i--){
				for(int j=mx[t1];j>=1;j--){
					if(g[t1][j]<0||p[i]<0||c1[i]<0)continue;
					if(c2[i+j]>=0)(c2[i+j]+=c1[i]*dp[t1][j])%=mod;
					else (c2[i+j]=c1[i]*dp[t1][j])%=mod;
					if(f[i+j]>=0)(f[i+j]+=p[i]*dp[t1][j]%mod+g[t1][j]*c1[i]%mod)%=mod;
					else (f[i+j]=p[i]*dp[t1][j]%mod+g[t1][j]*c1[i]%mod)%=mod;
				}
			}
			sz+=mx[t1];
			for(int i=sz;i>=0;i--)p[i]=f[i],c1[i]=c2[i];
		}
		if(ck==0){
			for(int i=1;i<=mx[t];i++){
				g[u][i+1]=g[t][i];
				dp[u][i+1]=dp[t][i];
			}
			continue;
		}
		//if(t==7)cout<<c1[4]<<"!"<<c1[3]<<endl;
		for(int i=1;i<=mx[t];i++){
			for(int j=1;j<=sz;j++){
				if(g[t][i]<0||p[j]<0||c1[j]<0)continue;
				if(g[u][i+1]<0)g[u][i+1]=0;
				if(dp[u][i+1]<0)dp[u][i+1]=0;
				//if(t==7)cout<<j<<endl; 
				g[u][i+1]+=(p[j]*dp[t][i]%mod+g[t][i]*c1[j]%mod+(siz[u]-1-siz[t])*dp[t][i]%mod*c1[j]%mod)*ksm(j+i,mod-2,mod)%mod*i%mod;
				g[u][i+1]%=mod;
				dp[u][i+1]+=dp[t][i]*c1[j]%mod*ksm(i+j,mod-2,mod)%mod*i%mod;
				dp[u][i+1]%=mod;
			}
		}
	}
}
void solve(){
	memset(dp,-0x3f,sizeof(dp));
	memset(g,-0x3f,sizeof(g));
	read(n);
	for(int i=1;i<=n;i++)V[i].clear();
	for(int i=1;i<n;i++){
		int u,v;read(u,v);
		add_edge(u,v);
	}
	dfs(1,0);
	dfs1(1,0);
	ll ans=0;
//	cerr<<g[1][2]<<" "<<g[1][3]<<endl; 
	for(int i=1;i<=n;i++){
		if(g[1][i]>=0)(ans+=g[1][i])%=mod;
	}
	printf("%lld\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(c,T);
	while(T--)solve();
	return 0;
}
/*
5
1 2
1 3
2 4
2 5

*/
