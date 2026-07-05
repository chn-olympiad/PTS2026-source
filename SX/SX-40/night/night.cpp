#include<bits/stdc++.h>

using namespace std;

int C;

void _main();

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int t; scanf("%d%d", &C, &t);
	while(t --) _main();
	return 0;
}

int n, m, f;
int a[520], b[520], sz[520];
deque<int> q;
vector<int> ans;

void check(){
	int bi = 1;
	for(auto x : q){
		if(b[bi] != x) { bi = -114514; break; }
		bi ++;
	}
	if(bi == -114514) return ;
	f = 1;
	puts("Yes");
	for(int i = 1; i <= n - m; i ++){
		printf("%d ", ans[i - 1]);
	}
	printf("\n");
}

void dfs(int p){
	if(p == n - m + 1) return check();
	if(f) return ;
	int x = q.front(); q.pop_front();
	int y = q.front(); q.pop_front();
	q.push_back(x ^ y);
	ans.push_back(1);
	dfs(p + 1);
	ans.pop_back();
	if(f) return ;
	q.pop_back(); q.push_front(y), q.push_front(x);
	x = q.back(); q.pop_back();
	y = q.back(); q.pop_back();
	q.push_front(x ^ y);
	ans.push_back(2);
	dfs(p + 1);
	ans.pop_back();
	q.pop_front(); q.push_back(y), q.push_back(x);
}

void _main(){
	f = 0;
	scanf("%d%d", &n, &m);
	q.clear();
	int kkk = 0;
	for(int i = 1; i <= n; i ++) scanf("%d", &a[i]), kkk ^= a[i], q.push_back(a[i]);
	for(int i = 1; i <= m; i ++) scanf("%d", &b[i]);
	if(C == 3){
		puts(kkk == b[1] ? "Yes\n" : "No"); return ;
	}
	dfs(1);
	if(!f) puts("No");
	return ;
}