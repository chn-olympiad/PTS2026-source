#include<bits/stdc++.h>
using namespace std;
const int N=5005;
bool St;
long long ny[N],dp[N][N],k[N],ans[N],ff[N];
int siz[N];
struct Edge{
	int v,nxt;
}e[N<<1];
int head[N],en=0;
void adde(int u,int v){
	e[++en].v=v;
	e[en].nxt=head[u];
	head[u]=en;
}
vector<int>G[N];
int nowl=0;
const int MOD=998244353;
long long Qpow(long long x,long long y){
	if(y==0){
		return 1;
	}
	long long mid=Qpow(x,y>>1);
	mid*=mid;
	mid%=MOD;
	if(y&1){
		mid*=x;
		mid%=MOD;
	}
	return mid;
}
void add(int u){
	for(int j=siz[u]+nowl;j>=0;j--){
		k[j]=dp[u][0]*k[j];
		for(int i=j-nowl;i<=j&&i<=siz[u];i++){
			k[j]+=dp[u][i]*k[j-i];
			k[j]%=MOD;
		}
	}
	nowl+=siz[u];
}
long long f[N];
void del(int u){
	int m=0;
	while(!dp[u][m]&&m<=siz[u]){
		m++;
	}
	if(m>siz[u]){
		for(int i=0;i<=nowl;i++){
			k[i]=0;
		}
		nowl-=siz[u];
	}else{
		long long Ny=Qpow(dp[u][m],MOD-2);
		for(int i=0;i<=nowl-siz[u];i++){
			f[i]=k[i+m];
			for(int j=m+1;j<=m+i&&j<=siz[u];j++){
				f[i]-=dp[u][j]*f[i+m-j];
				f[i]%=MOD;
				f[i]+=MOD;
				if(f[i]>=MOD){
					f[i]-=MOD;
				}
			}
			f[i]*=Ny;
			f[i]%=MOD;
		}
		for(int i=0;i<=nowl;i++){
			k[i]=f[i];
		}
		nowl-=siz[u];
	}
}
void dfs1(int u,int fa){
	siz[u]=1;
	for(int j=head[u];j;j=e[j].nxt){
		int v=e[j].v;
		if(v!=fa){
			dfs1(v,u);
			siz[u]+=siz[v];
			G[u].push_back(v);
		}
	}
	k[0]=1;
	for(auto v:G[u]){
		add(v);
	}
	if(G[u].empty()){
		dp[u][1]=1;
	}else{
		dp[u][1]=0;
	}
	for(int i=0;i<=nowl;i++){
		ff[i]=k[i];
	}
	for(auto v:G[u]){
		del(v);
		for(int i=1;i<=siz[v];i++){
			long long C=dp[v][i];
			for(int j=0;j<=siz[u]-1-siz[v];j++){
				long long Ad=C*k[j]%MOD*1LL*i%MOD*ny[i+j]%MOD;
				dp[u][i+1]+=Ad;
				if(dp[u][i+1]>=MOD){
					dp[u][i+1]-=MOD;
				}
				ans[v]+=Ad;
			}
		}
		ans[v]=1-ans[v];
		ans[v]+=MOD;
		if(ans[v]>=MOD){
			ans[v]-=MOD;
		}
		nowl+=siz[v];
		for(int i=0;i<=nowl;i++){
			k[i]=ff[i];
		}
	}
	for(auto v:G[u]){
		del(v);
	}
	k[0]=0;
	nowl=0;
}
void dfs2(int u,int fa){
	for(auto v:G[u]){
		ans[v]+=ans[u];
		ans[v]%=MOD;
		dfs2(v,u);
	}
}
bool Ed;
int main(){
	//cout<<(((&Ed)-(&St))>>20)<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	//freopen("1.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,T,n;
	cin>>c>>T;
	for(int i=1;i<=5000;i++){
		ny[i]=Qpow(i,MOD-2);
	}
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			adde(u,v);
			adde(v,u);
		}
		dfs1(1,0);
		dfs2(1,0);
		long long Ans=0;
		for(int i=1;i<=n;i++){
			//cout<<ans[i]<<' ';
			Ans+=ans[i];
			Ans%=MOD;
		}
		Ans+=MOD;
		Ans%=MOD;
		cout<<Ans<<'\n';
		/*for(int i=1;i<=n;i++){
			for(int j=0;j<=siz[i];j++){
				cout<<i<<' '<<j<<' '<<dp[i][j]<<endl;
			}
		}*/
		en=0;
		for(int i=1;i<=n;i++){
			head[i]=0;
			vector<int>().swap(G[i]);
		}
		for(int i=0;i<=n;i++){
			k[i]=0;
			ans[i]=0;
			for(int j=1;j<=n;j++){
				dp[j][i]=0;
			}
		}
	}
	return 0;
}
