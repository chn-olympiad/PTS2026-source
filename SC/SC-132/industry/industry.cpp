#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=1e5+5;
int ID,n,m,siz[MAXN],hson[MAXN],tp[MAXN],deep[MAXN],f[MAXN],q[MAXN],dp[MAXN];
vector<int>a[MAXN];
void dfs(int u,int fa){
	f[u]=fa;
	siz[u]=1;
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
			deep[v]=deep[u]+1;
			dfs(v,u);
			siz[u]+=siz[v];
			if(siz[v]>siz[hson[u]])hson[u]=v;
		}
	}
}
void dfs2(int u){
	if(!hson[u])return;
	tp[hson[u]]=tp[u];
	dfs2(hson[u]);
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=f[u]&&v!=hson[u]){
			tp[v]=v;
			dfs2(v);
		}
	}
}
int lca(int x,int y){
	while(tp[x]!=tp[y]){
		if(deep[tp[x]]>deep[tp[y]])x=f[tp[x]];
		else y=f[tp[y]];
	}
	if(deep[x]<deep[y])return x;
	return y;
}
int cha(int x,int y){
	return deep[x]+deep[y]-2*deep[lca(x,y)]+1;
}
void dfs3(int u,int fa){
	dp[u]=0;
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
			dfs3(v,u);
			dp[u]+=dp[v]*2;
		}
	}
	if(!dp[u])dp[u]=1;
}
int check(int x,int y){
	dfs3(x,0);
	int s=dp[y];
	sort(dp+1,dp+n+1);
	for(int i=n;i>=1;i--)if(dp[i]==s)return n-i+1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>ID;
	if(ID==1){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			int x,y,ox,oy,w;
			cin>>x>>y>>ox>>oy>>w;
			if(x==y)cout<<"1\n";
			else if(a[x].size()==n-1||a[y].size()==n-1){
				if(ox&&oy){
					if(w==1)cout<<"2\n";
					else cout<<"4\n";
				}else if(ox||oy){
					if(w==1)cout<<"1\n";
					else cout<<"2\n";
				}else{
					if(w==1)cout<<"0\n";
					else cout<<"1\n";
				}
			}else{
				if(ox&&oy){
					if(w==1)cout<<"3\n";
					else if(w==2)cout<<"7\n";
					else cout<<"9\n";
				}else if(ox||oy){
					if(w==1)cout<<"1\n";
					else if(w==2)cout<<"2\n";
					else cout<<"3\n";
				}else{
					if(w<3)cout<<"0\n";
					else cout<<"1\n";
				}
			}
		}
		return 0;
	}
	if(ID==2){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		dfs(1,0);
		tp[1]=1;
		dfs2(1);
		cin>>m;
		for(int i=1;i<=m;i++){
			int x,y,ox,oy,w;
			cin>>x>>y>>ox>>oy>>w;
			if(ox&&oy)cout<<cha(x,y)<<'\n';
			else if(ox||oy)cout<<"1\n";
			else{
				if(x==y)cout<<"1\n";
				else cout<<"0\n";
			}
		}
		return 0;
	}
	if(5<=ID&&ID<=6){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			int x,y,ox,oy,w;
			cin>>x>>y>>ox>>oy>>w;
			if(check(x,y)<=w)cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	}
	return 0;
}