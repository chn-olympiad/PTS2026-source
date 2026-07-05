#include<bits/stdc++.h>
#define ll long long 

using namespace std  ;

const ll N=1e6+10 ;

ll c,n,m ;
vector<ll> g[N] ;
deque<ll> f[N] ;
ll st[N] ;
ll comp(ll x,ll y) {
	for(int i=0;i<min((ll)f[x].size(),(ll)f[y].size());i++) {
		if(f[x][i]<f[y][i]) {
			return 0 ; 
		}
		if(f[x][i]>f[y][i]) {
			return 1 ;
		}
	}
	if(f[x].size()!=f[y].size()) return f[x].size()>f[y].size() ;
	return 1 ;
}
void dfs(ll x,ll fa) {
	ll cnt=0 ;
	for(int v:g[x]) {
		if(v==fa) continue ;
		dfs(v,x) ;
		st[++cnt]=v ;
	}
	sort(st+1,st+cnt+1,[&](ll x,ll y){
		return comp(x,y) ;
	}) ;
	for(int i=1;i<=cnt;i++) {
		ll cur=st[i] ;
		for(ll v:f[cur]) {
			f[x].push_back(v) ;
		}
	}
	f[x].push_front(1) ;
	f[x].push_back(0) ;
}
ll eq(ll x,ll y) {
	if(f[x].size()!=f[y].size()) {
		return false ;
	} 
	for(int i=0;i<(ll)f[x].size();i++) {
		if(f[x][i]!=f[y][i]) {
			return false ;
		}
	}
	return true ;
}
ll dep[N] ,pf[N];
ll ff[100010][21] ;
ll id[N] ,rk[N];
ll ans[2010][2010] ; 
ll lca(ll x,ll y) {
	if(dep[x]<dep[y]) {
		swap(x,y) ;
	}
	for(int i=19;i>=0;i--) {
		if(dep[x]-pf[i]>=dep[y]) {
			x=ff[x][i] ;
		}
	}
	assert(dep[x]==dep[y]) ;
	if(x==y) return x;
	for(int i=19;i>=0;i--) {
		if(ff[x][i]!=ff[y][i]) {
			x=ff[x][i] ;y=ff[y][i] ;
		}
	}
	assert(ff[x][0]==ff[y][0]) ;
	return ff[x][0] ;
}

ll xx[N],yy[N] ; 

void solve1() {
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) f[j].clear() ;
		dfs(i,0) ;
		for(int j=1;j<=n;j++) id[j]=j ;
		
//		cout<<"this is f arr"<<endl ;
//		for(int j=1;j<=n;j++) {
//			for(ll val:f[j]) {
//				cout<<val ;
//			}
//			cout<<endl ;
//		}
		sort(id+1,id+n+1,[&](ll x,ll y){
			return comp(x,y) ;
		}) ;
		ll nw=1 ;rk[id[1]]=1 ;
		for(int i=2;i<=n;i++) {
			if(!eq(id[i],id[i-1])) {
				nw=i ;
			}
//			else {
//				cout<<"is it?"<<endl ;
//			}
			ll cur=id[i] ;
			rk[cur]=nw ;
		}
		//rk现在的值即为f(i,j)
		for(int j=1;j<=n;j++) {
			ans[i][j]=rk[j] ;
		}
	}
	
	/*
	cout<<"this is ans"<<endl ;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			cout<<ans[i][j]<<" " ;
		}
		cout<<endl ;
	}
	*/
	
	cin>>m ;
	for(int i=1;i<=m;i++) {
		ll s,t,ox,oy,r ;
		cin>>s>>t>>ox>>oy>>r ;
		//默认ox和oy的值都为0 ;
		ll len1=0,len2=0 ;
		if(ox==0) {
			len1=1 ;
			xx[1]=s ;
		}
		else {
			ll lc=lca(s,t) ;
			ll sit=s ;
			while(1) {
				xx[++len1]=sit ;
				if(sit==lc) break ;
				sit=ff[sit][0] ;
			}
			sit=t ;
			while(sit!=lc) {
				xx[++len1]=sit ;
				sit=ff[sit][0] ;
			}
		}
		if(oy==0) {
			len2=1 ;
			yy[1]=t ;
		}
		else {
			ll lc=lca(s,t) ;
			ll sit=s ;
			while(1) {
				yy[++len2]=sit ;
				if(sit==lc) break ;
				sit=ff[sit][0] ; 
			}
			sit=t ;
			while(sit!=lc) {
				yy[++len2]=sit ;
				sit=ff[sit][0] ;
			}
		}
		ll pri=0 ;
//		cout<<"len1 and len2 "<<len1<<" "<<len2<<endl ;
		for(int j=1;j<=len1;j++) {
			for(int k=1;k<=len2;k++) {
				if(ans[xx[j]][yy[k]]<=r) {
					pri++ ;
				}
			}
		}
		cout<<pri<<endl ;
		
//		if(ans[s][t]<=r) {
//			cout<<"1"<<endl ;
//		}
//		else cout<<"0"<<endl ;
	}
}

void dfs0(ll x,ll fa) {
	ff[x][0]=fa ;
	for(int i=1;i<=19;i++) {
		ff[x][i]=ff[ff[x][i-1]][i-1] ;
	}
	dep[x]=dep[fa]+1 ;
	for(int v:g[x]) {
		if(v==fa) continue ;
		dfs0(v,x) ;
	}
}

int main() {
	freopen("industry.in","r",stdin) ;
	freopen("industry.out","w",stdout) ;
	cin>>c>>n ;
	pf[0]=1 ;
	for(int i=1;i<=40;i++) pf[i]=pf[i-1]*2 ;
	for(int i=1;i<n;i++) {
		ll u,v ;
		cin>>u>>v ;
		g[u].push_back(v) ;
		g[v].push_back(u) ; 
	}
	dfs0(1,0) ; 
//	dfs0(1,0) ;
//cout<<"afd "<<ff[8][0]<<endl;
//	while(1) {
//		ll xxx,yyy ;
//		cin>>xxx>>yyy ;
//		cout<<"some lca val "<<lca(xxx,yyy)<<endl ;
//	}
//	
	for(int i=1;i<=n;i++) f[i].clear() ;
//	cout<<"YES"<<endl ;
	solve1() ;
	return 0;
}
/*


0
8
1 8
1 2
1 3
8 4
8 5
2 6
3 7
2 3

5
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2


5
6
4 2
6 3
3 4
5 1
1 3
23
3 3 0 1 4
2 1 1 1 4
1 5 0 0 6
1 1 1 0 3
3 3 1 1 2
3 3 1 0 6
2 1 0 0 5
6 3 1 0 3
5 6 1 1 1
3 5 0 0 4
6 6 0 0 4
1 1 1 0 1
3 2 1 0 1
5 5 1 1 4
2 4 0 1 5
6 2 0 0 4
6 4 0 0 5
5 1 1 1 3
6 1 1 1 1
6 3 1 0 2
5 6 1 0 6
3 1 0 0 4
1 2 0 1 6

*/
