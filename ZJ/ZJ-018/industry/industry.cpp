#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f3f3f3f3fll
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
namespace cjr2010{
	namespace SUB1{
		const int N=100005;
		int n,m,deg[N],rt;
		vector<int> ch(int s,int t){
			if(s==t) return {s};
			if(s==rt||t==rt) return {s,t};
			return {s,rt,t};
		}
		int f(int x,int y){
			if(x==y) return 1;
			if(x==rt) return 2;
			return (y==rt?2:3);
		}
		void MAIN(){
			cin>>n;
			For(i,1,n-1){
				int u,v;cin>>u>>v;
				deg[u]++,deg[v]++;
			}
			rt=1;For(i,2,n) if(deg[i]>deg[rt]) rt=i;
			cin>>m;
			For(_,1,m){
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				int ans=0;
				for(int x:(!ox?vector<int>{s}:ch(s,t))){
					for(int y:(!oy?vector<int>{t}:ch(s,t))){
						ans+=f(x,y)<=r;
					}
				}
				cout<<ans<<"\n";
			}
		}
	}
	namespace SUB2{
		const int N=100005;
		int n,m;
		vector<int> e[N];
		int fa[17][N],dep[N];
		void dfs(int u){
			dep[u]=dep[fa[0][u]]+1;
			For(i,1,16) fa[i][u]=fa[i-1][fa[i-1][u]];
			for(int v:e[u]) if(v!=fa[0][u]){
				fa[0][v]=u,dfs(v);
			}
		}
		int lca(int u,int v){
			if(dep[u]<dep[v]) swap(u,v);
			Rof(i,16,0) if(dep[fa[i][u]]>=dep[v]) u=fa[i][u];
			if(u==v) return u;
			Rof(i,16,0) if(fa[i][u]!=fa[i][v]) u=fa[i][u],v=fa[i][v];
			return fa[0][u];
		}
		int dis(int u,int v){
			return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
		}
		void MAIN(){
			cin>>n;
			For(i,1,n-1){
				int u,v;cin>>u>>v;
				e[u].push_back(v);
				e[v].push_back(u);
			}
			dfs(1);
			cin>>m;
			For(_,1,m){
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				if(ox==0&&oy==0){
					cout<<(s==t)<<"\n";
				}
				if(ox==0&&oy==1){
					cout<<1<<"\n";
				}
				if(ox==1&&oy==0){
					cout<<1<<"\n";
				}
				if(ox==1&&oy==1){
					cout<<dis(s,t)<<"\n";
				}
			}
		}
	}
	namespace SUB0{
		const int N=100005;
		int n,logn,m;
		vector<int> e[N];
		// int fa[17][N],dep[N];
		// void dfs(int u){
		// 	dep[u]=dep[fa[0][u]]+1;
		// 	For(i,1,logn) fa[i][u]=fa[i-1][fa[i-1][u]];
		// 	for(int v:e[u]) if(v!=fa[0][u]){
		// 		fa[0][v]=u,dfs(v);
		// 	}
		// }
		// int lca(int u,int v){
		// 	if(dep[u]<dep[v]) swap(u,v);
		// 	Rof(i,logn,0) if(dep[fa[i][u]]>=dep[v]) u=fa[i][u];
		// 	if(u==v) return u;
		// 	Rof(i,logn,0) if(fa[i][u]!=fa[i][v]) u=fa[i][u],v=fa[i][v];
		// 	return fa[0][u];
		// }
		// int dis(int u,int v){
		// 	return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
		// }
		#define ull unsigned long long
		const int base=66623333;
		ull xorshift(ull x){
			x^=x<<13,x^=x>>7,x^=x<<17;
			return x;
		}
		ull f[N];
		void dfs0(int u,int dad){
			f[u]=724;
			for(int v:e[u]) if(v!=dad) dfs0(v,u),f[u]+=xorshift(f[v]);
		}
		vector<int> tr[N];
		vector<ull> hh[N];
		bool cmp(int v1,int v2){
			// v1>v2
			int l=0,r=(int)min(tr[v1].size(),tr[v2].size())-1,mid,lcp=-1;
			while(l<=r){
				mid=(l+r)>>1;
				if(hh[v1][mid]==hh[v2][mid]) lcp=mid,l=mid+1;
				else r=mid-1;
			}
			if(lcp+1<(int)tr[v1].size()){
				if(lcp+1==(int)tr[v2].size()) return 1;
				return cmp(tr[v1][lcp+1],tr[v2][lcp+1]);
			}
			return 0;
		}
		void dfs1(int u,int dad){
			tr[u].clear(),hh[u].clear();
			// int deg=e[u].size()-(dad!=0);
			for(int v:e[u]) if(v!=dad){
				tr[u].push_back(v);
				dfs1(v,u);
			}
			sort(tr[u].begin(),tr[u].end(),cmp);
			for(int i:tr[u]){
				ull lst=(hh[u].size()?hh[u].back():0);
				hh[u].push_back(lst*base+f[i]);
			}
		}
		void MAIN(){
			cin>>n;logn=__lg(n);
			For(i,1,n-1){
				int u,v;cin>>u>>v;
				e[u].push_back(v);
				e[v].push_back(u);
			}
			// dfs(1);
			cin>>m;
			For(_,1,m){
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				// {ox,oy}=={0,0}
				dfs0(s,0);
				dfs1(s,0);
				int ans=1;
				For(i,1,n) ans+=cmp(i,t);
				cout<<(ans<=r)<<"\n";
			}
		}
	}
	int SUB;
    void MAIN(){
		cin>>SUB;
		if(SUB==1){
			SUB1::MAIN();
			return ;
		}
		if(SUB==2){
			SUB2::MAIN();
			return ;
		}
		SUB0::MAIN();
	}
}
signed main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);cjr2010::MAIN();
    return 0;
}