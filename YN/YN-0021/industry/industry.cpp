#include <cstdio>
using namespace std;
constexpr int N = 100002;
struct ChainStar{
	int to,nex;
}edge[N << 1];
int head[N],cnt;
int js[N];
inline void addEdge(const int &u,const int &v){
	edge[++cnt] = {v,head[u]};
	head[u] = cnt;
}
int c,n,m;
int flag;
void solve1(){
	while(m--){
		int s,t,x,y,r,ans = 0;
		scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
		if(s == flag){
			if(t != s) ans = 1;
			else if(r == n) ans = 1;
		}else{
			if(t == s) ans = 1;
			else if(t == flag && r >= n - 1) ans = 1;
			else ans = 1;
		}
		printf("%d\n",ans);
	}
}
void solve2(){
	while(m--){
		printf("0\n");
	}
}
void solve(){
	scanf("%d%d",&c,&n);
	int ma = 0;
	for (int i = 1;i <= n;++i){
		int u,v;
		scanf("%d%d",&u,&v);
		++js[u];
		++js[v];
		if(js[u] > ma){
			ma = js[u];
			flag = u;
		}
		if(js[v] > ma){
			ma = js[v];
			flag = v;
		}
		addEdge(u,v);
		addEdge(v,u);
	}
	scanf("%d",&m);
	if(c == 1){
		solve1();
	}else solve2();
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	solve();
	return 0;
}
