#include<bits/stdc++.h>
#define int long long

using namespace std;
const int N=3e7+10,M=1e4+10;
const int p=998244353;
int T,c;
int n;
vector<int>e[M];
int f[M],dep[M];
bool islf[M];
int ans;
struct node{
	int first,second;
}g[M];
inline int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=(res*a)%p;
		a=(a*a)%p;
		b>>=1;
	}
	return res;
}
inline void dfs(int x,int fa){
	bool lf=0;
	f[x]=fa;
	for(auto y:e[x]){
		if(y!=fa){
			dep[y]=dep[x]+1;
			dfs(y,x);
			lf=1;
		}
	}
	if(!lf)islf[x]=1;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		bool ccfnb=0;
		for(int i=1;i<=n;i++)f[i]=0,islf[i]=0,e[i].clear(),g[i].first=g[i].second=0;
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u); 
			if(v!=u+1)ccfnb=1;
		}
		if(!ccfnb){
			cout<<0<<'\n';
			continue;
		}
		dfs(1,1);
		int yo=0;
		for(int i=1;i<=n;i++)yo=max(yo,dep[i]);
		cout<<qpow(n/yo,p-2)<<'\n';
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
只能看Day2了 

考时忘了模意义下除法算法，瞎糊得了 
*/
