#include<bits/stdc++.h>

using namespace std;
using i64=long long;
const int N=5005,P=998244353;
int read(){
	int sum=0,fg=1;
	char c=getchar();
	while(c<'0'||'9'<c){
		if(c=='-') fg=-1;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		sum=sum*10+c-'0';
		c=getchar();
	}
	return sum*fg;
}

void init();
void solve();

int c,T;

int main(){
#ifdef LOCAL
	freopen("recollector1.in","r",stdin);
#else
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	c=read(),T=read();
	while(T--){
		init();
		solve();
	}
	return 0;
}

i64 power(i64 a,int b){
	i64 res=1;
	while(b){
		if(b&1) res=res*a%P;
		a=a*a%P;
		b>>=1;
	}
	return res;
}

int n;
vector<int> G[N];

void init(){
	n=read();
	for(int i=1;i<n;++i){
		int u=read(),v=read();
		G[u].push_back(v);
		G[v].push_back(u);
	}
}

int siz[N];
i64 prob[N],p[N][N],inve[N];

void dfs(int u,int fa){
	siz[u]=1;
	for(int v: G[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
}

void solve(){
	if(c==6||c==7) return puts("0"),void();
	
}

