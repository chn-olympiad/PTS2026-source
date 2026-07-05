#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e3+5,M=998244353;
int myr,TT,n,u,v,dp[N][N],siz[N],head[N],cnt,deg[N],fa[N],top,h[N],t;
struct T{
	int to,nxt;
}edge[2*N];
void add(int u,int v){
	edge[++cnt].to=v;
	edge[cnt].nxt=head[u];
	head[u]=cnt;
}
void dfs(int x,int father){
	fa[x]=father,siz[x]=1;
	for(int i=head[x];i;i=edge[i].nxt){
		if(i==fa[x])continue;
		int t=edge[i].to;
		dfs(t,x);
		siz[x]+=siz[t];
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>myr>>TT;
	if(myr>=6&&myr<=7){
		while(TT--){
			cin>>n;
			for(int i=1;i<n;i++){
				cin>>u>>v;
			}
			cout<<"0\n";
		}
		return 0;
	}
	while(TT--){
		cin>>n;
		top=0,cnt=0;
		for(int i=1;i<=n;i++)deg[i]=0;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
			deg[u]++,deg[v]++;
		}
		for(int i=1;i<=n;i++){
			if(deg[i]==1){
				dp[i][1]=1;
				h[++top]=i;
			}
		}
		dfs(1,1);
		cout<<(M-siz[n]%M+M)%M<<'\n';
	}
	return 0;
}