#include<bits/stdc++.h>
//#undef STDIO
const int N = 260;
int c, t, n, m, a[N], b[N];
namespace bf{
	int c[N], ans[N];
	bool flg;
	bool check(){
		std::deque<int> q;
		for(int i = 1; i <= n; i++){
			q.emplace_back(a[i]);
		}
		for(int i = 1; i <= n - m; i++){
			if(c[i] == 1){
				int p1 = q.front(); q.pop_front();
				int p2 = q.front(); q.pop_front();
				q.emplace_back(p1 ^ p2);
			}else{
				int p1 = q.back(); q.pop_back();
				int p2 = q.back(); q.pop_back();
				q.emplace_front(p1 ^ p2);
			}
		}
		for(int i = 1; i <= m; i++){
			if(q.front() != b[i]) return false;
			q.pop_front();
		}
		return true;
	}
	void dfs(int i){
		if(flg) return;
		if(i > n - m){
			if(check()){
				for(int i = 1; i <= n - m; i++){
					ans[i] = c[i];
				}
				flg = true;
			}
			return;
		}
		c[i] = 2;
		dfs(i + 1);
		c[i] = 1;
		dfs(i + 1);
	}
	void solve(){
		flg = false;
		dfs(1);
		if(flg){
			puts("Yes");
			for(int i = 1; i <= n - m; i++){
				printf("%d ", ans[i]);
			}
			puts("");
		}else puts("No");
	}
}
namespace sub1{
	void solve(){
		int val = 0;
		for(int i = 1; i <= n; i++){
			val ^= a[i];
		}
		if(val != b[1]){
			puts("No");
		}else{
			puts("Yes");
			for(int i = 1; i <= n - m; i++){
				printf("1 ");
			}
			puts("");
		}
	}
}
int main(){
#ifndef STDIO
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
#endif
	scanf("%d%d", &c, &t);
	while(t--){
		scanf("%d%d", &n, &m);
		for(int i = 1; i <= n; i++){
			scanf("%d", &a[i]);
		}
		for(int i = 1; i <= m; i++){
			scanf("%d", &b[i]);
		}
		if(m == 1) sub1::solve();
		else bf::solve();
	}
	fflush(stdout);
	fclose(stdin);
	fclose(stdout);
	return 0;
}