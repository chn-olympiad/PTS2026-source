#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
const int N=5e3,mod=998244353;
using namespace std;
vector<int> e[N+5];
int c,t,n,ans,a[N+5],d[N+5],f[N+5],dp[N+5],inv[N+5],p[N+5][N+5],nxt[N+5][N+5];
int fpow(int a,int b){
	int ans=1;
	while(b){
		if(b&1){
			ans*=a;
			ans%=mod;
		}
		a*=a;
		a%=mod;
		b>>=1;
	}
	return ans;
}
void aaa(int x=1){
	a[x]=d[x]=1;
	for(int i:e[x]){
		if(i!=f[x]){
			f[i]=x;
			aaa(i);
			a[x]+=a[i];
			d[x]=max(d[x],d[i]+1);
		}
	}
	for(int i=0;i<=d[x];i++){
		p[x][i]=0;
		nxt[x][i]=0;
	}
	p[x][0]=-1;
}
void dfs(int x=1){
	if(d[x]==1){
		p[x][1]=1;
		nxt[x][0]=1;
		nxt[x][1]=0;
		return ;
	}
	int m=0;
	for(int i:e[x]){
		if(i!=f[x]){
			dfs(i);
			m+=d[i];
		}
	}
	for(int i:e[x]){
		if(i==f[x]) continue;
		dp[0]=1;
		for(int j=1;j+d[i]<=m;j++){
			dp[j]=0;
		}
		int maxx=0;
		for(int j:e[x]){
			if(j==i||j==f[x]) continue;
			for(int k=maxx;k>=0;k--){
				for(int l=nxt[j][0];l;l=nxt[j][l]){
					dp[k+l]+=dp[k]*p[j][l]%mod;
					dp[k+l]%=mod;
				}
				dp[k]=0;
			}
			maxx+=d[j];
		}
		for(int j=1;j<=d[i];j++){
			if(p[i][j]!=0){
				int _=0;
				for(int k=0;k+d[i]<=m;k++){
					_+=dp[k]*inv[k+j]%mod;
					_%=mod;
				}
				_*=j*p[i][j]%mod;
				_%=mod;
				p[x][j+1]+=_;
				p[x][j+1]%=mod;
				ans+=_*(a[x]-1-a[i])%mod;
				ans%=mod;
			}
		}
	}
	m=0;
	for(int i=1,_=0;i<=d[x];i++){
		if(p[x][i]!=0){
			nxt[x][_]=i;
			_=i;
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	for(int i=1;i<=N;i++){
		inv[i]=fpow(i,mod-2);
	}
	while(t--){
		ans=0;
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		cin>>n;
		for(int i=2;i<=n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
			f[i]=0;
		}
		aaa();
		dfs();
		cout<<(ans+mod)%mod<<"\n";
	}
	return 0;
}
