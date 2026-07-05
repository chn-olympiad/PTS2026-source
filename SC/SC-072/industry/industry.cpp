#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
using namespace std;
int Time=clock();
bool mst;
int c;
namespace sub1{
	const int N=1e5+5;
	int n,du[N],rt,m;
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			du[u]++,du[v]++;
		}
		for(int i=1;i<=n;i++)
			if(du[i]==n-1)  rt=i;
		cin>>m;
		auto f=[&](int x,int y){
			if(x==rt){
				if(y==rt)  return 1;
				else  return 2;
			}
			else{
				if(y==x)  return 1;
				else if(y==rt)  return 2;
				else  return 3;
			}
		};
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> a,b;
			if(ox==0||s==t)  a.pb(s);
			else{
				if(s==rt||t==rt)  a.pb(s),a.pb(t);
				else  a.pb(s),a.pb(rt),a.pb(t);
			}
			if(oy==0||s==t)  b.pb(t);
			else{
				if(s==rt||t==rt)  b.pb(s),b.pb(t);
				else  b.pb(s),b.pb(rt),b.pb(t);
			}
			int ans=0;
			for(int x:a)
				for(int y:b)
					if(f(x,y)<=r)  ans++;
			cout<<ans<<'\n';
		}
	}
}
namespace sub2{
	const int N=1e5+5;
	vector<int> G[N];
	int fa[20][N],dep[N],lg[N];
	void dfs(int u){
		dep[u]=dep[fa[0][u]]+1;
		for(int v:G[u])
			if(!dep[v]){
				fa[0][v]=u;
				dfs(v);
			}
	}
	void solve(){
		int n,m;
		cin>>n;
		for(int i=1;i<=n;i++)
			lg[i]=lg[i>>1]+1;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].pb(v),G[v].pb(u);
		}
		dfs(1);
		for(int i=1;i<=lg[n];i++)
			for(int j=1;j<=n;j++)
				fa[i][j]=fa[i-1][fa[i-1][j]];
		auto dis=[&](int u,int v){
			int ans=1;
			if(dep[u]<dep[v])  swap(u,v);
			for(int i=lg[n];i>=0;i--)
				if(dep[fa[i][u]]>=dep[v])  ans+=(1<<i),u=fa[i][u];
			if(u==v)  return ans;
			for(int i=lg[n];i>=0;i--)
				if(fa[i][u]!=fa[i][v])  ans+=(1<<i+1),u=fa[i][u],v=fa[i][v];
			ans+=2;
			return ans;
		};
		cin>>m;
		while(m--){
			int s,t,ox,oy,r,ans;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0){
				if(oy==0&&s!=t)  ans=0;
				else  ans=1;
			}
			else{
				if(oy==0)  ans=1;
				else  ans=dis(s,t);
			}
			cout<<ans<<'\n';
		}
	}
}
namespace sub5_6{
	const int N=15;
	vector<int> G[N];
	int n,m,dep[N],pos[N],fa[N],V[N];
	bool leaf[N];
	void dfs(int u){
		dep[u]=dep[fa[u]]+1;
		for(int v:G[u])
			if(!dep[v]){
				fa[v]=u,leaf[u]=0;
				dfs(v);
			}
	}
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].pb(v),G[v].pb(u);
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			memset(dep,0,sizeof(dep));
			memset(leaf,1,sizeof(leaf));
			memset(fa,0,sizeof(fa));
			dfs(s);
			for(int i=1;i<=n;i++)
				pos[i]=i;
			sort(pos+1,pos+1+n,[](int a,int b){
				return dep[a]>dep[b];
			});
			auto update=[&](int u){
				int v=V[u];
				u=fa[u];
				while(1){
					if(!u)  return ;
					V[u]+=v,u=fa[u];
				}
			};
			for(int i=1;i<=n;i++){
				int u=pos[i];
				if(leaf[u])  V[u]=1;
				update(u);
				if(leaf[u])  V[u]=0;
			}
			int ans=1;
			for(int i=1;i<=n;i++)
				if(V[i]>V[t])  ans++;
			if(ans<=r)  cout<<"1\n";
			else  cout<<"0\n";
		}
	}
}
bool med;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c;
	if(c==1)  sub1::solve();
	else if(c==2)  sub2::solve();
	else if(c==5||c==6)  sub5_6::solve();
	// cerr<<"Time:"<<fixed<<setprecision(5)<<1.0*(clock()-Time)/CLOCKS_PER_SEC<<"s\n";
	// cerr<<"Memory:"<<fixed<<setprecision(5)<<1.0*(&med-&mst)/1024.0/1024.0<<"MB\n";
	return 0;
}