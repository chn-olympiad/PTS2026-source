#include<bits/stdc++.h>
#define int long long
using namespace std;
int mod=998244353;
int n,sz[5005],ans,f[5005],dp[5005][5005],pr[5005][5005],sf[5005][5005],t[5005],c[5005],inv[100005];
vector<int> g[5005];
int p(int x,int y){
	int r=1;
	while (y){
		if (y&1){
			r=r*x%mod;
		}
		x=x*x%mod;
		y>>=1;
	}
	return r;
}
void dfs(int u,int fa){
	f[u]=fa;
	int sm=0,ct=0,ps=0,ss=0;
	for (int v:g[u]){
		if (v==fa){
			continue;
		}
		dfs(v,u);
		sz[u]+=sz[v];
		ct++;
	}
	sz[u]++;
	pr[0][0]=1;
	sf[ct+1][0]=1;
	ct=0;
	for (int i=0,v;i<g[u].size();i++){
		v=g[u][i];
		if (v==fa){
			continue;
		}
		ct++;
		for (int j=0;j<=sz[v];j++){
			if (dp[v][j]==0){
				continue;
			}
			for (int k=0;k<=sm;k++){
				pr[ct][j+k]=(pr[ct][j+k]+dp[v][j]*pr[ct-1][k])%mod;
			}
		}
		sm+=sz[v];
	}
	sm=0;
	ct=g[u].size()+(u==1);
	for (int i=g[u].size()-1,v;i>=0;i--){
		v=g[u][i];
		if (v==fa){
			continue;
		}
		ct--;
		for (int j=0;j<=sz[v];j++){
			if (dp[v][j]==0){
				continue;
			}
			for (int k=0;k<=sm;k++){
				sf[ct][j+k]=(sf[ct][j+k]+dp[v][j]*sf[ct+1][k])%mod;
			}
		}
		sm+=sz[v];
	}
	ct=0;
	ss=sm;
	for (int v:g[u]){
		if (v==fa){
			continue;
		}
		ct++;
		ss-=sz[v];
		for (int i=0;i<=sm;i++){
			t[i]=0;
		}
		for (int i=0;i<=ps;i++){
			for (int j=0;j<=ss;j++){
				t[i+j]=(t[i+j]+pr[ct-1][i]*sf[ct+1][j])%mod; 
			}
		}
		for (int i=0;i<=sz[v];i++){
			if (dp[v][i]==0){
				continue;
			}
			for (int j=0;j<=ps+ss;j++){
				dp[u][i+1]=(dp[u][i+1]+dp[v][i]*t[j]%mod*i%mod*inv[i+j])%mod;
				c[v]=(c[v]+dp[v][i]*t[j]%mod*i%mod*inv[i+j])%mod;
			}
		}
		ps+=sz[v];
	}
	if (ct==0){
		dp[u][1]=1;
	}
	for (int i=0;i<=sz[u];i++){
		for (int j=0;j<=g[u].size();j++){
			sf[j][i]=pr[j][i]=0;
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int _;
	cin>>_>>_;
	for (int i=0;i<=1e5;i++){
		inv[i]=p(i,mod-2);
	}
	while (_--){
		cin>>n;
		for (int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		for (int i=1;i<=n;i++){
			ans=(ans+sz[i]-1)%mod;
			for (int v:g[i]){
				if (v==f[i]){
					continue;
				}
				ans=(ans-c[v]*sz[v]%mod+mod)%mod;
			}
//			cout<<c[i]<<endl;
		}
		cout<<ans<<endl;
		ans=0;
		for (int i=0;i<=n;i++){
			g[i].clear();
			ans=sz[i]=c[i]=0;
			for (int j=0;j<=n;j++){
				dp[i][j]=pr[i][j]=sf[i][j]=0;
			}
		}
	}
}
/*
0 5
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8

*/
