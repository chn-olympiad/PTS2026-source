#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int N=5e3+10;
const int MOD=998244353;
int n,ans,inv[100010],siz[N];
vector<int> e[N];
map<int,int> dp[N];
void add(int u,int v){e[u].push_back(v);}
int qpow(int a,int x){
	int res=1;
	while(x){
		if(x&1) (res*=a)%=MOD;
		(a*=a)%=MOD;
		x>>=1;
	}
	return res;
}
void dfs(int u,int fa){
	siz[u]=1;
	int cnt=0;
	for(int v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		cnt++;
	}
	if(!cnt){
		dp[u][1]=1;
		return;
	}
	map<int,int> f[e[u].size()+5],g[e[u].size()+5];
	cnt=0;
	f[cnt][0]=1;
	for(int v:e[u]){
		if(v==fa) continue;
		cnt++;
		for(pair<int,int> x:f[cnt-1])
			for(pair<int,int> y:dp[v])
				f[cnt][x.first+y.first]=(f[cnt][x.first+y.first]+x.second*dp[v][y.first]%MOD)%MOD;
	}
	cnt=e[u].size();
	g[cnt][0]=1; 
	for(int i=e[u].size()-1;i>=0;i--){
		int v=e[u][i];
		if(v==fa) continue;
		cnt--;
		for(pair<int,int> x:g[cnt+1])
			for(pair<int,int> y:dp[v])
				g[cnt][x.first+y.first]=(g[cnt][x.first+y.first]+x.second*dp[v][y.first]%MOD)%MOD;
	}
	cnt=0;
	for(int v:e[u]){
		if(v==fa) continue;
		cnt++;
		for(pair<int,int> x:f[cnt-1]){
			for(pair<int,int> y:g[cnt+1]){
				for(pair<int,int> z:dp[v]){
					int p;
					if(1<=x.first+y.first+z.first&&x.first+y.first+z.first<=100000) p=z.first*inv[x.first+y.first+z.first]%MOD;
					else p=z.first*qpow(x.first+y.first+z.first,MOD-2)%MOD;
					dp[u][z.first+1]=(dp[u][z.first+1]+p*x.second%MOD*y.second%MOD*dp[v][z.first]%MOD)%MOD;
					ans=(ans+(1+MOD-p)%MOD*x.second%MOD*y.second%MOD*dp[v][z.first]%MOD*siz[v]%MOD)%MOD;
				}
			}
		}
	}
}
void solve(){
	cin>>n;
	add(1,0);
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v),add(v,u);
	}
	dfs(1,0);
	cout<<ans<<endl;
	ans=0;
	for(int i=0;i<=n;i++){
		e[i].clear();
		dp[i].clear();
		siz[i]=0;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=100000;i++)	inv[i]=qpow(i,MOD-2);
	int c,T;cin>>c>>T;
	while(T--) solve();
	return 0;
}  
