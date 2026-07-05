#include <iostream>
#include <cstring>
#include <queue>
using namespace std;
constexpr int N = 5001;
constexpr long long MOD = 998244353;
inline long long fmod(const long long &s,const long long &f){
	long long t = s / f;
	return t % MOD + (MOD * (s - t * f) + f - 1) / f;
}
//tree
struct ChainStar{int to,nex;}edge[N << 1];
int head[N],cnt;
inline void addEdge(const int &u,const int &v){
	edge[++cnt] = {v,head[u]};
	head[u] = cnt;
}
//decomposition
int fa[N],son[N],depth[N],len[N],tot[N];
int dfs1(int cur){
	int res = 1,ma = -1,dep = depth[cur] + 1;
	for (int i = head[cur];i;i = edge[i].nex){
		int to = edge[i].to;
		if(to == fa[cur]) continue;
		fa[to] = cur;
		depth[to] = dep;
		int tmp = dfs1(to);
		res += tmp;
		if(tmp > ma){
			son[cur] = to;
			ma = tmp;
		}
	}
	return res;
}
void dfs2(int cur){
	len[cur] = 1;
	if(!son[cur]) return;
	dfs2(son[cur]);
	len[cur] += len[son[cur]];
	int total = len[son[cur]];
	for (int i = head[cur];i;i = edge[i].nex){
		int to = edge[i].to;
		if(to == fa[cur] || to == son[cur]) continue;
		dfs2(to);
		//printf("query %d get %d, total = %d\n",to,len[to],total);
		total += len[to];
	}
	tot[cur] = total;
}
//Solve
long long dp_f[N],dp_s[N][N];
long long ans_s,ans_f;
void bfs(){
	memset(dp_s,0,sizeof(dp_s));
	memset(dp_f,0,sizeof(dp_f));
	dp_f[0] = 1;
	dp_s[1][0] = 1;
	queue<int> que;
	que.push(1);
	while(que.size()){
		int cur = que.front();
		que.pop();
		if(!son[cur]) continue;
		long long tmp = ans_f;
		int dep = depth[cur] + 1;
		dp_f[dep] = dp_f[depth[cur]] * tot[cur];
		ans_f = ans_f * dp_f[dep];
		ans_s = ans_s * dp_f[dep];
		for (int i = head[cur];i;i = edge[i].nex){
			int to = edge[i].to;
			if(to == fa[cur]) continue;
			dp_s[to][0] = dp_s[cur][0] * len[to];
			for (int j = 1;j <= dep;++j){
				dp_s[to][j] = (dp_s[cur][j] * len[to] + dp_s[cur][j - 1] * (tot[cur] - len[to]));
				//printf("dp_s[%d][%d] = %lld\n",to,j,dp_s[to][j]);
				ans_s = (ans_s + j * dp_s[to][j] * tmp);
				//printf("now %lld/%lld\n",ans_s,ans_f);
			}
			que.push(to);
		}
	}
}
void reset(){
	cnt = 0;
	ans_s = 0;
	ans_f = 1;
	memset(edge,0,sizeof(edge));
	memset(head,0,sizeof(head));
}
void solve(){
	reset();
	int n;
	cin >> n;
	for (int i = 1;i < n;++i){
		int u,v;
		cin >> u >> v;
		addEdge(u,v);
		addEdge(v,u);
	}
	dfs1(1);
	dfs2(1);
	bfs();
	//cout << ans_s << '/' << ans_f << '\n';
	cout << fmod(ans_s,ans_f) << '\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t;
	cin >> t >> t;
	while(t--) solve();
	return 0;
}
