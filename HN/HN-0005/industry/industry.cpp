#include<bits/stdc++.h>
using namespace std;
int tc,n,q,s,t,ox,oy,r,ans;
vector<int>e[100005];
namespace sub1{
	int rt,deg[100005];
	int calc(int x,int y){
		if(x==y)
			return 1;
		if(x==rt||y==rt)
			return 2;
		return 3;
	}
	void solve(){
		for(int i=1,u,v;i<n;i++)
			cin>>u>>v,deg[u]++,deg[v]++;
		rt=max_element(deg+1,deg+n+1)-deg,cin>>q;
		while(q--){
			cin>>s>>t>>ox>>oy>>r,ans=0;
			vector<int>vx={s},vy={t};
			if(s!=t&&ox){
				vx.emplace_back(t);
				if(s!=rt&&t!=rt)
					vx.emplace_back(rt);
			}
			if(s!=t&&oy){
				vy.emplace_back(s);
				if(s!=rt&&t!=rt)
					vy.emplace_back(rt);
			}
			for(int x:vx)
				for(int y:vy)
					ans+=(calc(x,y)<=r);
			cout<<ans<<'\n';
		}
	}
}
namespace sub2{
	int dfn[100005],tot,st[25][100005],dep[100005];
	int dmin(int x,int y){
		return dfn[x]<dfn[y]?x:y;
	}
	void dfs(int cur,int fa){
		dep[cur]=dep[st[0][dfn[cur]=++tot]=fa]+1;
		for(int x:e[cur])
			if(x!=fa)
				dfs(x,cur);
	}
	int lca(int x,int y){
		if(x==y)
			return x;
		x=dfn[x],y=dfn[y];
		if(x>y)
			swap(x,y);
		int t=__lg(y-x);
		return dmin(st[t][x+1],st[t][y-(1<<t)+1]);
	}
	int dist(int x,int y){
		return dep[x]+dep[y]-(dep[lca(x,y)]<<1);
	}
	void solve(){
		dfs(1,0);
		for(int i=1;i<=17;i++)
			for(int j=1;j<=n-(1<<i)+1;j++)
				st[i][j]=dmin(st[i-1][j],st[i-1][j+(1<<(i-1))]);
		while(q--){
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy)
				cout<<(s==t)<<'\n';
			else if(ox^oy)
				cout<<"1\n";
			else
				cout<<dist(s,t)+1<<'\n';
		}
	}
}
namespace sub3{
	int a[2005][2005],mxd[100005],fa[100005];
	vector<int>v[100005],vec[100005];
	void dfs(int cur,int fat){
		fa[cur]=fat,mxd[cur]=1;
		for(int x:e[cur])
			if(x!=fat)
				dfs(x,cur),mxd[cur]=max(mxd[cur],mxd[x]+1);
		v[mxd[cur]].emplace_back(cur);
	}
	void calc(int rt,int a[]){
		for(int j=1;j<=n;j++)
			v[j].clear(),vec[j].clear();
		dfs(rt,0);
		for(int j=1,qwq=0;j<=n;j++){
			for(int cur:v[j]){
				for(int x:e[cur])
					if(x!=fa[cur])
						vec[cur].emplace_back(a[x]);
				sort(vec[cur].begin(),vec[cur].end(),greater<>());
			}
			stable_sort(v[j].begin(),v[j].end(),[&](int x,int y){return vec[x]>vec[y];}),qwq+=v[j].size();
			for(int k=0;k<(int)v[j].size();k++){
				if(!k||vec[v[j][k]]!=vec[v[j][k-1]])
					a[v[j][k]]=qwq-k;
				else
					a[v[j][k]]=a[v[j][k-1]];
			}
		}
	}
	void solve(){
		for(int i=1;i<=n;i++)
			calc(i,a[i]);
		while(q--)
			cin>>s>>t>>ox>>oy>>r,cout<<(n-a[s][t]+1<=r)<<'\n';
	}
}
namespace sub4{
	int f[100005],g[100005],p[100005],a[100005],rt;
	void dfs(int cur,int fa){
		f[cur]=1;
		for(int x:e[cur])
			if(x!=fa)
				dfs(x,cur),f[cur]=max(f[cur],f[x]+1);
	}
	void dfs2(int cur,int fa){
		int mx1=g[cur],mx2=0;
		for(int x:e[cur])
			if(x!=fa){
				if(f[x]>mx1)
					mx2=mx1,mx1=f[x];
				else if(f[x]>mx2)
					mx2=f[x];
			}
		if(mx1==mx2)
			sub3::calc(rt=cur,p);
		else if(mx1==g[cur])
			a[cur]=fa;
		else
			for(int x:e[cur])
				if(mx1==f[x])
					a[cur]=x;
		for(int x:e[cur])
			if(x!=fa)
				g[x]=(f[x]==mx1?mx2:mx1)+1,dfs2(x,cur);
	}
	void solve(){
		dfs(1,0),dfs2(1,0);
		while(q--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
				cout<<"1\n";
			else if(s!=rt)
				cout<<(a[s]==t)<<'\n';
			else
				cout<<(p[t]<=r)<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cin>>tc>>n;
	if(tc==1)
		return sub1::solve(),0;
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
	cin>>q;
	if(tc==2)
		return sub2::solve(),0;
	if(5<=tc&&tc<=8)
		return sub3::solve(),0;
	if(3<=tc&&tc<=4)
		return sub4::solve(),0;
	return 0;
}