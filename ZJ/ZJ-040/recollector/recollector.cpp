#include <bits/stdc++.h>
using namespace std;
using ll=long long;
const int maxn=5e3+5;
const int mod=998244353;
int Pow(int a,int x){int s=1;for(;x;x>>=1,a=1ll*a*a%mod)if(x&1)s=1ll*s*a%mod;return s;}
int Redu(int x){return x>=mod?x-mod:x;}
void Add(int &x,int y){x=(x+y>=mod?x+y-mod:x+y);}
int inv[maxn];
int Typ,_;
int n;
vector<int> T[maxn];
int siz[maxn];
int ver[maxn],cnt;
int dp[maxn][maxn];
int tmp[maxn];
int U,len;
int ans;
void work(int l,int r){
	if(l==r){
		int v=ver[l];
		int sum=0;
		for(int i=1;i<=siz[v];i++){
			int val=1ll*dp[v][i]*i%mod;
			for(int j=0;j<=len;j++){
				int p=1ll*val*tmp[j]%mod*inv[i+j]%mod;
				Add(dp[U][i+1],p),Add(sum,p);
			}
		}
		ans=(ans+(1ll-sum+mod)*siz[v])%mod;
		return;
	}
	int mid=(l+r)>>1;
	vector<int> ori;
	ori.resize(len+1);
	for(int i=0;i<=len;i++) ori[i]=tmp[i];
	for(int t=l;t<=mid;t++){
		int v=ver[t];
		for(int i=len+siz[v];i>=0;i--){
			tmp[i]=0;
			for(int j=min(siz[v],i);i-j<=len&&j>=1;j--){
				tmp[i]=(tmp[i]+1ll*tmp[i-j]*dp[v][j])%mod;
			}
		}
		len+=siz[v];
	}
	work(mid+1,r);
	for(int i=ori.size()-1;i>=0;i--) tmp[i]=ori[i];
	len=ori.size()-1;
	for(int t=mid+1;t<=r;t++){
		int v=ver[t];
		for(int i=len+siz[v];i>=0;i--){
			tmp[i]=0;
			for(int j=min(siz[v],i);i-j<=len&&j>=1;j--){
				tmp[i]=(tmp[i]+1ll*tmp[i-j]*dp[v][j])%mod;
			}
		}
		len+=siz[v];
	}
	work(l,mid);
	for(int i=ori.size()-1;i>=0;i--) tmp[i]=ori[i];
	len=ori.size()-1;
}
void dfs(int u,int f){
	if(T[u].size()==1&&T[u][0]==f){
		siz[u]=dp[u][1]=1;
		return;
	}
	siz[u]=1;
	for(int v:T[u]){
		if(v==f) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	cnt=0;
	for(int v:T[u]){
		if(v==f) continue;
		ver[++cnt]=v;
	}
	for(int i=0;i<=n;i++) tmp[i]=0;
	tmp[0]=1;
	U=u,len=0;
	work(1,cnt);
}
void clear(){
	for(int i=1;i<=n;i++) T[i].clear();
	for(int i=0;i<=n;i++){
		siz[i]=tmp[i]=0;
		for(int j=0;j<=n;j++) dp[i][j]=0;
	}
	ans=cnt=U=len=0;
}
void mymain(){
	clear();
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		T[u].push_back(v),T[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<'\n';
}
signed main(){
	assert(freopen("recollector.in","r",stdin));
	assert(freopen("recollector.out","w",stdout));
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	for(int i=1;i<maxn;i++) inv[i]=Pow(i,mod-2);
	cin>>Typ>>_;
	while(_--) mymain();
	// cerr<<1.0*clock()/CLOCKS_PER_SEC<<'\n';
	return 0;
}