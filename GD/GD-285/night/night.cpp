#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>

using namespace std;
typedef long long ll;

const int N = 5e3 + 10, mod = 998244353;
int c, t, n, m, x; bool fg;
deque<int> a, b; vector<int> ans, ls;

void dfs(deque<int> q){
	if((int)q.size() == m){
		for(int i = 0; i < m; i++){
			if(b[i] != q[i]) return;
		}
		ans = ls; fg = 1;
		return;
	}
	ls.push_back(1);
	int x = q.front();
	q.pop_front();
	int y = q.front();
	q.pop_front();
	q.push_back(x^y);
	dfs(q);
	ls.pop_back();
	ls.push_back(2);
	if(fg) return;
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	x = q.back();
	q.pop_back();
	y = q.back();
	q.pop_back();
	q.push_front(x^y);
	dfs(q);
	ls.pop_back();
	if(fg) return;
	q.pop_front();
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while(t--){
		cin >> n >> m; fg = 0;
		for(int i = 1; i <= n; i++){
			cin >> x;
			a.push_back(x);
		}
		for(int i = 1; i <= m; i++){
			cin >> x;
			b.push_back(x);
		}
		dfs(a);
		if(fg){
			cout << "Yes\n";
			for(int i: ans) cout << i << ' ';
			cout << '\n';
		}
		else cout << "No\n";
		while(a.size()) a.pop_back();
		while(b.size()) b.pop_back();
		ans.clear(); ls.clear();
	}
	return 0;
}
