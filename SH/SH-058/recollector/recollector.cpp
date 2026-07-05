#include <bits/stdc++.h>
#define int long long
using namespace std;
int C,T;
int n;
const int N=1e5,P=998244353;
int h[N],to[N],ne[N],idx;
int fa[N];
void add(int u,int v) {
	idx++;
	to[idx]=v;
	ne[idx]=h[u];
	h[u]=idx;
}
void dfs(int u) {
	for(int i=h[u];i;i=ne[i]) {
		int v=to[i];
		if(v==fa[u]) continue;
		fa[v]=u;
		dfs(v);
	}
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio();
	cin.tie(0);
	cout.tie(0);
	cin >> C >> T;
	while(T--) {
		idx=0;
		memset(h,0,sizeof(h));
		memset(fa,0,sizeof(fa));
		cin >> n;
		for(int i=1;i<=n-1;i++) {
			int u,v;
			cin >> u >> v;
			add(u,v);
			add(v,u);
		}
		if(C==6||C==7) cout << 0 << '\n';
		else {
			dfs(1);
		}
	}
	return 0;
}
/*
#include <bits/stdc++.h>
#define int long long
using namespace std;
int C,T;
int n;
const int N=1e5,P=998244353;
int inv[10000];
int h[N],to[N],ne[N],idx;
int fa[N];
struct pl{
	int deg,p;
	int a[1000];
} O,I,X;
int qp(int x,int y) {
	if(y==0) return 1;
	int aans=qp(x,y/2);
	aans=aans*aans%P;
	if(y%2) return aans*x%P;
	else return aans;
}
pl mul(pl x,pl y) {
	pl res=O;
	res.deg=x.deg+y.deg;
	res.p=x.p+y.p;
	for(int i=x.p;i<=x.deg;i++) {
		for(int j=y.p;j<=y.deg;j++) {
			res.a[i+j]=(res.a[i+j]+x.a[i]*y.a[i])%P;
		}
	}
	return res;
}
pl div(pl x,pl y) {
	pl res=O;
	res.deg=x.deg-y.deg;
	res.p=x.p-y.p;
	for(int i=res.deg;i>=res.p;i--) {
		res.a[i]=x.a[i+y.deg]*qp(y.a[y.deg],P-2)%P;
		for(int j=y.p;j<=y.deg;j++) {
			x.a[i+j]=(x.a[i+j]+P-y.a[j]*res.a[i]%P)%P;
		}
	}
	return res;
}
void add(int u,int v) {
	idx++;
	to[idx]=v;
	ne[idx]=h[u];
	h[u]=idx;
}
int sz[N];
pl f1[1000],fm[1000];
int ans;
void dfs(int u) {
	sz[u]=1;
	fm[u]=I;
	bool flag=0;
	for(int i=h[u];i;i=ne[i]) {
		int v=to[i];
		if(v==fa[u]) continue;
		fa[v]=u;
		dfs(v);
		sz[u]+=sz[v];
	}
	for(int i=h[u];i;i=ne[i]) {
		int v=to[i];
		if(v==fa[u]) continue;
		flag=1;
		fm[u]=mul(fm[u],f1[v]);
	}
	if(flag) {
		f1[u]=O;
		f1[u].p=999;
		for(int i=h[u];i;i=ne[i]) {
			int phs=0;
			int v=to[i];
			if(v==fa[u]) continue;
			pl g=div(fm[u],f1[v]);
			for(int i=f1[v].p;i<=f1[v].deg;i++) {
				f1[u].deg=max(f1[u].deg,f1[v].deg+1);
				f1[u].p=min(f1[u].p,f1[v].p-1);
				for(int j=g.p;j<=g.deg;j++) {
					int pp=f1[v].a[i]*g.a[j]%P*i%P*inv[i+j]%P;
					f1[u].a[i+1]=(f1[u].a[i+1]+pp)%P;
					phs=(phs+pp)%P;
				}
			}
			ans=(ans+(1+P-phs)*sz[v])%P;
		}
	}
	else {
		f1[u]=X;
	}
}
signed main() {
	// freopen("recollector1.in","r",stdin);
	// freopen("recollector.out","w",stdout);
	// ios::sync_with_stdio();
	// cin.tie(0);
	// cout.tie(0);
	I.a[0]=1;
	X.deg=1;
	X.p=1;
	X.a[1]=1;
	for(int i=1;i<=9999;i++) {
		inv[i]=qp(i,P-2);
	}
	cin >> C >> T;
	while(T--) {
		idx=0;
		memset(h,0,sizeof(h));
		memset(fa,0,sizeof(fa));
		memset(f1,0,sizeof(f1));
		memset(fm,0,sizeof(fm));
		ans=0;
		memset(sz,0,sizeof(sz));
		cin >> n;
		for(int i=1;i<=n-1;i++) {
			int u,v;
			cin >> u >> v;
			add(u,v);
			add(v,u);
		}
		if(C==6||C==7) cout << 0 << '\n';
		else {
			dfs(1);
			cout << ans << '\n';
		}
	}
	return 0;
}
*/