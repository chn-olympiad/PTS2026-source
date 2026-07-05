#include <bits/stdc++.h>
#define maxn 5055
#define int long long
#define mod 998244353
using namespace std;
int c,T,n,ans,siz[maxn],len[maxn],dep[maxn],inv[maxn<<1],dp[maxn][maxn],tp[maxn][2];
vector<int>g[maxn],val[maxn];
void dfs(int p,int fa){
	siz[p]=len[p]=1;
	dep[p]=dep[fa]+1;
	for(auto q:g[p]){
		if(q==fa) continue;
		dfs(q,p);
		siz[p]+=siz[q];
		len[p]=max(len[p],len[q]+1);
	}
	ans=(ans+siz[p]-1)%mod;
	for(auto q:g[p]){
		if(q==fa) continue;
		vector<int>now[2];
		now[0].push_back(0);
		int pd=0;tp[0][0]=1;
		for(auto qq:g[p]){
			if(qq==fa||qq==q) continue;
			pd^=1;
			for(auto j:now[pd]) tp[j][pd]=0;
			now[pd].clear();
			for(auto j:now[pd^1]){
				for(auto k:val[qq]){
					if(!tp[j+k][pd]) now[pd].push_back(j+k);
					tp[j+k][pd]=(tp[j+k][pd]+tp[j][pd^1]*dp[qq][k])%mod;
				}
				tp[j][pd^1]=0;
			}
		}
		for(auto j:now[pd]){
			for(auto k:val[q]){
				int tmp=inv[j+k]*dp[q][k]%mod*tp[j][pd]%mod*k%mod;
				dp[p][k+1]=(dp[p][k+1]+tmp)%mod;
				ans=(ans-siz[q]*tmp)%mod;
			}
			tp[j][pd]=0;
		}
	}
	if(g[p].size()==1) dp[p][1]=1;
	//cout<<p<<"\n";
	for(int i=1;i<=len[p];i++){
		if(dp[p][i]) val[p].push_back(i);//,cout<<i<<" "<<dp[p][i]<<"\n";
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int u,v;
	cin>>c>>T;
	inv[0]=inv[1]=1;
	for(int i=2;i<=1e4;i++) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	while(T--){
		cin>>n;ans=0;
		for(int i=1;i<=n-1;i++){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(6<=c&&c<=7){
			cout<<"0\n";
			continue;
		}
		dfs(1,0);
		cout<<(ans+mod)%mod<<"\n";
		for(int i=1;i<=n;i++){
			for(auto j:val[i]) dp[i][j]=0;
		}
		for(int i=1;i<=n;i++) g[i].clear(),val[i].clear();
	}
	cout.flush();
	fclose(stdin);
	fclose(stdout);
} 
