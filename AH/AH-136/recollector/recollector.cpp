#include<bits/stdc++.h>
using namespace std;
const int p=998244353;
int pw(int a,int b=p-2){
	int res=1;
	while(b){
		if(b&1) res=1ll*res*a%p; a=1ll*a*a%p; b>>=1;
	}return res;
}
vector<int>g[5005];
int inv[5005];
int sz[5005];
int n;
struct poly{//维护多项式，其中n为次数
	int a[5005],n;
	int &operator[](int x){
		return a[x];
	}
	poly operator*(const poly &b)const{
		// for(int i=0;i<=n;i++) cerr<<a[i]<<' '; cerr<<'\n';
		// for(int i=0;i<=b.n;i++) cerr<<b.a[i]<<' '; cerr<<'\n';
		poly ans; ans.n=n+b.n; memset(ans.a,0,ans.n+1<<2);
		for(int i=0;i<=n;i++){
			for(int j=0;j<=b.n;j++){
				ans.a[i+j]+=1ll*a[i]*b.a[j]%p; ans.a[i+j]%=p;
			}
		}
		// for(int i=0;i<=ans.n;i++) cerr<<ans[i]<<' '; cerr<<'\n';
		return ans;
	}
	poly operator/(const poly &b)const{
		poly ans; ans.n=n-b.n; memset(ans.a,0,sizeof(ans.a));
		poly tmp=*this;
		int h=pw(b.a[b.n]);
		for(int i=n;i>=b.n;i--){
			ans.a[i-b.n]=1ll*tmp.a[i]*h%p;
			for(int j=0;j<=b.n;j++){
				tmp.a[i-b.n+j]+=p-1ll*ans.a[i-b.n]*b.a[j]%p; tmp.a[i-b.n+j]%=p;
			}
		}
		return ans;
	}
};
poly f[5005];
int h[5005];
inline int frac(int u,int v){
	return 1ll*u*inv[v]%p;
}
void dfs(int u,int fa){
	sz[u]=1;
	poly res; memset(&res,0,sizeof(res));
	res.n=0; res[0]=1;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i]; if(v==fa) continue; dfs(v,u); sz[u]+=sz[v];
		res=res*f[v];
	}
	if(sz[u]==1){
		f[u][0]=0; f[u][1]=1; f[u].n=1;
		return;
	}
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i]; if(v==fa) continue;
		poly nw=res/f[v];
		for(int j=0;j<=f[v].n;j++){
			for(int k=0;k<=nw.n;k++){
				int pro=1ll*nw[k]*f[v][j]%p*frac(j,j+k)%p;
				h[v]+=pro; h[v]%=p; f[u][j+1]+=pro; f[u][j+1]%=p;
			}
			f[u].n=max(f[u].n,f[v].n+1);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin); freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	for(int i=1;i<=5000;i++) inv[i]=pw(i);
	int c,t; cin>>c>>t; while(t--){
		cin>>n; for(int i=1,u,v;i<n;i++){
			cin>>u>>v; g[u].push_back(v); g[v].push_back(u);
		}
		dfs(1,0);
		h[1]=1;
		int ans=0;
		for(int i=1;i<=n;i++){
			ans+=1ll*sz[i]*(p+1-h[i])%p; ans%=p;
		}
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++) g[i].clear();
		memset(h,0,sizeof(h));
		memset(f,0,sizeof(f));
		memset(sz,0,sizeof(sz));
	}
	return 0;
}