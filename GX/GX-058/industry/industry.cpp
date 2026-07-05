#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
typedef long long ll;
const ll maxn=100007;
ll cid,n,m;
vector<ll> edge[maxn];
namespace T1{
	ll calc(ll x,ll y,ll r,ll X){
		if(x==X){
			if(r>=2) return 1;
			else return y==X;
		}else{
			if(r>=3) return 1;
			else if(r==2) return y==X||y==x;
			else return y==x;
		}
	}
	ll query(ll s,ll t,ll ox,ll oy,ll r,ll X){
		vector<ll> ss,tt,st;
		if(s==t) st.pb(s);
		else{
			if(s!=X) st.pb(s);
			if(t!=X) st.pb(t);
			st.pb(X);
		}
		if(ox) ss=st;
		else ss.pb(s);
		if(oy) tt=st;
		else tt.pb(t);
		ll res=0;
		for(auto x:ss)for(auto y:tt) res+=calc(x,y,r,X);
		return res;
	}
	void solve(void){
		ll x=-1;
		for(ll i=1;i<=n;i++)if(edge[i].size()==n-1){x=i; break;}
		for(ll i=1,s,t,r,ox,oy;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			cout<<query(s,t,ox,oy,r,x)<<"\n";
		}
	}
}
namespace T3{
ll fs[maxn],md[maxn],dep[maxn];
vector<ll> s[maxn];
void dfs(ll u,ll fa){
	fs[u]=fa,dep[u]=dep[fa]+1,s[u].clear();
	vector<vector<ll> > vec;
	for(auto v:edge[u]){
		if(v==fa) continue;
		dfs(v,u),vec.pb(s[v]);
	}
	sort(vec.begin(),vec.end(),greater<vector<ll> >());
	for(auto x:vec){
		for(auto y:x) s[u].pb(y);
	}
	//if(s[u].size()) s[u].pb(-1);
	s[u].pb(edge[u].size()-(fa!=0));
}
ll query(ll x,ll y,ll r){
	dfs(x,0);
	/*for(ll i=1;i<=n;i++){
		for(auto x:s[i]) cout<<x;
		cout<<"\n";
	}*/
	ll rnk=1;
	for(ll i=1;i<=n;i++)if(s[i]>s[y]) rnk++;
	//cout<<rnk<<"\n";
	return rnk<=r;
}
void solve(void){
	for(ll i=1,s,t,r,ox,oy;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		cout<<query(s,t,r)<<"\n";
	}
}
}
int main(void){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>cid>>n;
	for(ll i=1,u,v;i<n;i++){
		cin>>u>>v;
		edge[u].pb(v),edge[v].pb(u);
	}
	cin>>m;
	if(cid==1) T1::solve();
	//else if(cid==2) T2::solve();
	else if(cid>=5&&cid<=8) T3::solve();
	return 0;
}