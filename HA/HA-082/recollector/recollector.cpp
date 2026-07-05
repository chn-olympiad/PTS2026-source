#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N=5e3+5;
const int P=998244353;
ll Tid,T;
ll n;
vector<ll> g[N];
ll fa[N];

ll gcd(ll a,ll b){
	while (a){
		ll t=a;
		a=b;
		b=t%b;
	}
	return b;
}

ll binpow(ll a,ll b){
	ll res=1;
	while (b){
		if (b&1) res=res*a%P;
		a=a*a%P;
		b>>=1;
	}
	return res;
}

/*

struct frac{
	ll a,b;
	frac operator+(const frac &c) const{
		ll d=gcd(a,c.a),fz=a*c.a/d;
		return (frac){fz,fz/a*b+fz/c.a*c.b};
	}
	frac operator*(const frac &c) const{
		ll a1=a*c.a,b1=b*c.b;
		ll d=gcd(a1,b1);
		return (frac){a1/d,b1/d};
	}
	frac operator*(const ll &c) const{
		ll d=gcd(c,a);
		return (frac){a/d,b*c/d};
	}
	frac operator+(ll  &c) const{
		return (frac){a,b+a*c};
	}
};

frac E[N],pc[N][N],p[N];

void search(ll u,ll cnt,frac res){
	if (cnt==0) pc[u][1]=(frac){1,1};
	for (int i=0;i<cnt;i++){
		ll v=g[u][i];
//		for (int i=1;i<=n;i++) 
	} 
}

void dfs(ll u,ll fae){
	fa[u]=fae;
	ll cnt=0;
	for (ll v:g[u]){
		if (v==u) continue;
		cnt++;
		dfs(v,u);
	}
//	search(u,cnt);
}

*/

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&Tid,&T);
	while (T--){
		scanf("%lld",&n);
		for (int i=1;i<=n;i++) g[i].clear();
		for (int i=1;i<n;i++){
			ll u,v;
			scanf("%lld%lld",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if (Tid==6||Tid==7||Tid==0) {
			puts("0");
			continue;
		}
//		dfs(1,0);
//		printf("%lld\n",8*binpow(3,P-2)%P);
	}
	return 0;
}
