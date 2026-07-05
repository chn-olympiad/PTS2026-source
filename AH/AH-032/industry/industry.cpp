#include<bits/stdc++.h>
#define int long long
#define debug(x) cerr<<"["<<#x<<"]: "<<x<<"\n";
#define ll long long
#define ull unsigned long long
#define ALL(x) x.begin(),x.end()
using namespace std;
const int INF=1e18;
const int MOD1=1e9+7,MOD2=998244353;
const int MOD=MOD1;
const int N=2005;
int n;
vector<int> G[N];
int res[N][N];
int rnk[N][N];
int now=0;
vector<int> vec[N];
void dfs2(int u,int fa){
	if(u!=now)vec[now].push_back(u);
	for(auto v:G[u]){
		if(v==fa)continue;
		dfs2(v,u);
	}
}
bool cmp(int x,int y){//<
	for(int i=0;i<min(vec[x].size(),vec[y].size());i++){
		if(cmp(vec[x][i],vec[y][i])){
			res[x][y]=1;
			return 1;
		}
		if(cmp(vec[y][i],vec[x][i])){
			res[x][y]=0;
			return 0;
		}
	}
	if(vec[x].size()==vec[y].size()){
		res[x][y]=0;
		return 0;
	}
	if(vec[x].size()<vec[y].size()){
		res[x][y]=1;
		return 1;
	}
	res[x][y]=0;
	return 0;
}
void dfs(int u,int fa){
	for(auto v:G[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
	vec[u].clear();
	now=u;
	dfs2(u,fa);
	sort(ALL(vec[u]),cmp);
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			for(int k=1;k<=n;k++){
				res[i][j]=-1;
			}
		}
		dfs(i,0);
		for(int j=1;j<=n;j++){
			rnk[i][j]=1;
			//debug(vec[j].size());
			for(int k=1;k<=n;k++){
				if(k==j)continue;
				if(cmp(j,k)){
					rnk[j][k]++;
				}
			}
		}
	}
	int m;
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		//debug(rnk[s][t]);
		cout<<(rnk[s][t]<=r)<<"\n";
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int testcase=1,cid=0,multitest=0;
	cin>>cid;
	while(testcase--){
		solve();
	}
	return 0;
}
