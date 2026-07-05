#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005;
const int mod=998244353;
vector<int> g[N];
int len[N],f[N],n,ans[N],fat[N],dep[N];
int qpow(int a,int b) {
	int res=1;
	while(b) {
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
int adm(int a,int b) {return (a+b)%mod;}
void dfs1(int u,int fa) {
	len[u]=1; fat[u]=fa; dep[u]=dep[fa]+1;
	for(int v:g[u])
		if(v!=fa) dfs1(v,u);
	int sum=0;
	for(int v:g[u]) 
		if(v!=fa) sum=adm(sum,len[v]);
	for(int v:g[u]) 
		if(v!=fa) f[v]=adm(1,mod-len[v]*qpow(sum,mod-2)%mod);
	for(int v:g[u]) {
		if(v!=fa) {
			len[u]=adm(len[u],len[v]*(mod+1-f[v])%mod);
		}
	}
}
int popc(int x) {
	int cnt=0;
	while(x) cnt+=x&1,x>>=1;
	return cnt;
}
void jump(int u) {
	int v=u;
	while(v) ans[u]=adm(ans[u],f[v]),v=fat[v];
}
bool check_A() {return dep[n]==n;}
void work_A() {cout<<"0\n";}
void clear() {
	for(int i=0;i<=n;i++) len[i]=f[i]=ans[i]=fat[i]=dep[i]=0,g[i].clear();
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--) {
		cin>>n;
		clear();
		for(int i=2,u,v;i<=n;i++) 
			cin>>u>>v,
			g[u].push_back(v),
			g[v].push_back(u);
		dfs1(1,0);
		if(check_A()) work_A();
		else {
			for(int i=1;i<=n;i++) jump(i);
			int Ans=0;
			for(int i=1;i<=n;i++) Ans=adm(Ans,ans[i]);
			cout<<Ans<<'\n';
		}
	}
} 
/*
0 1
5
1 2
1 3
2 4
2 5
665496238

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
549034400

*/
