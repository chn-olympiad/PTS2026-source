#include <cstdio>
#include <unordered_map>
#include <cstring>
using namespace std;
const int N=5000,MOD=998244353;
long long power(long long a,long long b){
	long long res=1;
	while(b){
		if(b&1)res=res*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return res;
}
struct edge{
	int v,p;
}e[(N<<1)+5];
int n,h[N+5],sz[N+5],ec;
void adde(int u,int v){
	e[++ec]={v,h[u]};
	h[u]=ec;
}
long long f[N+5];
unordered_map<int,long long>p[N+5];
unordered_map<int,long long>psum[2][N+5];
void cadd(long long &a,long long b){
	a=(a+b)%MOD;
}
void cdel(long long &a,long long b){
	a=(a-b)%MOD;
	if(a<0)a+=MOD;
}
void dfs(int u,int fa){
	p[u].clear();f[u]=0;sz[u]=1;
	if(e[h[u]].v==fa){
		p[u][1]=1;
		return;
	}
	for(int i=h[u],v;i;i=e[i].p){
		v=e[i].v;
		if(v==fa)continue;
		dfs(v,u);sz[u]+=sz[v];cadd(f[u],f[v]+sz[v]);
	}
	for(int i=h[u],v;i;i=e[i].p){
		v=e[i].v;
		if(v==fa)continue;
		bool sgn=0;
		psum[sgn][u].clear();
		psum[sgn][u][0]=1;
		for(int j=h[u],v;j;j=e[j].p){
			v=e[j].v;
			if(v==fa||i==j)continue;
			sgn^=1;
			psum[sgn][u].clear();
			for(auto a:p[v]){
				for(auto b:psum[sgn^1][u])
					cadd(psum[sgn][u][b.first+a.first],a.second*b.second);
			}
		}
		for(auto a:p[v])
			for(auto b:psum[sgn][u]){
				cdel(f[u],sz[v]*a.second%MOD*b.second%MOD*a.first%MOD*power(a.first+b.first,MOD-2));
				cadd(p[u][a.first+1],a.second*b.second%MOD*a.first%MOD*power(a.first+b.first,MOD-2));
			}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;scanf("%d%d",&C,&T);
	while(T--){
		memset(h,0,sizeof h);ec=0;
		scanf("%d",&n);
		bool chkA=1;
		for(int i=1,u,v;i<n;++i){
			scanf("%d%d",&u,&v);
			adde(u,v);adde(v,u);
			if(v!=u+1)chkA=0;
		}
		if(chkA){
			puts("0");
			continue;
		}
		dfs(1,0);
		printf("%lld\n",f[1]);
	}
	return 0;
}
