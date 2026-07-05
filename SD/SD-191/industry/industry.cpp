#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,n,m;
const int N=2e5+10;
vector<int> vt[N];
int f[5010][5010];
int dp[N];
int vis[N];
set<int> mp[N];
set<int> cc;
vector<int> cc2;
void dfs(int u){
	vis[u]=1;
	int cnt=1;
	for(auto i:vt[u]){
		if(!vis[i]){
			dfs(i);
			cnt+=dp[i];
		}
	}
	dp[u]=cnt;
	cc.insert(cnt);
	mp[cnt].insert(u);
	vis[u]=0;
}
set<int> tmp;
void dfs2(int u,set<int> st,int t){
	if(u==t){
		st.insert(u);
		tmp=st;
		return;
	}
	vis[u]=1;
	st.insert(u);
	for(auto i:vt[u]){
		if(!vis[i]){
			dfs2(u,st,t);
		}
	}
	vis[u]=0;
}
map<int,int> mpp;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >>c;
	cin >>n;
	for(int i=0;i<n-1;i++){
		int u,v;
		cin >>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		cc.clear();
		for(int j=0;j<=n;j++) mp[j].clear();
		dfs(i);
		cc2.clear();
		for(auto j:cc){
			cc2.push_back(j);
		}
		reverse(cc2.begin(),cc2.end());
		int rank=1;
		for(auto j:cc2){
			int cntk=0;
			for(auto k:mp[j]){
				f[i][k]=rank;
				cntk++;
			}
			rank+=cntk;
		}
	}
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cout <<f[i][j];
//		}
//		cout <<endl;
//	}
	cin >>m;
	while(m--){
		int s,t,ox,oy,r;
		cin >>s>>t>>ox>>oy>>r;
		set<int> xx,yy;
		if(ox||oy){
			set<int> kk;
			dfs2(s,kk,t);
			set<int>st=tmp;
			if(ox) xx=st;
			if(oy) yy=st;
			
		}
		if(xx.empty()) xx.insert(s);
		if(yy.empty()) yy.insert(t);
		int cnt=0;
		for(auto x:xx){
			for(auto y:yy){
				if(f[x][y]<=r) cnt++;
			}
		}
		cout <<cnt<<endl;
	}
	return 0;
}
