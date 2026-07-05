#include <bits/stdc++.h>
#define int long long
#define mid ((l+r)>>1)
#define lowbit(i) (i&(-i))
using namespace std;
const int mod=998244353,LIM=7e18;
inline void add(int &i,int j){
	i+=j;
	if(i>=mod) i-=mod;
}
inline int addv(int i,int j){
	i+=j;
	if(i>=mod) i-=mod;
	return i;
}
int qp(int a,int b){
	int ans=1;
	while(b){
		if(b&1) (ans*=a)%=mod;
		(a*=a)%=mod;
		b>>=1;
	}
	return ans;
}
int n; vector<int> vc[5005];
int dp[5005][5005],dep[5005],siz[5005];
int f[5005],g[5005],h[5005];
int seln0[5005];
int inv[5005];
int mlinv[5005][5005];
int ans;
void debug(int val){
	if(val==0) cout<<"0/1 ";
	else{
		for(int j=1;j<=1000;j++){
			if((val*j)%mod<=1000){
				cout<<(val*j)%mod<<"/"<<j<<" ";
				return ;
			}
		}
		cout<<val<<" ";
	}
}
void dfs0(int now,int fa){
	dep[now]=siz[now]=1; int sdep=0;
	for(auto v:vc[now]){
		if(v==fa) continue;
		dfs0(v,now);
		dep[now]=max(dep[now],dep[v]+1);
		siz[now]+=siz[v];
		sdep+=dep[v];
	}
	if(sdep==0){
		dp[now][0]=0,dp[now][1]=1;
		return ;
	}
	for(int i=0;i<=dep[now];i++) dp[now][i]=0;
	for(int i=1;i<=sdep;i++) f[i]=0; f[0]=1;
	int nsum=0;
	for(auto v:vc[now]){
		if(v==fa) continue;
		for(int j=1;j<=dep[v];j++) if(dp[v][j]!=0){
			seln0[v]=j;
			break;
		}
		int st=seln0[v];
		for(int i=0;i<=nsum+dep[v];i++) g[i]=0;
		for(int i=0;i<=nsum;i++) if(f[i]) for(int j=st;j<=dep[v];j++){
			g[i+j]+=f[i]*dp[v][j];
			if(g[i+j]>LIM) g[i+j]%=mod;
		}
		nsum+=dep[v];
		for(int i=0;i<=nsum;i++) f[i]=g[i]%mod;
	}
	// for(int i=0;i<=nsum;i++) debug(f[i]); cout<<"\n";
	for(auto v:vc[now]){
		if(v==fa) continue;
		for(int i=0;i<=nsum;i++) g[i]=0,h[i]=f[i];
		int st=seln0[v],iv=qp(dp[v][st],mod-2);
		for(int i=0;i<=nsum-dep[v];i++){
			g[i]=h[i+st]%mod*iv%mod; if(g[i]<0) g[i]+=mod;
			for(int j=st+1;j<=dep[v];j++){
				h[i+j]-=g[i]*dp[v][j];
				if(h[i+j]<-LIM) h[i+j]%=mod;
			}
		}
		int psel=0;
		for(int i=0;i<=nsum-dep[v];i++){
			if(!g[i]) continue;
			for(int j=st;j<=dep[v];j++){
				if(!dp[v][j]) continue;
				int coef=g[i]*mlinv[i+j][j]%mod*dp[v][j];
				dp[now][j+1]+=coef;
				psel+=coef;
				if(dp[now][j+1]>LIM) dp[now][j+1]%=mod;
				if(psel>LIM) psel%=mod;
			}
		}
		psel%=mod;
		(ans+=(mod+1-psel)*siz[v])%=mod;
	}
	int sum=0;
	for(int i=0;i<=dep[now];i++) dp[now][i]%=mod,add(sum,dp[now][i]);
	// cerr<<now<<"  ";
	// for(int i=0;i<=dep[now];i++) debug(dp[now][i]); cout<<sum<<"\n";
}
void solve(){
	cin>>n; for(int i=1;i<=n;i++) vc[i].clear(); ans=0;
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	dfs0(1,0);
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++) inv[i]=qp(i,mod-2);
	for(int i=1;i<=5000;i++){
		for(int j=1;j<=5000;j++) mlinv[i][j]=addv(mlinv[i][j-1],inv[i]);
	}
	int cid,t; cin>>cid>>t; while(t--) solve();
	return 0;
}
/*
1. multitest: test random order
2. multitest: endl before return
3. upper limit of binary search/long long
4. corner cases
5. non-void return value
6. fsanitize=undefined,address
7. random n in duipai
8. set.lower_bound
9. be careful with STL iterators

finally, glhf
*/