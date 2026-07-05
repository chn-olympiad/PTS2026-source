#include<bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define ALL(x) x.begin(),x.end()
#define debug(x) cerr<<"["<<#x<<"]: "<<x<<"\n";
using namespace std;
const int INF=1e18;
const int MOD1=1e9+7,MOD2=998244353;
const int MOD=MOD2;
const int N=5005;
int n;
vector<int> G[N];
int qpow(int x,int k){
	if(!k)return 1;
	int res=qpow(x,k/2);
	return (k%2?res*res%MOD*x%MOD:res*res%MOD);
}
int inv[N];
int siz[N];
int ans=0;
void init(){
	int mx=5000;
	for(int i=1;i<=mx;i++){
		inv[i]=qpow(i,MOD-2);
	}
}
int len[N];
int f[N],f2[N],f3[N][N];
int tmp[N][N];
int now;
int g[N][N],glen[N];
int h[N][N],hlen[N];
void calc(int l,int r,int d){
	if(l==r){
		glen[l]=now;
		for(int i=0;i<=now;i++){
			g[l][i]=f[i];
		}
		return;
	}
	int mid=(l+r)/2;
	int now_=now;
	for(int i=0;i<=now;i++){
		f3[d][i]=f[i];
	}
	for(int i=l;i<=mid;i++){
		for(int j=0;j<=now+len[i];j++){
			f2[j]=0;
		}
		for(int j=0;j<=now;j++){
			for(int k=0;k<=len[i];k++){
				f2[j+k]+=f[j]*tmp[i][k]%MOD;
				f2[j+k]%=MOD;
			}
		}
		now+=len[i];
		for(int j=0;j<=now;j++){
			f[j]=f2[j];
		}
	}
	calc(mid+1,r,d+1);
	now=now_;
	for(int i=0;i<=now;i++){
		f[i]=f3[d][i];
	}
	for(int i=mid+1;i<=r;i++){
		for(int j=0;j<=now+len[i];j++){
			f2[j]=0;
		}
		for(int j=0;j<=now;j++){
			for(int k=0;k<=len[i];k++){
				f2[j+k]+=f[j]*tmp[i][k]%MOD;
				f2[j+k]%=MOD;
			}
		}
		now+=len[i];
		for(int j=0;j<=now;j++){
			f[j]=f2[j];
		}
	}
	calc(l,mid,d+1);
}
void dfs(int u,int fa){
	siz[u]=1;
	for(auto v:G[u]){
		if(v==fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	if(G[u].size()==1){
		h[u][1]=1;
		hlen[u]=1;
		return;
	}
	int tot=0;
	for(auto v:G[u]){
		if(v==fa)continue;
		tot++;
		len[tot]=hlen[v];
		for(int i=0;i<=hlen[v];i++){
			tmp[tot][i]=h[v][i];
		}
	}
	//debug(u);
	//debug(tot);
	now=0;
	f[0]=1;
	calc(1,tot,0);
	tot=0;
	for(auto v:G[u]){
		if(v==fa)continue;
		tot++;
		//if(u==2){
		//	debug(v);
		//	debug(g[tot][1]);
		//	debug(h[v][1]);
		//}
		int sum=0;
		for(int i=0;i<=glen[tot];i++){
			for(int j=0;j<=hlen[v];j++){
				h[u][j+1]+=g[tot][i]*h[v][j]%MOD*j%MOD*inv[i+j]%MOD;
				h[u][j+1]%=MOD;
				sum+=g[tot][i]*h[v][j]%MOD*j%MOD*inv[i+j]%MOD;
				sum%=MOD;
			}
		}
		hlen[u]=max(hlen[u],hlen[v]+1);
		ans+=(siz[u]-1-siz[v])*sum%MOD;
		ans%=MOD;
	}
}
void solve_(){
	cin>>n;
	for(int i=1;i<=n;i++){
		G[i].clear();
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<"\n";
	for(int i=1;i<=n;i++){
		for(int j=0;j<=hlen[i];j++){
			h[i][j]=0;
		}
		hlen[i]=0;
	}
}
signed main(){
	init();
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int testcase=1,cid=0,multitest=1;
	if(multitest)cin>>cid>>testcase;
	while(testcase--){
		solve_();
	}
	return 0;
}
