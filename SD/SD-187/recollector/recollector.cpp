#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define si signed
#define fst ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fp(s) string sssss=s;freopen((sssss+".in").c_str(),"r",stdin);freopen((sssss+".out").c_str(),"w",stdout);
#define rep(i,x,y) for(int i=x;i<=y;++i)
#define per(i,x,y) for(int i=x;i>=y;--i)
#define inl inline
#define ull ui long long
#define ui unsigned
#define at(x,y) for(auto x:y)
#define lll __int128
#define pb push_back
#define eb emplace_back
#define eush emplace 
using namespace std;
const int N=5e3+5,MOD=998244353;
vector<int>g[N];
int len[N][N],fl[N],n,iv[N],h[N],f[N],e[N],siz[N];
inl int ksm(int a,int b){
	int num=a%MOD,ans=1;
	while(b){
		if(b&1) (ans*=num)%=MOD;
		(num*=num)%=MOD;
		b>>=1;
	}
	return ans;
}
inl int subm(int a){
	if(a<0) return a+MOD;
	return a; 
}
inl int addm(int a){
	if(a>=MOD) return a-MOD;
	return a;
}
inl void dfs(int u,int ft){
	bool flag=0;
	int sumh=0;
	len[u][0]=h[u]=siz[u]=1;
	at(v,g[u])
		if(v!=ft){
			flag=1;
			dfs(v,u);
			h[u]=max(h[u],h[v]+1);
			siz[u]+=siz[v];
			rep(i,0,sumh) f[i]=len[u][i];
			rep(i,0,sumh+h[v]) len[u][i]=0;
			rep(i,0,sumh)
				rep(j,0,h[v]) len[u][i+j]=(len[u][i+j]+f[i]*len[v][j])%MOD;
			sumh+=h[v];
		}
	rep(i,0,h[u]) fl[i]=0;
//	if(u==1){
//		cout<<" "<<u<<endl;
//		rep(i,0,sumh) cout<<len[u][i]<<' ';
//		cout<<endl;
//	}
	at(v,g[u])
		if(v!=ft){
			int inv0=ksm(len[v][h[v]],MOD-2);
			rep(i,0,sumh) f[i]=len[u][i];
			rep(i,0,sumh) len[u][i]=0;
			per(i,sumh-h[v],0){
				int p=f[i+h[v]];
				rep(j,0,h[v]-1) p=subm(p-len[v][j]*len[u][i-j+h[v]]%MOD);
//				if(u==1) cout<<u<<' '<<v<<' '<<i<<' '<<len[v][3]*len[u][3]%MOD<<endl;
				len[u][i]=p*inv0%MOD;
			}
//			cout<<len[u][3]*len[v][3]%MOD<<' '<<f[6]<<endl;
//			if(u==1){
//				cout<<u<<' '<<v<<endl;
//				rep(i,0,sumh-h[v]) cout<<len[u][i]<<' ';
//				cout<<endl;
//			}
			rep(i,0,sumh-h[v])
				rep(j,0,h[v]){
					int p=len[u][i]*len[v][j]%MOD*j%MOD*iv[i+j]%MOD;
					fl[j+1]=addm(fl[j+1]+p);
					e[v]=addm(e[v]+p);
//					cout<<u<<' '<<v<<' '<<i<<' '<<j<<' '<<len[v][j]<<endl;
				}
			rep(i,0,sumh-h[v]) f[i]=len[u][i];
			rep(i,0,sumh) len[u][i]=0;
			rep(i,0,sumh-h[v])
				rep(j,0,h[v]) len[u][i+j]=(len[u][i+j]+f[i]*len[v][j])%MOD;
		}
	if(!flag) fl[1]=1;
	rep(i,0,h[u]) len[u][i]=fl[i];
}
inl void solve(){
	int ans=0;
	cin>>n;
	rep(i,0,n+1) g[i].clear();
	rep(i,0,n+1)
		rep(j,0,n+1) len[i][j]=0;
	rep(i,0,n+1) h[i]=f[i]=e[i]=siz[i]=fl[i]=0; 
	rep(i,2,n){
		int u,v;
		cin>>u>>v;
		g[u].pb(v);
		g[v].pb(u);
	}
	dfs(1,0);
	rep(i,2,n) ans=(ans+subm(1-e[i])*siz[i])%MOD;
//	rep(i,2,n) cout<<i<<' '<<e[i]<<' '<<siz[i]<<endl;
	cout<<ans<<endl;
}
si main(){
	fp("recollector");
	fst;
	int myddx,t;
	cin>>myddx>>t;
	iv[1]=1;
	rep(i,2,5000) iv[i]=(MOD-MOD/i)*iv[MOD%i]%MOD;
	while(t--) solve();
	return 0;
}
/*
0 1
9
1 2
1 3
2 4
2 5
5 6
3 7
3 8
8 9
*/
