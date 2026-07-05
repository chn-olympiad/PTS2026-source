#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define si signed 
#define ui unsigned
#define ull ui long long
#define lll __int128
#define rep(i,x,y) for(int i=x;i<=y;++i)
#define per(i,x,y) for(int i=x;i>=y;--i)
#define at(x,y) for(auto x:y)
#define fst ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fp(s) string sssss=s;freopen((sssss+".in").c_str(),"r",stdin);freopen((sssss+".out").c_str(),"w",stdout);
#define eush emplace
#define pb push_back
#define pf push_front
#define pob pop_back
#define pof pop_front
#define eb emplace_back
#define inl inline
using namespace std;
const int N=1e5+5,M=25;
vector<int>g[N];
int ind[N],rt=-1,fa[M][N],dep[N];
inl void dfs(int u,int ft){
	fa[0][u]=ft;
	dep[u]=dep[ft]+1;
	at(v,g[u])
		if(v!=ft) dfs(v,u);
}
inl int getlca(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	per(i,20,0)
		if(dep[fa[i][u]]>=dep[v]) u=fa[i][u];
	if(u==v) return u;
	per(i,20,0)
		if(fa[i][u]!=fa[i][v]){
			u=fa[i][u];
			v=fa[i][v];
		}
	return fa[0][u];
}
inl int getdis(int u,int v){
	return dep[u]+dep[v]-(dep[getlca(u,v)]<<1)+1;
}
si main(){
	fp("industry");
	fst;
	int myddx,n,m;
	cin>>myddx>>n;
	rep(i,2,n){
		int u,v;
		cin>>u>>v;
		g[u].pb(v);
		g[v].pb(u); 
		++ind[u];
		++ind[v];
	}
	rep(i,1,n)
		if(ind[i]==n-1){
			rt=i;
			break;
		}
	cin>>m;
	if(~rt){
//		cout<<rt<<endl;
		rep(i,1,m){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			vector<int>gx={s};
			if(ox==1){
				if(s==rt&&t==rt) gx={s};
				else if(s==rt||t==rt) gx={s,t};
				else gx={s,rt,t};
			}
			vector<int>gy={t};
			if(oy==1){
				if(s==rt&&t==rt) gy={s};
				else if(s==rt||t==rt) gy={s,t};
				else gy={s,rt,t};
			}
			at(x,gx)
				at(y,gy)
					if(x!=rt&&(x==y||y==rt&&r>=2||r>=3)||x==rt&&(x==y||r>=2)){
//						cout<<x<<' '<<y<<' ';
						++ans;
					}
			cout<<ans<<endl;
		}
		return 0;
	}
	dfs(1,0);
	rep(i,1,__lg(n))
		rep(j,1,n) fa[i][j]=fa[i-1][fa[i-1][j]];
	rep(i,1,m){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox&&oy) cout<<getdis(s,t)<<endl;
		else if(ox||oy||s==t) cout<<1<<endl;
		else cout<<0<<endl;
	}
	return 0;
}
