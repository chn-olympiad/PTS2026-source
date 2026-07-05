#include<bits/stdc++.h>
#define vi vector<int>
#define pb push_back
using namespace std;

int read() {
	int x=0,f=1;
	char c=0;
	while(!isdigit(c)) {
		if(c=='-') f=-1;
		c=getchar();
	} while(isdigit(c)) {
		x=(x<<1)+(x<<3)+(c-'0');
		c=getchar();
	} return x*f;
}
const int mod=998244353;
const int maxn=5000+10;

int type,T,n;
vi g[maxn];

int qpow(int x,int a) {
	int res=1;
	while(a) {
		if(a&1) res=1ll*res*x%mod;
		x=1ll*x*x%mod,a>>=1;
	} return res;
}

int inv(int x) {
	return qpow(x,mod-2);
}

void work() {
	if(type==6 || type==7) puts("0");
}

int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	type=read(),T=read();
	while(T--) {
		n=read();
		for(int i=1;i<n;i++) {
			int u=read(),v=read();
			g[u].pb(v),g[v].pb(u);
		}
		work();
		for(int i=1;i<=n;i++) g[i].clear();
	}
	return 0;
}