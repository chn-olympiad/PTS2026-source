#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int MAXN=1e5+5,MR=2005;
mt19937_64 rnd(time(0));
int n,m,C,ff[MAXN],dep[MAXN],rk[MR][MR],d[MR];
ll hs[MAXN];
vector<int> edg[MAXN];
namespace juhua{
void main(){
	int x=1;
	while(edg[x].size()!=n-1) x++;
	for(int i=1;i<=n;i++) if(i!=x) ff[i]=x,dep[i]=1;
	int q;cin>>q;
	while(q--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int> I,X,Y;
		X.push_back(s);Y.push_back(t);
		while(s!=t){
			if(dep[s]<dep[t]) swap(s,t);
			I.push_back(s);s=ff[s];
		}
		I.push_back(s);
		if(ox) X=I;
		if(oy) Y=I;
		int ans=0;
		for(int i:X) for(int j:Y) ans+=((i==x?(j==x?1:2):((j==i?1:(j==x?2:3))))<=r);
		cout<<ans<<'\n';
	}
}
}
namespace distance{
int a[20][MAXN],lg[MAXN],in[MAXN],tot;
int chk(int x,int y){return dep[x]<dep[y]?x:y;}
void dfs(int u,int fa){
	in[u]=++tot;a[0][tot]=fa,dep[u]=dep[fa]+1;
	for(int v:edg[u]) if(v!=fa) dfs(v,u);
}
int lca(int x,int y){
	if(x==y) return x;
	x=in[x],y=in[y];
	if(x>y) swap(x,y);
	int k=lg[y-(x++)];
	return chk(a[k][x],a[k][y-(1<<k)+1]);
}
int dis(int x,int y){
	int k=lca(x,y);
	return dep[x]+dep[y]-2*dep[k];
}
void main(){
	for(int i=2;i<=n;i++) lg[i]=lg[i>>1]+1;
	dfs(1,0);
	for(int i=1;i<20;i++) for(int j=1;j+(1<<i)-1<=n;j++)
		a[i][j]=chk(a[i-1][j],a[i-1][j+(1<<i-1)]);
	int q;cin>>q;
	while(q--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0) cout<<(s==t)<<'\n';
		else if(ox==0||oy==0) cout<<1<<'\n';
		else cout<<dis(s,t)+1<<'\n';
	}
}
} 
struct info{
int d;
vector<ll> son;
};
unordered_map<ll,bool> mp;
unordered_map<ll,ll> F;
unordered_map<ll,info> I;
ll randf(ll x){return F.count(x)?F[x]:F[x]=rnd();}
bool cmp(ll x,ll y){
	if(x==y) return 0;
	bool o=false;
	if(x>y) swap(x,y),o=true;
	if(mp.count(x^y)) return mp[x^y]^o;
	const auto &wx=I[x],&wy=I[y];
	if(wx.d!=wy.d){
		mp[x^y]=(wx.d>wy.d);
		return mp[x^y]^o;
	}
	for(int i=0;i<wx.son.size()&&i<wy.son.size();i++) if(wx.son[i]!=wy.son[i]){
		mp[x^y]=cmp(wx.son[i],wy.son[i]);
		return mp[x^y]^o;
	}
	mp[x^y]=wx.son.size()>wy.son.size();
	return mp[x^y]^o;
}
void dfs(int u,int fa){
	hs[u]=0;dep[u]=dep[fa]+1;ff[u]=fa;d[u]=1;
	for(int v:edg[u]) if(v!=fa) dfs(v,u),hs[u]+=hs[v],d[u]=max(d[u],d[v]+1);
	hs[u]=randf(hs[u]);
	if(!I.count(hs[u])){
		info w;w.d=0;
		for(int v:edg[u]) if(v!=fa) w.son.push_back(hs[v]),w.d=max(w.d,d[v]);
		sort(w.son.begin(),w.son.end(),cmp);
		I[hs[u]]=w;
//		cerr<<"value "<<hs[u]<<endl;
//		cerr<<w.d<<'\n';
//		for(auto i:w.son) cerr<<i<<' ';cerr<<endl;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>C>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		edg[u].push_back(v);
		edg[v].push_back(u);
	}
	if(C==1) {juhua::main();return 0;}
	if(C==2) {distance::main();return 0;}
	assert(n<=2000);
	// make sure ox=oy=0
	// compare each x: neibours
	// aaa, buxiangxie O(nlogn)
	// haishilaixie O(n^2) ba
	// zenme haiyou log ...
	for(int i=1;i<=n;i++){
		dfs(i,0);
		vector<pair<ll,int>> vec;
//		for(int i=1;i<=n;i++) cerr<<hs[i]<<" \n"[i==n];
		for(int j=1;j<=n;j++) vec.push_back(make_pair(hs[j],j));
		sort(vec.begin(),vec.end(),[&](auto x,auto y){
			return x.first!=y.first?cmp(x.first,y.first):x.second<y.second;
		});
//		cerr<<"====> "<<cmp(hs[1],hs[2])<<endl;
		for(int j=0;j<vec.size();j++){
//			cerr<<vec[j].second<<' '<<vec[j].first<<'\n';
			rk[i][vec[j].second]=(j==0||vec[j].first!=vec[j-1].first?j+1:rk[i][vec[j-1].second]);
		}
	}
	int q;cin>>q;
	while(q--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int> I,X,Y;
		X.push_back(s);Y.push_back(t);
		while(s!=t){
			if(dep[s]<dep[t]) swap(s,t);
			I.push_back(s);s=ff[s];
		}
		I.push_back(s);
		if(ox) X=I;
		if(oy) Y=I;
		int ans=0;
		for(int i:X) for(int j:Y) ans+=(rk[i][j]<=r);
		cout<<ans<<'\n';
	}
}

