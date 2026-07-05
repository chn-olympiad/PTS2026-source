#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005;
const int MOD=998244353;
int n,f[N],l[N],sum,s[N],dfn[N],tot,son[N];
vector<int>g[N];
int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=(res*a)%MOD;
		a=(a*a)%MOD;
		b>>=1;
	}
	return res;
}
int inv(int x){ return qpow(x,MOD-2);}
void check(int x,int fa){
	l[x]=1,s[x]=1;
	int cnt=0;
	for(int i:g[x]){
		if(i==fa) continue;
		check(i,x);
		cnt+=l[i];cnt%=MOD;
	}
	int cn=inv(cnt)*l[son[x]];
	l[x]=l[son[x]]+1;
	for(int i:g[x]){
		if(i==fa) continue;
		if(i==son[x]) f[x]+=cn*f[i];
		else f[x]+=cn*(f[i]+1);
	}
}
void dfs(int x,int fa){
	dfn[x]=++tot;
	for(int i:g[x]){
		if(i==fa)  continue;
		dfs(i,x);
	}
}
void dfs1(int x){
	if(x>n) {
		check(1,0);
		sum+=f[1];
		sum%=MOD;
		for(int i=1;i<=25;i++) f[i]=l[i]=0;
		return;
	}
	for(int i:g[x]){
		son[x]=i;
		dfs1(x+1);
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	dfs(1,0);
	dfs1(1);
	cout<<sum<<"\n";
//	init();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T,c;
	cin>>c>>T;
//	cout<<14*inv(9)%MOD+5*inv(2)%MOD<<"\n\n";
	while(T--){
		solve();
	}
	return 0;
}
//Win@2026SX_Day1#AK!
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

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
*/

