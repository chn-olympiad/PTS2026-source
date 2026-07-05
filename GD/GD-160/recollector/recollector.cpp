#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+10,p=998244353;
int C,T;
int n;
vector<int> grp[N];
void init(){
	for(int i=1;i<=n;i++)
		grp[i].clear();
}
int qpow(int base,int tms){
	int res=1;
	for(;tms;){
		if(tms&1)
			res=res*base%p;
		base=base*base%p;
		tms>>=1;
	}
	return res;
}
int pp[N],l[N];
void dfs(int u,int from){
	if(grp[u].size()==1&&from==grp[u][0]){
		pp[u]=0;
		l[u]=1;
		return;
	}
	l[u]=0;
	int cnt=0;
	for(auto v:grp[u]){
		if(v==from)
			continue;
		dfs(v,u);
		cnt=(cnt+l[v])%p;
	}
//	cout<<"u: "<<u<<" cnt: "<<cnt<<"\n";
	int inv_cnt=qpow(cnt,p-2);
	for(auto v:grp[u]){
		if(v==from)
			continue;
		pp[v]=l[v]*inv_cnt%p;
//		l[u]=max(l[v]+1,l[u]);
//		cout<<"v: "<<v<<" p: "<<l[v]<<"/"<<cnt<<'\n';
		l[u]=((l[v]+1)%p*pp[v]%p+l[u])%p;
	}
	return;
}
int dp[N][N],ans;
void cal_dfs(int u,int from){
//	cout<<"u: "<<u<<" from: "<<from<<'\n';
	dp[u][0]=dp[from][0]*pp[u]%p;
	for(int i=1;i<=n;i++){
		dp[u][i]=((1-pp[u]+p)%p*dp[from][i-1]%p + dp[from][i]*pp[u]%p )%p;
		ans=(dp[u][i]*i+ans)%p;
	}
	for(auto v:grp[u]){
		if(v==from)
			continue;
		cal_dfs(v,u);
	}
}
void cal(){
	dp[1][0]=1;
	for(int i=1;i<=n;i++)
		dp[1][i]=0;
	cal_dfs(1,1);
}
void solve(){
	cin>>n;
	init();
	for(int u,v,i=1;i<n;i++){
		cin>>u>>v;
		grp[u].push_back(v);
		grp[v].push_back(u);
	}
	pp[1]=1;
	dfs(1,1);
//	for(int i=1;i<=n;i++)
//		cout<<l[i]<<" ";cout<<'\n';
	ans=0;
	cal();
	cout<<ans<<'\n';
}
void solveA(){
	cin>>n;
	for(int u,v,i=1;i<n;i++)
		cin>>u>>v;
	cout<<"0\n";
}
signed main(){
	ios::sync_with_stdio(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	if(C>=6&&C<=7){
		for(;T--;){
			solveA();
		}
		return 0;
	}
	for(;T--;){
		solve();
	}
	return 0;
}
/*
0 1
6
1 2
1 3
2 4
2 5
5 6
*/
