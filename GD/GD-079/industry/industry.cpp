#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
const ld eps=1e-15;
const ll MAXN=100000;
ll CASE,n,m,fa[17][MAXN+5],mi[17],dep[MAXN+5],f[MAXN+5],nrt;
ld pm[MAXN+5];
vector<ll> E[MAXN+5];
vector<ll> son[MAXN+5];
void dfs(ll h,ll FA){
	fa[0][h]=FA;
	dep[h]=dep[FA]+1;
	for(ll i=1;i<=16;i++) fa[i][h]=fa[i-1][fa[i-1][h]];
	for(auto x:E[h]){
		if(x!=FA){
			dfs(x,h);
			for(auto y:son[x]) son[h].push_back(y);
			son[h].push_back(x);
		}
	}
}
ll lca(ll x,ll y){
	if(dep[x]>dep[y]) swap(x,y);
	for(ll i=16;i>=0;i--) if(dep[y]-dep[x]>=mi[i]) y=fa[i][y];
	if(x==y) return x;
	for(ll i=16;i>=0;i--) if(fa[i][x]!=fa[i][y]) x=fa[i][x],y=fa[i][y];
	return fa[0][x];
}
ll lgth(ll x,ll y){
	ll t=lca(x,y);
	return dep[x]+dep[y]-dep[t]*2;
}
ll fatther(ll x,ll y){
	ll a=lgth(x,nrt),b=lgth(y,nrt),c=lgth(x,y);
	if(b==a+c) return 1;
	if(a==b+c) return 2;
	return 0;
}
bool cmp2(ll x,ll y){
	return pm[x]>pm[y];
}
ll cmp(ll x,ll y){
	ll num=fatther(x,y);
	if(num!=0) return num;
	sort(son[x].begin(),son[x].end(),cmp2);
	sort(son[y].begin(),son[y].end(),cmp2);
	ll xs=son[x].size(),ys=son[y].size();
	for(ll i=0;i<xs&&i<ys;i++){
		if(pm[son[x][i]]-pm[son[y][i]]>eps) return 1;
		if(pm[son[y][i]]-pm[son[x][i]]>eps) return 2;
	}
	if(xs>ys) return 1;
	if(ys>xs) return 2;
	return 0;
}
void dfs2(ll h,ll fa){
	if(fa!=0&&E[h].size()==1){
		pm[h]=1000000000;
		return;
	}
	for(auto x:E[h]) if(x!=fa) dfs2(x,h);
	ld maxi=2000000000,mini=0;
	for(ll i=1;i<=n;i++) if(pm[i]>mini&&pm[i]<maxi){//¿ÉÍÆ·Ö 
		ll ppq=cmp(h,i);
		if(ppq==1) mini=pm[i];
		else if(ppq==2) maxi=pm[i];
		else{
			pm[h]=pm[i];
			break;
		}
	}
	if(abs(pm[h]+1)<=eps) pm[h]=(maxi+mini)/2.0;
}
ll ls[MAXN+5];
bool cmp3(ll x,ll y){
	return pm[x]>pm[y];
}
void fin(ll rt){
	nrt=rt;
	for(ll i=1;i<=n;i++) pm[i]=-1;
	dfs2(rt,0);
	for(ll i=1;i<=n;i++) ls[i]=i;
	sort(ls+1,ls+n+1,cmp3);
	for(ll i=1;i<=n;i++) f[ls[i]]=f[ls[i-1]]+1;
	for(ll i=2;i<=n;i++){
		if(pm[ls[i-1]]-pm[ls[i]]<eps) f[ls[i]]=f[ls[i-1]];
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	mi[0]=1;
	for(ll i=1;i<=16;i++) mi[i]=mi[i-1]*2;
	cin>>CASE>>n;
	for(ll i=1;i<n;i++){
		ll u,v;cin>>u>>v;
		E[u].push_back(v);
		E[v].push_back(u);
	}
	dfs(1,0);
	cin>>m;
	ll tt=0;
	while(m--){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		tt++;
		if(r==1){
			if(ox==1&&oy==1){
				ll p=lca(s,t);
				cout<<dep[s]+dep[t]-dep[p]*2+1<<"\n"; 
			}
			else if(ox==1||oy==1) cout<<"1\n";
			else if(s==t) cout<<"1\n";
			else cout<<"0\n";
		}
		else{
			ll p=lca(s,t);
			vector<ll> pt;
			ll S=s,T=t;
			while(S!=p){
				pt.push_back(S);
				S=fa[0][S];
			}
			while(T!=p){
				pt.push_back(T);
				T=fa[0][T];
			}
			pt.push_back(p);
			if(ox==0){
				fin(s);
				if(oy==0){
					if(f[t]<=r) cout<<"1\n";
					else cout<<"0\n";
				}
				else{
					ll tot=0;
					for(auto x:pt) if(f[x]<=r) tot++;
					cout<<tot<<"\n";
				}
			}
			else{
				ll tot=0;
				for(auto x:pt){
					fin(x);
					if(oy==0){
						if(f[t]<=r) tot++;
					}
					else{
						for(auto y:pt) if(f[y]<=r) tot++;
					}
				}
				cout<<tot<<"\n";
			}
		}
	}
	return 0;
}
