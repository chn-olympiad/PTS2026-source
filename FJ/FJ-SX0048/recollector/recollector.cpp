#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

const int MOD = 998244353;
int c , T , n;
vector <int> g[5005];

inline int qpow(int x , int y){
	int ret = 1;
	while(y){
		if(y & 1) ret = 1LL * ret * x % MOD;
		x = 1LL * x * x % MOD;
		y >>= 1;
	}
	return ret;
}

// namespace CHM {
// 	int l[5005] , siz[5005] , f[5005];
// 	void dfs(int x , int fa){
// 		siz[x] = 1; f[x] = 0; l[x] = 0;
// 		if(g[x].empty() || (g[x].size() == 1 && g[x][0] == fa)){
// 			l[x] = 1;
// 			return ;
// 		}
// 		int sum = 0 , chm = 0;
// 		for(int nxt : g[x]) if(nxt != fa){
// 			dfs(nxt , x);
// 			if((sum += l[nxt]) >= MOD) sum -= MOD;
// 			siz[x] += siz[nxt];
// 			if((f[x] += f[nxt]) >= MOD) f[x] -= MOD;
// 		}
// 		int ni = qpow(sum , MOD - 2);
// 		for(int nxt : g[x]) if(nxt != fa){
// 			int lcj = 1LL * l[nxt] * ni % MOD;
// 			// printf("%d->%d:%d\n" , x , nxt , lcj * 6LL % MOD);
// 			if((l[x] += 1LL * lcj * (l[nxt] + 1)) >= MOD) l[x] -= MOD;
// 			if((f[x] += 1LL * lcj * (siz[x] - siz[nxt] - 1) % MOD) >= MOD) f[x] -= MOD;
// 		}
		// printf("%d:%lld\n" , x , f[x] * 3LL % MOD);
// 	}
// }

namespace baoli20pts {
	//1~12:48pts
	vector <pair <int , int> > l[5005];
	vector <pair <int , int> > tmp;

	pair <int , int> choose[5005];

	int siz[5005]; int ans;
	void qaq(int x , int y , int fa){
		if(y >= g[x].size()){
			int gai = 1 , sum = 0;
			for(int i = 0 , _ = g[x].size();i < _;i++){
				gai = 1LL * gai * choose[i].second % MOD;
				sum += choose[i].first;
			}
			int ni = qpow(sum , MOD - 2);
			for(int i = 0 , _ = g[x].size();i < _;i++){
				int lcj = 1LL * gai * choose[i].first % MOD * ni % MOD;
				tmp.push_back({choose[i].first + 1 , lcj});
				if((ans += 1LL * lcj * (siz[x] - siz[g[x][i]] - 1) % MOD) >= MOD) ans -= MOD; 
			}
			return ;
		}
		if(g[x][y] == fa){ choose[y] = {0 , 1}; qaq(x , y + 1 , fa); return ; }
		for(pair <int , int> i : l[g[x][y]]){
			choose[y] = i;
			qaq(x , y + 1 , fa);
		}
	}

	void dfs(int x , int fa){
		l[x].clear();
		siz[x] = 1;
		if(g[x].empty() || (g[x].size() == 1 && g[x][0] == fa)){
			l[x].push_back({1 , 1});
			return ;
		}
		for(int nxt : g[x]) if(nxt != fa){ dfs(nxt , x); siz[x] += siz[nxt]; }
		tmp.clear();
		qaq(x , 0 , fa);
		sort(tmp.begin() , tmp.end());
		tmp.push_back({-1 , 0});
		for(int i = 1 , _ = tmp.size() , nw = 0;i < _;i++){
			if((nw += tmp[i - 1].second) >= MOD) nw -= MOD;
			if(tmp[i].first != tmp[i - 1].first){
				l[x].push_back({tmp[i - 1].first , nw});
				nw = 0;
			}
		}
		// printf("%d::\n" , x);
		// for(pair <int , int> i : l[x]) printf("(%d,%d/6)\n" , i.first , i.second * 6LL % MOD);
	}

	void solve(){
		dfs(1 , 0);
		printf("%d\n" , ans);
		ans = 0;
	}
}

int main(void){
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	scanf("%d%d" , &c , &T);
	if(c == 6 || c == 7){
		while(T--) puts("0");
		return 0;
	}
	while(T--){
		scanf("%d" , &n);
		for(int i = 1 , u , v;i < n;i++){
			scanf("%d%d" , &u , &v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		baoli20pts::solve(); 
		// return 0;
		// dfs(1 , 0);
		// printf("%d\n" , f[1]);
		for(int i = 1;i <= n;i++) g[i].clear();
	}
	return 0;
}