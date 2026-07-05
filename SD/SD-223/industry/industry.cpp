//翻个???????? 
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define rop(i,a,b) for(int i=a;i<b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define por(i,a,b) for(int i=a;i>b;i--)
#define endl '\n'
#define pii pair<int,int>
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef double lf;
typedef long double ld;
using namespace std;
int c,n,u,v,tot,head[100005],m,s,t,ox,oy,r;
map<pii,bool>mp;
struct edge{
	int to,nxt;
}e[200005];
void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
struct{
	void solve(){
		int rt;
		rep(i,1,n)
			if(e[head[i]].nxt)
				rt=i;
		cin>>m;
		rep(i,1,m){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
				cout<<"1\n";
			else if(ox&&oy){
				if(s!=rt&&t!=rt){
					int ans=3;
					if(r>=2)
						ans+=4;
					if(r>=3)
						ans+=2;
					cout<<ans<<endl;
				}
				else{
					int ans=2;
					if(r>=2)
						ans+=2;
					cout<<ans<<endl;
				}
			}
			else if(ox||oy){
				if(s!=rt&&t!=rt){
					int ans=1;
					if(r>=2)
						ans++;
					if(r>=3)
						ans++;
					cout<<ans<<endl;
				}
				else{
					int ans=1;
					if(r>=2)
						ans++;
					cout<<ans<<endl;
				}
			}
			else{
				if(s!=rt&&t!=rt){
					if(r>=3)
						cout<<"1\n";
					else
						cout<<"0\n";
				}
				else{
					if(r>=2)
						cout<<"1\n";
					else
						cout<<"0\n";
				}
			}
		}         
	}
}solve1;
int dep[100005],f[100005][18];
struct{
	void dfs(int u,int fa){
		dep[u]=dep[fa]+1;
		f[u][0]=fa;
		for(int i=1;(1<<i)<=dep[u];i++)
			f[u][i]=f[f[u][i-1]][i-1];
		for(int i=head[u];i;i=e[i].nxt){
			int to=e[i].to;
			if(to==fa)
				continue;
			dfs(to,u);
		}
	}
	int lca(int u,int v){
		if(dep[u]<dep[v])
			swap(u,v);
		per(i,17,0)
			if(dep[u]-(1<<i)>=dep[v])
				u=f[u][i];
		if(u==v)
			return u;
		per(i,17,0)
			if(f[u][i]!=f[v][i]){
				u=f[u][i];
				v=f[v][i];
			}
		return f[u][0];
	}
	int getdis(int u,int v){
		return dep[u]+dep[v]-(dep[lca(u,v)]<<1);
	}
	void solve(){
		dfs(1,0);
		cin>>m;
		rep(i,1,m){
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy)
				cout<<getdis(s,t)+1<<endl;
			else if(ox||oy)
				cout<<"1\n";
			else{
				if(s==t)
					cout<<"1\n";
				else
					cout<<"0\n";
			}
		}
	}
}solve2;
int dep1[100005],dep2[100005];
//struct{
//	int maxdep,rt1,rt2;
//	void dfs1(int u,int fa){
//		dep1[u]=dep1[fa]+1;
//		if(dep1[u]>maxdep){
//			maxdep=dep1[u];
//			rt1=u;
//		}
//		for(int i=head[u];i;i=e[i].nxt){
//			int to=e[i].to;
//			if(to==fa)
//				continue;
//			dfs1(to,u);
//		}
//	}
//	void dfs2(int u,int fa){
//		dep2[u]=dep2[fa]+1;
//		if(dep2[u]>maxdep){
//			maxdep=dep2[u];
//			rt2=u;
//		}
//		for(int i=head[u];i;i=e[i].nxt){
//			int to=e[i].to;
//			if(to==fa)
//				continue;
//			dfs2(to,u);
//		}
//	}
//	void dfs(int u,int fa){
//		dep[u]=dep[fa]+1;
//		f[u][0]=fa;
//		for(int i=1;(1<<i)<=dep[u];i++)
//			f[u][i]=f[f[u][i-1]][i-1];
//		for(int i=head[u];i;i=e[i].nxt){
//			int to=e[i].to;
//			if(to==fa)
//				continue;
//			dfs(to,u);
//		}
//	}
//	int lca(int u,int v){
//		if(dep[u]<dep[v])
//			swap(u,v);
//		per(i,17,0)
//			if(dep[u]-(1<<i)>=dep[v])
//				u=f[u][i];
//		if(u==v)
//			return u;
//		per(i,17,0)
//			if(f[u][i]!=f[v][i]){
//				u=f[u][i];
//				v=f[v][i];
//			}
//		return f[u][0];
//	}
//	int getdis(int u,int v){
//		return dep[u]+dep[v]-(dep[lca(u,v)]<<1);
//	}
//	void solve(){
//		dfs(1,0);
//		cin>>m;
//		rep(i,1,m){
//			cin>>s>>t>>ox>>oy>>r;
//			if(!mp[{s,t}])
//				cout<<"0\n";
//			else{
//				if()
//			}
//		}
//	}
//}solve3;
int siz[100005];
struct{
	void dfs(int u,int fa){
		siz[u]=1;
		for(int i=head[u];i;i=e[i].nxt){
			int to=e[i].to;
			if(to==fa)
				continue;
			dfs(to,u);
			siz[u]+=siz[to]; 
		}
	}
	void solve(){
		cin>>m;
		rep(i,1,m){
			cin>>s>>t>>ox>>oy>>r;
			dfs(s,0);
			rep(i,1,n){
				if(siz[i]>siz[t])
					r--;
			}
			if(r>0)
				cout<<"1\n";
			else
				cout<<"0\n";
		}
	}
}solve4;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>n;
	rop(i,1,n){
		cin>>u>>v;
		add(u,v);
		add(v,u);
		mp[{u,v}]=mp[{v,u}]=1;
	}
	if(c==1){
		solve1.solve();
		return 0;
	}
	if(c==2){
		solve2.solve();
		return 0;
	}
//	if(c>=3&&c<=4){
//		solve3.solve();
//		return 0;
//	}
	if(c>=5&&c<=8){
		solve4.solve();
		return 0;
	}
	return 0;
}
/*
????大战几乎一整场T3最终获得8分????
恶俗出题人 
*/

