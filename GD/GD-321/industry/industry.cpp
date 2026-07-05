#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+4;
const int R=21;
ll c,n,m,x,dep[N],f[N][R];
ll tot,head[N];
bool vis[N];
vector<ll> now[N];
struct Edge{
	ll to,nxt;
}e[N<<1];
void add_edge(ll u,ll v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
void dfs1(ll u,ll fa){
	dep[u]=dep[fa]+1;
	f[u][0]=fa;
	for(int i=head[u];i;i=e[i].nxt){
		ll v=e[i].to;
		if(v==fa){
			continue;
		}
		dfs1(v,u);
	}
}
void dfs2(ll u,ll fa){
	bool flag=false;
	for(int i=head[u];i;i=e[i].nxt){
		ll v=e[i].to;
		if(v==fa){
			continue;
		}
		flag=true;
		dfs2(v,u);
		for(int j=0;j<now[v].size();j++){
			now[u].push_back(now[v][j]+1);
		}
	}
	if(!flag){
		now[u].push_back(1);
	}
}
ll LCA(ll x,ll y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	for(int i=17;i>=0;i--){
		if(dep[f[x][i]]>=dep[y]){
			x=f[x][i];
		}
	}
	if(x==y){
		return x;
	}
	for(int i=17;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
bool check(vector<ll> a,vector<ll> b){
	for(int i=0;i<min(a.size(),b.size());i++){
		if(a[i]>b[i]){
			return true;
		}
		if(a[i]<b[i]){
			return false;
		}
	}
	if(a.size()>b.size()){
		return true;
	}else{
		return false;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	if(c==1){
		for(int i=2;i<=n;i++){
			ll u,v;
			cin>>u>>v;
			if(vis[u]){
				x=u;
			}else{
				vis[u]=true;
			}
			if(vis[v]){
				x=v;
			}else{
				vis[v]=true;
			}
		}
		cin>>m;
		while(m--){
			ll s,t,ox,oy,r,rk;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy){
				if(s==x){
					rk=(t==x)?1:2;
				}else{
					rk=(t==s)?1:((t==x)?2:3);
				}
				cout<<(rk<=r)<<'\n';
			}else if(!ox&&oy||ox&&!oy){
				if(s==x){
					rk=1+(t!=x&&r>=2);
				}else{
					rk=1+(t!=s&&r>=2)+(t!=s&&t!=x&&r>=3);
				}
				cout<<rk<<'\n';
			}else{
				if(s==t){
					rk=1;
				}else if(s==x||t==x){
					rk=2+((r>=2)<<1);
				}else{
					rk=3+((r>=2)<<2)+((r>=3)<<1);
				}
				cout<<rk<<'\n';
			}
		}
	}else if(c==2){
		for(int i=2;i<=n;i++){
			ll u,v;
			cin>>u>>v;
			add_edge(u,v);
			add_edge(v,u);
		}
		dfs1(1,0);
		for(int j=1;j<=17;j++){
			for(int i=1;i<=n;i++){
				f[i][j]=f[f[i][j-1]][j-1];
			}
		}
		cin>>m;
		while(m--){
			ll s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy){
				ll l=LCA(s,t);
				cout<<dep[s]+dep[t]-dep[l]-dep[f[l][0]]<<'\n';
			}else if(!ox&&!oy){
				cout<<(s==t)<<'\n';
			}else{
				cout<<"1\n";
			}
		}
	}else{
		for(int i=2;i<=n;i++){
			ll u,v;
			cin>>u>>v;
			add_edge(u,v);
			add_edge(v,u);
		}
		cin>>m;
		while(m--){
			ll s,t,ox,oy,r,id=1;
			cin>>s>>t>>ox>>oy>>r;
			for(int i=1;i<=n;i++){
				now[i].clear();
			}
			dfs2(s,0);
			for(int i=1;i<=n;i++){
				if(i==t){
					continue;
				}
				id+=check(now[i],now[t]);
			}
			cout<<(id<=r)<<'\n';
		}
	}
	return 0;
}
