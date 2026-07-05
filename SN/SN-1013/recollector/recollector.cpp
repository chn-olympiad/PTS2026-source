#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=6005,P=998244353;
int C,T,n,e[N],p[N],ans[N];
vector<int> g[N];
int Q(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%P;
		a=a*a%P;
		b>>=1;
	}
	return res;
}
void dfs(int u,int fa){
	e[u]=1;
	int sum=0;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		sum=(sum+e[v])%P;
		e[u]=(e[u]+(p[v]*e[v]%P))%P;
	}
	sum=Q(sum,P-2);
	for(int v:g[u]){
		if(v==fa) continue;
		p[v]=e[v]*sum%P;
		e[u]=(e[u]+(p[v]*e[v]%P))%P;
	}
}
void dfs2(int u,int fa){
	for(int v:g[u]){
		if(v==fa) continue;
		ans[v]=(ans[u]+(P+1-p[v])%P)%P;
		dfs2(v,u);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			e[i]=p[i]=ans[i]=0;
			g[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		dfs2(1,0);
		int res=0;
		for(int i=2;i<=n;i++) res=(res+ans[i])%P;
		cout<<res<<"\n";
	}
	return 0;
}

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


*/ 
