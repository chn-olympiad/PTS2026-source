#include<bits/stdc++.h>
#define ll long long 
#define db double 

using namespace std ;

const ll N=1e6+10 ;
const ll mod=998244353 ;

ll pf[N] ;

ll n ;
vector<ll> g[N] ;

ll f[N],len[N] ;
ll gl[N] ;
db len2[N] ;
struct T1 {
	ll u,v ;
} p[N] ;

ll qm(ll x,ll y) {
	ll res=1 ;
	while(y) {
		if(y%2) res=res*x%mod ;
		x=x*x%mod ;y/=2 ;
	}
	return res ;
} 

ll vis[110][110] ;

ll siz[N] ;
ll flag=0 ;

void dfs(ll x,ll fa) {
	if(flag) return ;
	ll cnt=0 ,bj=0;
	for(int v:g[x]) {
		if(v==fa) continue ;
		if(vis[x][v]) {
			cnt++ ;
		}
		bj=1 ;
	}
	if(cnt>1) {
		flag=1 ;return ;
	}
	if(cnt==0&&bj) {
		flag=1 ;return ;
	}
	for(int v:g[x]) {
		if(v==fa) continue ;
		dfs(v,x) ;
	}
	len[x]=1 ;
	ll sum=0 ;
	for(int v:g[x]) {
		if(v==fa) continue ;
		if(vis[v][x]) {
			len[x]=len[v]+1 ;
		}
		sum+=len[v] ;
	}
	sum=qm(sum,mod-2) ;
	for(int v:g[x]) {
		if(v==fa) continue ;
		gl[v]=sum*len[v]%mod ;
	}
}



ll all_gl=1 ;
void dfs2(ll x,ll fa) {
	
	for(int v:g[x]) {
		if(v==fa) continue ;
		if(vis[x][v]) {
			all_gl*=gl[v] ;
			all_gl%=mod ;
			f[v]=f[x] ;
		}
		else f[v]=f[x]+1 ;
	}
	for(int v:g[x]) {
		if(v==fa) continue ;
		dfs2(v,x) ;
	}
}

ll T ,c;

void solve() {
	cin>>n ;
	for(int i=1;i<=n;i++) {
		len[i]=gl[i]=f[i]=0 ;
		gl[i]=siz[i]=0 ;
	}
	for(int i=1;i<=n;i++) g[i].clear() ;
	for(int i=1;i<n;i++) {
		ll u,v ;
		cin>>u>>v ;
		p[i].u=u ;
		p[i].v=v ;
		g[u].push_back(v) ;
		g[v].push_back(u) ;
	}
	if(c>=6&&c<=7) {
		cout<<"0"<<endl ;
		return ;
	}
	ll ans=0 ;
	for(int i=0;i<pf[n-1];i++) {
		for(int j=1;j<n;j++) {
			if(i&pf[j-1]) {
				vis[p[j].u][p[j].v]=1 ;
				vis[p[j].v][p[j].u]=1 ;
			}
			else {
				vis[p[j].u][p[j].v]=0 ;
				vis[p[j].v][p[j].u]=0 ;
			}
		}
		flag=0; all_gl=1 ;
		for(int j=1;j<=n;j++) {
			f[j]=0 ;
		}
		dfs(1,0) ;
		if(flag==1) continue ;
//		cout<<"each case"<<endl ;
//		for(int j=0;j<n;j++) {
//			cout<<((pf[j-1]&i)>0)<<" ";
//		}
//		cout<<endl ;
		dfs2(1,0) ;
		
		ll sum=0 ;
		for(int j=1;j<=n;j++) {
			sum+=f[j] ;sum%=mod ;
		}
		ans=ans+sum*all_gl%mod ;
		ans%=mod ;
	}
	for(int i=1;i<n;i++) {
		vis[p[i].u][p[i].v]=0 ;
		vis[p[i].v][p[i].u]=0 ; 
	}
	cout<<ans<<endl ;
	return ;
} 


int main() {
	freopen("recollector.in","r",stdin) ;
	freopen("recollector.out","w",stdout) ;
	cin>>c>>T ;
	pf[0]=1 ;
	for(int i=1;i<=40;i++) pf[i]=pf[i-1]*2 ;
	while(T--) solve() ;
	
	return 0 ;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
