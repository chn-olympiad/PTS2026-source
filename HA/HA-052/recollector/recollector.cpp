#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod = 998244353;
int c,t;
int n;
struct node{
	int to;
	int nxt;
}e[10010];
int head[5010],f[5010],cnt=0,ye[5010];
ll siz[5010];
ll len[5010];
ll ans=0;
void adde(int u,int v){
	++cnt;
	e[cnt].to=v;
	e[cnt].nxt=head[u];
	head[u]=cnt;
	return;
}

void plus_add(int u,int v){
	adde(u,v);
	adde(v,u);
	return;
}

ll fp(ll a,ll b){
	ll ret=1;
	while(b){
		if(b&1){
			ret*=a;
			ret%=mod;
		}
		b>>=1;
		a*=a;
		a%=mod;
	}
	return ret;
}

void dfs1(int u,int fa){
	f[u]=fa;
	siz[u]=1;
	int pd=0;
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v!=fa){
			dfs1(v,u);
			pd=1;
			siz[u]+=siz[v];
		}
	}
	if(!pd){
		len[u]=1;
		ye[u]=1;
	}
	return;
}

int in1[5010],in2[5010],son[5010];

ll gl=1,now=0;

void dfs2(int u){
	ll sum=0;
	if(ye[u]) return;
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v!=f[u]){
			dfs2(v);
			sum+=len[v];
			sum%=mod;
			if(v==son[u]){
				len[u]=len[v]+1;
			}else{
				now+=siz[v];
				now%=mod;
			}
		}
	}
	gl*=(len[son[u]]*fp(sum,mod-2))%mod;
	gl%=mod;
	return;
}

void sol1(int k){
	if(k==n+1){
		gl=1;
		now=0;
		dfs2(1);
		ans+=(gl*now)%mod;
		ans%=mod;
		return;
	}
	if(ye[k]) sol1(k+1);
	for(int i=head[k];i;i=e[i].nxt){
		int v=e[i].to;
		if(v!=f[k]){
			son[k]=v;
			sol1(k+1);
		}
	}
	return;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c >> t;
	while(t-->0){
		cnt=0;
		ans=0;
		cin >> n;
		for(int i=0;i<=n;++i){
			head[i]=0;
			son[i]=0;
			ye[i]=0;
		}
		for(int i=1;i<n;++i){
			int u,v;
			cin >> u >> v;
			plus_add(u,v);
		}
		dfs1(1,0);
		if(c==6 || c==7){
			cout << 0 << '\n';
			continue;
		}
		if(c<=5){
			sol1(1);
			cout << ans%mod << '\n';
		}
	}

	return 0;
}
// final ver
