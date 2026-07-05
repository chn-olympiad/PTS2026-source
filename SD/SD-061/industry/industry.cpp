#include<iostream>
using namespace std;
typedef long long ll;
const ll N=1e5+5;
ll C,n,q;
struct Edge{
	ll v,nxt;
}edge[N<<1];
ll head[N],deg[N],cnt=0;
void addedge(ll u,ll v){
	edge[++cnt].v=v;
	edge[cnt].nxt=head[u];
	head[u]=cnt;
}
ll fa[N],g[25][N],dep[N],idx=0;
void dfs(ll u){
//	cerr<<u<<" "<<++idx<<"\n";
	for(ll i=1;i<=20;++i)g[i][u]=g[i-1][g[i-1][u]];
	for(ll i=head[u];i;i=edge[i].nxt){
		ll v=edge[i].v;
		if(v==fa[u])continue;
		fa[v]=g[0][v]=u;
		dep[v]=dep[u]+1;
		dfs(v);
	}
}
ll lca(ll x,ll y){
	for(ll i=20;i>=0;--i){
		if(dep[x]==dep[y])continue;
		if(dep[g[i][x]]>=dep[y])x=g[i][x];
		if(dep[g[i][y]]>=dep[x])y=g[i][y];
	}
	if(x==y)return x;
	for(ll i=20;i>=0;--i)
		if(g[i][x]!=g[i][y])
			x=g[i][x],y=g[i][y];
	return fa[x];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>C>>n;
	for(ll i=1;i<n;++i){
		ll u,v;
		cin>>u>>v;
		++deg[u],++deg[v];
		addedge(u,v);
		addedge(v,u);
	}
	ll rt=1;
	for(ll i=1;i<=n;++i)
		if(deg[i]>1){
			rt=i;
			break;
		}
	dep[rt]=1;
	dfs(rt);
	cin>>q;
	while(q--){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		ll w=lca(s,t);
		if(r==1){
			if(ox&&oy){
				ll tot=dep[s]+dep[t]-dep[w]-dep[fa[w]];
				cout<<tot<<"\n";
			}else if(ox||oy||s==t)cout<<"1\n";
			else cout<<"0\n";
		}else{
			ll tot=dep[s]+dep[t]-dep[w]-dep[fa[w]];
			ll cr=0,cp=0;
			if(ox){
				cr=(w==rt);
				cp=tot-cr;
			}else{
				if(s==rt)++cr;
				else ++cp;
			}
			ll ans=0;
			if(oy){
				if(w==rt){
					if(r>=1)ans+=cr;
					if(r>=2)ans+=cp;
				}
				ll p=tot-(w==rt);
				if(r>=1)ans+=cp;
				if(r>=2)ans+=cr*p;
				if(r>=3)ans+=cp*(p-1);
			}else{
				if(ox){
					if(r>=1)++ans;
					if(t==rt){
						if(r>=2)ans+=cp;
					}else{
						--cp;
						if(r>=2)ans+=cr;
						if(r>=3)ans+=cp;
					}
				}else{
					if(s==t&&r>=1)++ans;
					else if((s==rt||t==rt)&&r>=2)++ans;
					else if(r>=3)++ans;
				}
			}
			cout<<ans<<"\n";
		}
	}
	return 0;
}
