#include <bits/stdc++.h>
using namespace std;
using ll=long long;
template<typename T>
ll SZ(const T &a){
	return a.size();
}
constexpr ll N=100010;
namespace sub1{
	ll n,q,dg[N];
	void solve(){
		cin>>n;
		for(ll i=1,u,v;i<n;i++){
			cin>>u>>v;
			dg[u]++;
			dg[v]++;
		}
		ll rt=1;
		for(ll i=1;i<=n;i++){
			if(dg[i]>1){
				rt=i;
			}
		}
		cin>>q;
		for(ll i=1,u,v,ou,ov,k;i<=q;i++){
			cin>>u>>v>>ou>>ov>>k;
			vector<ll> A={u},B={v};
			if(ou&&u!=v){
				if(v!=rt){
					A.push_back(v);
				}
				if(u!=rt){
					A.push_back(rt);
				}
			}
			if(ov&&u!=v){
				if(u!=rt){
					B.push_back(u);
				}
				if(v!=rt){
					B.push_back(rt);
				}
			}
			ll ans=0;
			for(ll x:A){
				for(ll y:B){
					if(x==y){
						ans++;
					}
					else if((x==rt)^(y==rt)){
						ans+=(k>=2);
					}
					else{
						ans+=(k>=3);
					}
				}
			}
			cout<<ans<<"\n";
		}
	}
}
namespace sub2{
	ll n,q,t,tl[N],fa[N],dp[N],mn[17][N];
	vector<ll> T[N];
	ll cmp(ll u,ll v){
		return tl[u]<tl[v];
	}
	ll LCA(ll u,ll v){
		if(u==v){
			return u;
		}
		if(cmp(v,u)){
			swap(u,v);
		}
		ll l=tl[u]+1,r=tl[v],k=__lg(r-l+1);
		return min(mn[k][l],mn[k][r-(1ll<<k)+1],cmp);
	}
	void dfs(ll u){
		dp[u]=dp[fa[u]]+1;
		mn[0][tl[u]=++t]=fa[u];
		for(ll v:T[u]){
			fa[v]=u;
			T[v].erase(find(T[v].begin(),T[v].end(),u));
			dfs(v);
		}
	}
	ll Dis(ll u,ll v){
		return dp[u]+dp[v]-2*dp[LCA(u,v)];
	}
	void solve(){
		cin>>n;
		for(ll i=1,u,v;i<n;i++){
			cin>>u>>v;
			T[u].push_back(v);
			T[v].push_back(u);
		}
		dfs(1);
		for(ll i=1;i<17;i++){
			for(ll j=1;j<=n-(1ll<<i)+1;j++){
				mn[i][j]=min(mn[i-1][j],mn[i-1][j+(1ll<<(i-1))],cmp);
			}
		}
		cin>>q;
		for(ll i=1,u,v,ou,ov,k;i<=q;i++){
			cin>>u>>v>>ou>>ov>>k;
			if(ou&&ov){
				cout<<Dis(u,v)+1<<"\n";
			}
			else if(!ou&&!ov&&u!=v){
				cout<<"0\n";
			}
			else{
				cout<<"1\n";
			}
		}	
	}
}
namespace sub3{
	constexpr ll N2=2010;
	ll n,q,fa[N2],C[N2],f[N2][N2];
	vector<ll> T[N2],a[N2];
	set<pair<vector<ll>,ll>> lf;
	void dfs(ll u){
		for(ll v:T[u]){
			if(v==fa[u]){
				continue;
			}
			fa[v]=u;
			C[u]++;
			dfs(v);
		}
		if(!C[u]){
			lf.insert({a[u],u});
		}
	}
	void solve(){
		cin>>n;
		for(ll i=1,u,v;i<n;i++){
			cin>>u>>v;
			T[u].push_back(v);
			T[v].push_back(u);
		}
		for(ll i=1;i<=n;i++){
			fa[i]=0;
			for(ll j=1;j<=n;j++){
				C[j]=0;
				a[j].clear();
			}
			dfs(i);
			ll lst=0;
			vector<ll> A;
			while(!lf.empty()){
				ll u=lf.begin()->second;
				lf.erase(lf.begin());
				A.push_back(u);
				f[i][u]=(lst?f[i][lst]+(a[u]>a[lst]):1);
				a[fa[u]].push_back(f[i][u]);
				lst=u;
				if(!--C[fa[u]]){
					sort(a[fa[u]].begin(),a[fa[u]].end(),greater<ll>());
					lf.insert({a[fa[u]],fa[u]});
				}
			}
			reverse(A.begin(),A.end());
			for(ll j=0;j<SZ(A);j++){
				f[i][A[j]]=(!j||a[A[j]]<a[A[j-1]]?j+1:f[i][A[j-1]]);
			} 
		}
		cin>>q;
		for(ll i=1,u,v,ou,ov,k;i<=q;i++){
			cin>>u>>v>>ou>>ov>>k;
			cout<<(f[u][v]<=k)<<"\n";
		}
	}
}
namespace sub4{
	ll n,q,f[N],fa[N],son[N],C[N],f2[N];
	multiset<ll,greater<ll>> a[N];
	vector<ll> T[N],b[N];
	set<pair<vector<ll>,ll>> lf;
	void dfs3(ll u){
		for(ll v:T[u]){
			if(v==fa[u]){
				continue;
			}
			fa[v]=u;
			C[u]++;
			dfs3(v);
		}
		if(!C[u]){
			lf.insert({b[u],u});
		}
	}
	void dfs(ll u){
		f[u]=1;
		a[u].insert(1);
		for(ll v:T[u]){
			if(v==fa[u]){
				continue;
			}
			fa[v]=u;
			dfs(v);
			f[u]=max(f[u],f[v]+1);
			a[u].insert(f[v]+1);
		}
	}
	void dfs2(ll u){
		ll mx=0,c=0;
		for(ll v:T[u]){
			if(f[v]>mx){
				mx=f[son[u]=v];
				c=0;
			}
			if(f[v]==mx){
				c++;
			}
		}
		if(c>1){
			son[u]=0;
		}
		for(ll v:T[u]){
			if(v==fa[u]){
				continue;
			}
			a[u].erase(a[u].find(f[v]+1));
			f[u]=*a[u].begin();
			a[v].insert(f[u]+1);
			f[v]=*a[v].begin();
			dfs2(v);
			a[v].erase(a[v].find(f[u]+1));
			f[v]=*a[v].begin();
			a[u].insert(f[v]+1);
			f[u]=*a[u].begin();
		}
	}
	void solve(){
		cin>>n;
		for(ll i=1,u,v;i<n;i++){
			cin>>u>>v;
			T[u].push_back(v);
			T[v].push_back(u);
		}
		dfs(1);
		dfs2(1);
		for(ll i=1;i<=n;i++){
			if(son[i]){
				continue;
			}
			fa[i]=0;
			for(ll j=1;j<=n;j++){
				C[j]=0;
				b[j].clear();
			}
			dfs3(i);
			ll lst=0;
			vector<ll> A;
			while(!lf.empty()){
				ll u=lf.begin()->second;
				lf.erase(lf.begin());
				A.push_back(u);
				f2[u]=(lst?f2[lst]+(b[u]>b[lst]):1);
				b[fa[u]].push_back(f2[u]);
				lst=u;
				if(!--C[fa[u]]){
					sort(b[fa[u]].begin(),b[fa[u]].end(),greater<ll>());
					lf.insert({b[fa[u]],fa[u]});
				}
			}
			reverse(A.begin(),A.end());
			for(ll j=0;j<SZ(A);j++){
				f2[A[j]]=(!j||a[A[j]]<a[A[j-1]]?j+1:f2[A[j-1]]);
				if(f2[A[j]]==2){
					son[i]=A[j];
				}
			}
		}
		cin>>q;
		for(ll i=1,u,v,ou,ov,k;i<=q;i++){
			cin>>u>>v>>ou>>ov>>k;
			if(k==1){
				cout<<(u==v)<<"\n";
			}
			else{
				cout<<(son[u]==v)<<"\n";
			}
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll op;
	cin>>op;
	if(op==1){
		sub1::solve();
	}
	else if(op==2){
		sub2::solve();
	}
	else if(5<=op&&op<=8){
		sub3::solve();
	}
	else if(3<=op&&op<=4){
		sub4::solve();
	} 
	return 0;
}