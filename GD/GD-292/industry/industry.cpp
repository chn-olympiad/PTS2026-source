#include <bits/stdc++.h>
int c;
namespace cjdst{
	const int N = 100000;
	std::vector <int> v[N + 5];
	int father[N + 5][21], dep[N + 5];
	void dfs(int cur, int fa){
		father[cur][0] = fa;
		dep[cur] = dep[fa] + 1;
		for(int i = 1; i <= 20; i++){
			father[cur][i] = father[father[cur][i - 1]][i - 1];
		}
		for(int i:v[cur]){
			if(i == fa) continue;
			dfs(i, cur);
		}
	}
	struct node{
		int s, t, x, y, r, id;
	}q[N + 5];
	int ans[N + 5];
	int n, m;
	int get_len(int x, int y){
		if(x == y) return 1;
		if(dep[x] < dep[y]) std::swap(x, y);
		int ans = 0;
		for(int i = 20; i >= 0; i--){
			if(dep[x] - (1 << i) >= dep[y]) x = father[x][i], ans += (1 << i);
		}
		if(x == y) return ans + 1;
		for(int i = 20; i >= 0; i--){
			if(father[x][i] != father[y][i]){
				x = father[x][i], y = father[y][i];
				ans += (1 << (i + 1));
			}
		}
		return ans + 3;
	}
	void solve_2(){
		dfs(1, 1);
		for(int i = 1; i <= m; i++){
			if(q[i].x == 0 && q[i].y == 0){
				std::cout << (q[i].s == q[i].t) << '\n';
			}else if(q[i].x == 1 && q[i].y == 1){
				std::cout << get_len(q[i].s, q[i].t) << '\n';
			}else std::cout << "1\n";
		}
	}
	std::vector <int> subt[N * 2 + 5];
	bool cmp(int x, int y){
		// std::cerr << x << ' ' << y << '\n';
		for(int i = 0; i < int(subt[x].size()); i++){
			if(i >= int(subt[y].size())) break;
			if(cmp(subt[x][i], subt[y][i])) return 1;
			if(cmp(subt[y][i], subt[x][i])) return 0;
		}
		return (subt[x].size() > subt[y].size());
	}
	void dfs2(int cur, int fa){
		for(int i:v[cur]){
			if(i == fa) continue;
			dfs2(i, cur);
			subt[cur].push_back(i);
			subt[i + N].push_back(cur + N);
		}
		std::sort(subt[cur].begin(), subt[cur].end(), cmp);
	}
	void solve_34(){
		// 期望高度 O(sqrt n)，应该能过 
		dfs2(1, 0);
		for(int i = 1; i <= m; i++){
			if(q[i].s == q[i].t){
				std::cout << "1\n";
				continue;
			}
			else if(!subt[q[i].s].size()){
				if(q[i].t + N == subt[q[i].s + N][0]) std::cout << "1\n";
				else std::cout << "0\n";
			}else if(!subt[q[i].s + N].size()){
				if(q[i].t == subt[q[i].s][0]) std::cout << "1\n";
				else std::cout << "0\n";
			}else{
				if((q[i].t == subt[q[i].s][0] && !cmp(subt[q[i].s + N][0], q[i].t)) || (q[i].t == subt[q[i].s + N][0] - N && !cmp(subt[q[i].s][0], q[i].t + N))) std::cout << "1\n";
				else std::cout << "0\n";
			}
		}
	}
	void solve_56(){
		for(int i = 1; i <= m; i++){
			for(int j = 1; j <= n; j++){
				subt[j].clear();
			}
			dfs2(q[i].s, 0);
			int ans = 1;
			for(int j = 1; j <= n; j++){
				if(cmp(j, q[i].t)) ans++;
			}
			if(ans <= q[i].r) std::cout << "1\n";
			else std::cout << "0\n";
		}
	}
	void solve(){
		// 0+0+20+100+0+12=132 
		std::cin >> n;
		for(int i = 1; i < n; i++){
			int x, y;
			std::cin >> x >> y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		std::cin >> m;
		for(int i = 1; i <= m; i++){
			std::cin >> q[i].s >> q[i].t >> q[i].x >> q[i].y >> q[i].r;
			q[i].id = i;
		}
		if(c == 2) solve_2();
		else if(3 <= c && c <= 4) solve_34();
		else if(5 <= c && c <= 6) solve_56(); 
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cin >> c;
	cjdst::solve();
} 
