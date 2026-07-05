#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define cll const ll
#define rep(i,a,b) for(ll i=a;i<=b;++i)
#define Rep(i,a,b) for(ll i=b;i>=a;--i)
#define Set(a,b) memset(a,b,sizeof(a))
#define Cpy(a,b) memcpy(a,b,sizeof(b))
#define all(x) x.begin(),x.end()
using namespace std;
cll N=100009;
ll c,n,m; vector<ll> to[N];
void solveJH(){
	ll rt=0;
	rep(i,1,n)if(to[i].size()!=1)rt=i;
	rep(i,1,m){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<ll> X,Y;
		if(s==t)X.push_back(s);
		else{
			X.push_back(rt);
			if(t!=rt)X.push_back(t);
			if(s!=rt)X.push_back(s);
		}
		Y=X; if(!ox)X.clear(),X.push_back(s); if(!oy)Y.clear(),Y.push_back(t);
		ll ans=0;
		for(ll a:X)for(ll b:Y){
			if(a==b)ans++;
			else if(a==rt)ans+=(r>=2);
			else if(b==rt)ans+=(r>=2);
			else ans+=(r>=3);
		}
		cout<<ans<<endl;
	}
}
namespace PreWork{
	ll p[N][20],tI[N],tO[N],dep[N],timer=0;
	void dfs(ll u,ll fa){
		p[u][0]=fa; tI[u]=++timer, dep[u]=dep[fa]+1;
		rep(i,1,19)p[u][i]=p[p[u][i-1]][i-1];
		for(ll v:to[u])if(v!=fa)dfs(v,u);
		tO[u]=timer;
	}
	bool up(ll u,ll v){return u==0||tI[u]<=tI[v]&&tO[v]<=tO[u];}
	ll lca(ll u,ll v){
		if(up(u,v))return u;
		if(up(v,u))return v;
		Rep(i,0,19)if(!up(p[u][i],v))u=p[u][i];
		return p[u][0];
	}
	ll dist(ll u,ll v){ return dep[u]+dep[v]-dep[lca(u,v)]; }
}
void solveR1(){
	PreWork::dfs(1,0);
	rep(i,1,m){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==1&&oy==1)cout<<PreWork::dist(s,t)<<endl;
		else if(ox^oy)cout<<1<<endl;
		else cout<<(s==t)<<endl;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	rep(i,2,n){
		ll u,v;cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	cin>>m;
	if(c==1)solveJH();
	else if(c==2)solveR1();
	return 0;
}

