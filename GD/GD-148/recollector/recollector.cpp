#include<bits/stdc++.h>
#define N 5010
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define INF 0x3f3f3f3f
#define lowbit(x) (x&-x)
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
ll inv[N],fac[N],ifac[N];
bool M1;
const ll mod = 998244353;
ll qpow(ll base,ll e){
	ll res = 1;
	while(e){
		if(e&1)res = res * base % mod;
		base = base * base % mod;
		e >>= 1;
	}return res;
}
namespace graph{int head[N],nxt[N<<1],to[N<<1],cnt_edge;
	void connect(int x,int y){++cnt_edge;nxt[cnt_edge] = head[x],to[cnt_edge] = y,head[x] = cnt_edge;}	
}using namespace graph;
using namespace std;
int _,T,n;
struct pot{vector<int> g;int lg;}g[N];// 储存我的重长度之和是 x 时候的概率 
void merge(pot &now,pot n1,pot n2){// 暴力合并 
	now.lg = n1.lg + n2.lg;now.g.resize(now.lg+1);
	for(int i = 1;i <= now.lg;++i)now.g[i] = 0;
	for(int i = 1;i <= n1.lg;++i){
		for(int j = 1;j <= n2.lg;++j){
			now.g[i+j] = (now.g[i+j] + 1ll * n1.g[i] * n2.g[j]) % mod;
		}
	}
}
int sze[N],maxdep[N];
//ll s[N],sv[N];// 期望 
ll fin_ans;// 最终输出的答案 
int ts[N],lts;
namespace segment_tree{
	struct node{int lq,rq,ls,rs;pot gap;}tree[(N<<1) + 510];int lqn = 0;
	void build(int x,int lq,int rq){
		node &now = tree[x];
		now.lq = lq,now.rq = rq;
		if(now.lq == now.rq){now.gap = g[ts[lq]];return ;}
		int mid = lq + (rq - lq >> 1);now.ls = ++lqn,now.rs = ++lqn;
		build(now.ls,lq,mid),build(now.rs,mid+1,rq);
		merge(now.gap,tree[now.ls].gap,tree[now.rs].gap); 
	}
	pot query(int x,int lq,int rq){
		
		node &now = tree[x];
//		printf("query x = %d lq = %d rq = %d [%d,%d]\n",x,lq,rq,now.lq,now.rq);
		if(lq <= now.lq && now.rq <= rq)return now.gap;
		if(rq <= tree[now.ls].rq)return query(now.ls,lq,rq);
		if(lq >= tree[now.rs].lq)return query(now.rs,lq,rq);
		pot ans;
		merge(ans,query(now.ls,lq,rq),query(now.rs,lq,rq));
		return ans;
	}
}using namespace segment_tree;

void dfs(int x,int dad){sze[x] = 1;maxdep[x] = 1;int dag = 0;
	for(int edg = head[x];edg;edg = nxt[edg]){
		int v = to[edg];if(v == dad)continue;
		dfs(v,x);sze[x] += sze[v],maxdep[x] = max(maxdep[x],maxdep[v] + 1);
		++dag;
	}
	if(!dag){
		g[x].lg = 1;g[x].g.resize(2);
		g[x].g[1] = 1;return ;
	}else if(dag == 1){int son = 0;
		for(int edg = head[x];edg;edg = nxt[edg]){int v = to[edg];if(v == dad)continue;son = v;}
		g[x].lg = g[son].lg + 1;g[x].g.resize(g[x].lg+1);
		for(int i = 1;i <= g[son].lg;++i)g[x].g[i+1] = g[son].g[i];
		return ;
	}
	
	fin_ans = (fin_ans + sze[x] - 1) % mod;
	lts = 0;
	for(int edg = head[x];edg;edg = nxt[edg]){
		int v = to[edg];if(v == dad)continue;
		ts[++lts] = v;
	}
	lqn = 1;build(1,1,lts);
	g[x].lg = maxdep[x] + 1;g[x].g.resize(g[x].lg + 1);
	for(int i = 1;i <= g[x].lg;++i)g[x].g[i] = 0;
	for(int i = 1;i <= lts;++i){int now = ts[i];
		pot ans;
//		printf("q now = %d\n",now);
		if(i == 1)ans = query(1,2,lts);
		else if(i == lts)ans = query(1,1,lts-1);
		else merge(ans,query(1,1,i-1),query(1,i+1,lts));
		// 枚举自己的当前
//		ll pos = 0;// 枚举 now 抢到的可能性 
		for(int p = 1;p <= maxdep[now];++p){
			for(int h = 1;h <= ans.lg;++h){
				ll wow = g[now].g[p] * 1ll * ans.g[h] % mod * p % mod *inv[p + h] % mod;
//				printf("now = %d p = %d h = %d wow = %llld\n",now,p,h);
				g[x].g[p+1] = (g[x].g[p+1] + wow) % mod;
				fin_ans = (fin_ans - sze[now] * wow % mod + mod) % mod;
			}
		}
	}
}
bool M2;
int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	// 预处理逆元 
	fac[0] = 1;for(int i = 1;i < N;++i)fac[i] = fac[i-1] * i % mod;ifac[N-1] = qpow(fac[N-1],mod-2);
	for(int i = N-2;i >= 0;--i)ifac[i] = ifac[i+1] * (i+1) % mod; 
	for(int i = 1;i < N;++i)inv[i] = ifac[i] * fac[i-1] % mod;
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
//	cout << (&M2 - &M1) / 1048576;
	cin >> _ >> T;
	while(T--){cin >> n;fin_ans = 0;
		// 清空树
		for(int i = 1;i <= n;++i)head[i] = 0,g[i].g.clear();cnt_edge = 0;
		for(int i = 1;i < n;++i){int u,v;cin >> u >> v;connect(u,v),connect(v,u);}
		dfs(1,0);
		cout << fin_ans << '\n';
	}
	
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
