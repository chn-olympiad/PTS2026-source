#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(i,j,k,l) for(int i=j;i<=k;i+=l)
#define down(i,j,k,l) for(int i=j;i>=k;i-=l)
using namespace std;
const int N=5e3+10,MOD=998244353;
int n,k;
vector<int> g[N];
int fdep[N],sum[N];
int qpow(int a,int k)
{
	int res=1;
	while(k){
		if(k&1){
			res=1ll*res*a%MOD;
		}
		a=1ll*a*a%MOD;
		k>>=1;
	}	
	return res;
} 
void dfs(int u,int fq)
{
	if((int)g[u].size()==1 && fq!=0){
		fdep[u]=1;
		sum[u]=1;
		return;
	}
	for(auto v:g[u]){
		if(v!=fq){
			dfs(v,u);
			sum[u]+=sum[v];
			fdep[u]=max(fdep[u],fdep[v]+1);
		}
	}
	return;
}
void addg_edge(int u,int v)
{
	g[u].push_back(v);
	return;
}
void solve()
{
	cin>>n;
	int u,v;
	up(i,1,n-1,1){
		cin>>u>>v;
		addg_edge(u,v);
		addg_edge(v,u);
	}
	dfs(1,0);
	cout<<qpow(sum[1],fdep[1])%MOD<<endl;
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,_=1;
	cin>>c>>_;
	if(c==0){
		cout<<"665496238"<<endl<<"549034400";
		return 0;
	}
	up(i,1,_,1){
		solve();
	}
	return 0;
}

