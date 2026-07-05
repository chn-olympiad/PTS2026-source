#include<bits/stdc++.h>
using namespace std;
using ui=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
using u128=__uint128_t;
using pii=pair<int,int>;
#define fi first
#define se second
constexpr int N=1e5+5,mod=998244353;
inline ll add(ll x,ll y){return (x+=y)>=mod&&(x-=mod),x;}
inline ll Add(ll &x,ll y){return x=add(x,y);}
inline ll sub(ll x,ll y){return (x-=y)<0&&(x+=mod),x;}
inline ll Sub(ll &x,ll y){return x=sub(x,y);}
inline ll qpow(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1)res=res*a%mod;
	return res;
}
int _id,n,q;vector<int> Gr[N];
namespace sub1{
	int rt;
	inline int qry(int x,int y){
		if(x==rt)
			return y==rt?1:2;
		else
			return y==x?1:(y==rt?2:3);
	}
	void main(){
		rt=0;
		for(int i=1;i<=n;i++)
			if(Gr[i].size()>Gr[rt].size())
				rt=i;
		cin>>q;
		for(int i=1;i<=q;i++){
			int s,t,ox,oy,r;ll ans=0;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> vx,vy;
			if(ox==0)vx=vector<int>{s};
			else{
				vx=vector<int>{s,t};
				if(s!=t)vx.emplace_back(rt);
			}
			if(oy==0)vy=vector<int>{t};
			else{
				vy=vector<int>{s,t};
				if(s!=t)vy.emplace_back(rt);
			}
			sort(vx.begin(),vx.end()),vx.erase(unique(vx.begin(),vx.end()),vx.end());
			sort(vy.begin(),vy.end()),vy.erase(unique(vy.begin(),vy.end()),vy.end());
			for(const auto &u:vx)
				for(const auto &v:vy)
					ans+=qry(u,v)<=r;
			cout<<ans<<'\n';
		}
	}
}
namespace sub2{
	int dep[N],fat[N][20];
	void dfs(int x,int fa){
		dep[x]=dep[fa]+1;
		fat[x][0]=fa;
		for(int i=1;i<=19;i++)
			fat[x][i]=fat[fat[x][i-1]][i-1];
		for(const auto &y:Gr[x])
			if(y!=fa)
				dfs(y,x);
	}
	inline int lca(int x,int y){
		if(dep[x]<dep[y])swap(x,y);
		for(int i=19;i>=0;i--)
			if(dep[fat[x][i]]>=dep[y])
				x=fat[x][i];
		if(x==y)return x;
		for(int i=19;i>=0;i--)
			if(fat[x][i]!=fat[y][i])
				x=fat[x][i],y=fat[y][i];
		return fat[x][0];
	}
	inline int dis(int x,int y){
		return dep[x]+dep[y]-(dep[lca(x,y)]<<1)+1;
	}
	void main(){
		dfs(1,0);
		cin>>q;
		for(int i=1;i<=q;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1&&oy==1)
				cout<<dis(s,t)<<'\n';
			else if(ox==1||oy==1)
				cout<<1<<'\n';
			else
				cout<<(s==t)<<'\n';
		}
	}
}
namespace sub3{
	int hi[N],ho[N],fat[N],dep[N],ff[N][20],dfc,dfn[N],siz[N];
	void dfs1(int x,int fa){
		hi[x]=1,fat[x]=fa,dep[x]=dep[fa]+1,dfn[x]=++dfc,siz[x]=1;
		ff[x][0]=fa;
		for(int i=1;i<=19;i++)
			ff[x][i]=ff[ff[x][i-1]][i-1];
		for(const auto &y:Gr[x])
			if(y!=fa){
				dfs1(y,x),siz[x]+=siz[y];
				hi[x]=max(hi[x],hi[y]+1);
			}
	}
	int ver[N],len,pre[N],suf[N];
	void dfs2(int x,int fa){
		len=0;
		for(const auto &y:Gr[x])
			if(y!=fa)
				ver[++len]=y;
		pre[0]=suf[len+1]=0;
		for(int i=1;i<=len;i++)pre[i]=max(pre[i-1],hi[ver[i]]+1);
		for(int i=len;i>=1;i--)suf[i]=max(suf[i+1],hi[ver[i]]+1);
		for(int i=1;i<=len;i++)ho[ver[i]]=max(ho[x],max(pre[i-1],suf[i+1]))+1;
		for(const auto &y:Gr[x])
			if(y!=fa)
				dfs2(y,x);
	}
	int f[3][N],tot;
	struct node{
		pii o;vector<pii> ver;
		node(){}
		node(const pii &_o,const vector<pii> &_ver){o=_o,ver=_ver;}
	};
	inline int& at(int x,int y){return f[x][y];}
	inline int& at(const pii &o){return f[o.fi][o.se];}
	inline bool cmp(const pii &a,const pii &b){
		return at(a)<at(b);
	}
	inline bool operator <(const node &a,const node &b){
		for(int i=0;i<(int)a.ver.size()&&i<(int)b.ver.size();i++)
			if(at(a.ver[i])!=at(b.ver[i]))
				return at(a.ver[i])<at(b.ver[i]);
		return a.ver.size()<b.ver.size();
	}
	inline bool operator ==(const node &a,const node &b){
		if(a.ver.size()!=b.ver.size())return false;
		for(int i=0;i<(int)a.ver.size()&&i<(int)b.ver.size();i++)
			if(at(a.ver[i])!=at(b.ver[i]))
				return false;
		return true;
	}
	vector<node> vec[N];
	int c[N*3];
	inline void upd(int x,int v){
		for(x=tot-x+1;x<=tot;x+=x&-x)c[x]+=v;
	}
	inline int ask(int x){
		int res=0;
		for(x=tot-x+1;x;x-=x&-x)res+=c[x];
		return res;
	}
	struct Node{
		pii fi;int r,id;
		Node(){r=id=0;}
		Node(const pii &_fi,int _r,int _id){fi=_fi,r=_r,id=_id;}
	};
	struct NNode{
		int t,r,id;
		NNode(){t=r=id=0;}
		NNode(int _t,int _r,int _id){t=_t,r=_r,id=_id;}
	};
	vector<Node> qs[N];int ans[N];
	vector<NNode> qq[N];
	inline int lca(int x,int y){
		if(dep[x]<dep[y])swap(x,y);
		for(int i=19;i>=0;i--)
			if(dep[ff[x][i]]>=dep[y])
				x=ff[x][i];
		if(x==y)return x;
		for(int i=19;i>=0;i--)
			if(ff[x][i]!=ff[y][i])
				x=ff[x][i],y=ff[y][i];
		return ff[x][0];
	}
	void Dfs(int x,int fa){
		for(const auto &o:qs[x])
			ans[o.id]+=ask(at(o.fi)+1)<o.r;
		for(const auto &o:qq[x]){
			int t=o.t,r=o.r,id=o.id;
			int p=lca(x,t);
			if(t!=p){
				if(ask(at(0,t)+1)<r)
					ans[id]+=dep[t]-dep[p];
				else{
					int u=t;
					for(int i=19;i>=0;i--)
						if(dep[ff[u][i]]>dep[p]&&ask(at(0,ff[u][i])+1)>=r)
							u=ff[u][i];
					ans[id]+=dep[u]-dep[p]-1;
				}
			}
			if(x!=p){
				if(ask(at(1,x)+1)<r){
					int u=x;
					for(int i=19;i>=0;i--)
						if(dep[ff[u][i]]>dep[p]&&ask(at(1,ff[u][i])+1)<r)
							u=ff[u][i];
					ans[id]+=dep[x]-dep[u]+1;
				}
			}
		}
		for(const auto &y:Gr[x])
			if(y!=fa){
				upd(at(0,y),-1),upd(at(2,x),-1);
				upd(at(2,y),1),upd(at(1,y),1);
				Dfs(y,x);
				upd(at(2,y),-1),upd(at(1,y),-1);
				upd(at(0,y),1),upd(at(2,x),1);
			}
	}
	inline void work(int s,int t,int oy,int r,int i){
		if(oy==0){
			if(s==t)
				qs[s].emplace_back(make_pair(2,t),r,i);
			else if(dfn[t]<=dfn[s]&&dfn[s]<dfn[t]+siz[t]){
				int k=dep[s]-dep[t]-1,p=s;
				for(int i=19;i>=0;i--)
					if(k>>i&1)
						p=ff[p][i];
				qs[s].emplace_back(make_pair(1,p),r,i);
			}
			else
				qs[s].emplace_back(make_pair(0,t),r,i);
		}
		else
			qq[s].emplace_back(t,r,i);
	}
	void main(){
		ho[1]=1,dfs1(1,0),dfs2(1,0);
		for(int x=1;x<=n;x++){
			vector<pii> ver;
			for(const auto &y:Gr[x])
				if(y!=fat[x])
					ver.emplace_back(make_pair(0,y));
			vec[hi[x]].emplace_back(make_pair(0,x),ver);
		}
		for(int x=2;x<=n;x++){
			vector<pii> ver;
			for(const auto &y:Gr[fat[x]])
				if(y!=x){
					if(y!=fat[fat[x]])
						ver.emplace_back(make_pair(0,y));
					else
						ver.emplace_back(make_pair(1,fat[x]));
				}
			vec[ho[x]-1].emplace_back(make_pair(1,x),ver);
		}
		for(int x=1;x<=n;x++){
			vector<pii> ver;
			for(const auto &y:Gr[x])
				if(y!=fat[x])
					ver.emplace_back(make_pair(0,y));
				else
					ver.emplace_back(make_pair(1,x));
			vec[max(hi[x],ho[x])].emplace_back(make_pair(2,x),ver);
		}
		for(int k=1;k<=n;k++){
			if(!vec[k].size())break;
			for(auto &o:vec[k]){
				sort(o.ver.begin(),o.ver.end(),cmp);
				reverse(o.ver.begin(),o.ver.end());
			}
			sort(vec[k].begin(),vec[k].end());
			at(vec[k][0].o)=++tot;
			for(int i=1;i<(int)vec[k].size();i++){
				if(vec[k][i-1]<vec[k][i])
					++tot;
				at(vec[k][i].o)=tot;
			}
		}
		cin>>q;
		for(int i=1;i<=q;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox){
				if(oy==1)++ans[i];
				work(s,t,oy,r,i);
			}
			else{
				int p=lca(s,t);
				if(!oy){
					work(p,t,oy,r,i);
					for(int u=s;u!=p;u=fat[u])
						work(u,t,oy,r,i);
					for(int u=t;u!=p;u=fat[u])
						work(u,t,oy,r,i);
				}
				else{
					ans[i]+=dep[s]+dep[t]-(dep[p]<<1)+1;
					work(p,s,oy,r,i),work(p,t,oy,r,i);
					for(int u=s;u!=p;u=fat[u])
						work(u,s,oy,r,i),work(u,t,oy,r,i);
					for(int u=t;u!=p;u=fat[u])
						work(u,s,oy,r,i),work(u,t,oy,r,i);
				}
			}
		}
		for(int i=1;i<=n;i++)upd(at(0,i),1);
		Dfs(1,0);
		for(int i=1;i<=q;i++)cout<<ans[i]<<'\n';
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>_id;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		Gr[u].emplace_back(v);
		Gr[v].emplace_back(u);
	}
	if(_id==1)sub1::main();
	else if(_id==2)sub2::main();
	else sub3::main();
	return 0;
}

