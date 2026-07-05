//xiangaoxinsanchu xiaozizhuo SN-0047
#include<bits/stdc++.h>
#define N 5005
#define mod 998244353
#define ll long long
using namespace std;
namespace xzz{
	bool st;
	int T,n,dp[N][N],pre[N][N],suf[N][N],tmp[N],h[N],preh[N],sufh[N],siz[N],ans,inv[N];
	vector<int> e[N];
	mt19937 rnd(time(0));
	void solve(int u,int f){
		for(int i=0;i<e[u].size();i++){
			if(e[u][i]==f){
				swap(e[u][i],e[u][e[u].size()-1]);
				break;
			}
		}
		if(f)	e[u].pop_back();
		shuffle(e[u].begin(),e[u].end(),rnd),h[u]=siz[u]=1;
		if(!e[u].size()){dp[u][1]=1;return;}
		for(auto v:e[u])	solve(v,u),h[u]=max(h[u],h[v]+1),siz[u]+=siz[v];
		if(e[u].size()==1){
			for(int i=1;i<=h[u];i++)	dp[u][i]=dp[e[u][0]][i-1];
			return;
		}
		for(int i=1;i<=h[u];i++)	dp[u][i]=0;
		for(int i=1;i<=h[e[u][0]];i++)	pre[0][i]=dp[e[u][0]][i];
		preh[0]=h[e[u][0]];
		int lst=e[u].size()-1;
		for(int i=1;i<=lst;i++){
			int v=e[u][i];
			preh[i]=preh[i-1]+h[v];
			for(int j=1;j<=preh[i];j++)	pre[i][j]=0;
			for(int x=1;x<=preh[i-1];x++){
				for(int y=1;y<=h[v];y++){
					pre[i][x+y]=(pre[i][x+y]+1ll*pre[i-1][x]*dp[v][y])%mod;
				}
			}
		}
		sufh[lst]=h[e[u][lst]];
		for(int i=1;i<=h[e[u][lst]];i++)	suf[lst][i]=dp[e[u][lst]][i];
		for(int i=lst-1;i>=0;i--){
			int v=e[u][i];
			sufh[i]=sufh[i+1]+h[v];
			for(int j=1;j<=sufh[i];j++)	suf[i][j]=0;
			for(int x=1;x<=sufh[i+1];x++){
				for(int y=1;y<=h[v];y++){
					suf[i][x+y]=(suf[i][x+y]+1ll*suf[i+1][x]*dp[v][y])%mod;
				}
			}
		}
		for(int i=0;i<=lst;i++){
			int len,v=e[u][i];
			if(i==0){
				for(int j=1;j<=sufh[i+1];j++)	tmp[j]=suf[i+1][j];
				len=sufh[i+1];
			}
			else if(i==lst){
				for(int j=1;j<=preh[i-1];j++)	tmp[j]=pre[i-1][j];
				len=preh[i-1];
			}
			else{
				len=preh[i-1]+sufh[i+1];
				for(int j=1;j<=len;j++)	tmp[j]=0;
				for(int x=1;x<=preh[i-1];x++){
					for(int y=1;y<=sufh[i+1];y++)	tmp[x+y]=(tmp[x+y]+1ll*pre[i-1][x]*suf[i+1][y])%mod;
				}
			}
			for(int x=1;x<=len;x++){
				for(int y=1;y<=h[v];y++){
					int now=1ll*inv[x+y]*y%mod*tmp[x]%mod*dp[v][y]%mod;
					ans=(ans+1ll*now*(siz[u]-1-siz[v]))%mod;
					dp[u][y+1]=(dp[u][y+1]+now)%mod;
				}
			}
		}
	}
	bool ed;
	void IO(){ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);}
	void main(){
		freopen("recollector.in","r",stdin);
		freopen("recollector.out","w",stdout);
		IO(),cerr<<(&st-&ed)/1048576.0<<'\n';
		inv[1]=1;
		for(int i=2;i<=5000;i++)	inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
		cin>>T>>T;
		while(T--){
			cin>>n;
			for(int i=1;i<=n;i++)	e[i].clear();
			if(n==1){cout<<"0\n";continue;}
			for(int i=1,u,v;i<n;i++){
				cin>>u>>v;
				e[u].push_back(v),e[v].push_back(u);
			}
			solve(1,0),cout<<ans<<'\n',ans=0;
		}
	}
}
signed main(){xzz::main();return 0;}
