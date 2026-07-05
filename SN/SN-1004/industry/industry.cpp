#include<iostream>
#include<vector>
using namespace std;
constexpr int N=1e5+5;

namespace Solve1{//¾Õ»¨Í¼ 
	int rot,n,m,r,cnt[N];
	bool check(int s,int t){
		if(s==t)return 1;
		if(s==rot||t==rot)return (2<=r);
		else return (3<=r);
	}void work(){
		cin>>n;
		for(int i=1,x,y;i<n;i++)
			cin>>x>>y,cnt[x]++,cnt[y]++;
		for(int i=1;i<=n;i++)
			if(cnt[i]!=1)rot=i;
		cin>>m;
		for(int i=1,s,t,o1,o2;i<=m;i++){
//			cout<<"i: "<<i<<'\n';
			cin>>s>>t>>o1>>o2>>r;
			if(!o1){
				if(!o2)cout<<check(s,t)<<'\n';
				else {
					if(s==rot||t==rot)cout<<check(s,s)+check(s,t)<<'\n';
					else cout<<check(s,s)+check(s,rot)+check(s,t)<<'\n';
				}
			}else {
				if(!o2){
					if(s==rot||t==rot)cout<<check(s,t)+check(t,t)<<'\n';
					else cout<<check(s,t)+check(rot,t)+check(t,t)<<'\n';
				}else{
					if(s==rot||t==rot)cout<<check(s,t)+check(s,s)+check(t,s)+check(t,t)<<'\n';
					else {
						int ans=check(rot,s)+check(rot,rot)+check(rot,t);
						ans+=check(s,s)+check(s,rot)+check(s,t);
						ans+=check(t,s)+check(t,rot)+check(t,t);
						cout<<ans<<'\n';
					}
				}
			}
		}
		exit(0);
	}
}
namespace Solve2{
	int rot,n,m;
	vector<int> v[N];
	int fa[N],son[N],siz[N],dep[N],top[N];
	void dfs1(int x,int f){
		fa[x]=f,dep[x]=dep[f]+1,siz[x]=1;
		for(int u:v[x])if(u!=f){
			dfs1(u,x); siz[x]+=siz[u];
			if(siz[son[x]]<siz[u])son[x]=u;
		}
	}void dfs2(int x,int t){
		top[x]=t; if(son[x])dfs2(son[x],t);
		for(int u:v[x])if(u!=fa[x]&&u!=son[x])dfs2(u,u);
	}int LCA(int x,int y){
		while(top[x]!=top[y]){
			if(dep[top[x]]<dep[top[y]])swap(x,y);
			x=fa[top[x]];
		}return (dep[x]<dep[y])?x:y;
	}int get_len(int x,int y){
		int lca=LCA(x,y);
		return dep[x]+dep[y]-dep[lca]-dep[fa[lca]];
	}void work(){
		cin>>n;
		for(int i=1,x,y;i<n;i++)cin>>x>>y,
			v[x].push_back(y),v[y].push_back(x);
		dfs1(1,0),dfs2(1,1);
		cin>>m;
		for(int i=1,s,t,o1,o2,r;i<=m;i++){
			cin>>s>>t>>o1>>o2>>r;
			if(!o1&&!o2)cout<<(s==t)<<'\n';
			else if(o1&&o2)cout<<get_len(s,t)<<'\n';
			else cout<<1<<'\n';
		}
		exit(0);
	}
}


signed main(){
	freopen("industry.in","r",stdin);
//	freopen("output.out","w",stdout);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int C; cin>>C;
	if(C<=1)Solve1::work();
	if(C==2)Solve2::work();
	
	return 0;
}
