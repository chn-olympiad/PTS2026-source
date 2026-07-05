#include<bits/stdc++.h>
#define int long long
#define rep(i,a,n) for(int i=a; i<=n; i++)
#define dop(i,a,n) for(int i=n; i>=a; i--)
#define fast cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define fre(k) freopen(k".in","r",stdin),freopen(k".out","w",stdout)
using namespace std;
const int N=5010,P=998244353;
int c,t,n,u,v,sum,fa[N],f[N],dep[N],mx[N],k[N],fk[N];
vector<int> g[N];
int ksm(int a,int b){
	int res=1;
	for(;b;b>>=1){
		if(b&1) res=(res*a)%P;
		a=(a*a)%P;
	}
	return res;
}
void dfs(int x,int d){
	dep[x]=d;
	int res=0;
	if(g[x].empty()) res=mx[x]=1;
	for(int i:g[x]){
		dfs(i,d+1);
		mx[x]=max(mx[x],mx[i]+1);
		res=(res+mx[i])%P;
	}
	for(int i:g[x]){
		k[i]=(mx[i]*ksm(res,P-2))%P;
		fk[i]=(((res-mx[i]+P)%P)*ksm(res,P-2))%P;
	}
}
void dfs2(int x){
	f[x]=((f[fa[x]]*k[x])%P+((f[fa[x]]+1)*fk[x])%P)%P;
	sum=(sum+f[x])%P;
	for(int i:g[x]) dfs2(i);
}
signed main(){
	fre("recollector");
	fast;
	cin>>c>>t;
	while(t--){
		sum=0;
		cin>>n;
		rep(i,0,n) f[i]=fa[i]=k[i]=fk[i]=mx[i]=dep[i]=0,g[i].clear();
		rep(i,1,n-1){
			cin>>u>>v;
			g[u].push_back(v);
			fa[v]=u;
		}
		dfs(1,1);dfs2(1);
		cout<<sum<<"\n";
	}
	return 0;
}

