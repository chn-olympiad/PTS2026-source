#include <iostream>
#include <cstdio>
#include <cstring>
#include <vector>
#include <cmath>
#include <algorithm>
#include <set>
#include <queue>
#define ll long long
using namespace std;
const int MAXN = 1e6 + 5;
const int INF = 1e9 + 5;
const double MOD = 998244353;

int n, m, A[MAXN], B[MAXN];
int C[MAXN], Ans[MAXN];
bool flag;
deque<int> Q;
int cnt = 0;

void Dfs(int pos, int len) {
	if(pos > len) {
		for(int i = 1; i <= n; i ++) Q.push_back(A[i]);
		for(int i = 1; i <= n - m; i ++) {
			if(C[i] == 1) {
				int x = Q.front(); Q.pop_front(); x ^= Q.front(); Q.pop_front();
				Q.push_back(x);
			}
			else {
				int x = Q.back(); Q.pop_back(); x ^= Q.back(); Q.pop_back();
				Q.push_front(x);
			}
		}
		int cnt = 0; bool bj = true;
		while(!Q.empty()) {
			int x = Q.front(); Q.pop_front();
			cnt ++;
			if(x != B[cnt]) bj = false;
		}
		if(bj) {
			for(int i = 1; i <= n - m; i ++) Ans[i] = C[i];
			flag = true;
		}
		return ;
	}
	for(int i = 1; i <= 2; i ++) C[pos] = i, Dfs(pos + 1, len);
	return ;
}

void Solve_1() {
	flag = false;
	Dfs(1, n - m);
	if(!flag) return cout << "No" << "\n", void();
	cout << "Yes" << "\n";
	for(int i = 1; i <= n - m; i ++) cout << Ans[i] << " ";
	cout << "\n"; return ; 
}

int Pre[MAXN], Sum[MAXN];
int Col[255];

int Check(int l, int r) {
	memset(Col, 0, sizeof(Col));
	for(int i = l; i <= r; i ++) Col[i] = 1;
	Q.clear();
	for(int i = 1; i <= n; i ++) Q.push_back(Col[i]);
	cnt = 0;
	while(true) {
		if(Q.size() == 2) {
			return Q.front();
		}
		int x = Q.front(); Q.pop_front();
		if(x == Q.front()) {
			Q.pop_front(); Q.push_back(x);
			Ans[++cnt] = 1;
			continue ;
		}
		Q.push_front(x);
		x = Q.back(); Q.pop_back();
		if(x == Q.back()) {
			Q.pop_back(); Q.push_front(x);
			Ans[++cnt] = 2;
			continue ;
		}
		return -1;
	}
}

void Solve_2() {
	Pre[0] = Sum[n + 1] = 0;
	for(int i = 1; i <= n; i ++) Pre[i] = Pre[i - 1] ^ A[i];
	for(int i = n; i; i --) Sum[i] = Sum[i + 1] ^ A[i];
	for(int len = 1; len < n; len ++) {
		for(int l = 1; l + len - 1 <= n; l ++) {
			int r = l + len - 1;
			int x = Pre[r] ^ Pre[l - 1];
			int y = Pre[l - 1] ^ Sum[r + 1];
			if(x == B[1] && y != B[2]) continue ;
			if(x == B[2] && y != B[1]) continue ;
			int ret = Check(l, r);
			if(ret == -1) continue ;
			else if(ret == 1 && x != B[1]) continue ;
			else if(ret == 0 && y != B[1]) continue ;
			cout << "Yes" << "\n";
			for(int i = 1; i <= cnt; i ++) cout << Ans[i] << " ";
			return cout << "\n", void();
		}
	}
	return cout << "No" << "\n", void();
}

int main() {
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	int id, T;
	cin >> id >> T;
	while(T --) {
		cin >> n >> m;
		for(int i = 1; i <= n; i ++) cin >> A[i];
		for(int i = 1; i <= m; i ++) cin >> B[i];
		if(id <= 2) Solve_1();
		else if(id == 3) {
			int x = 0;
			for(int i = 1; i <= n; i ++) x ^= A[i];
			if(x != B[1]) cout << "No" << "\n";
			else {
				cout << "Yes" << "\n";
				for(int i = 1; i <= n - m; i ++) cout << 1 << " ";
				cout << "\n";
			}
		}
		else if(id <= 6) {
			Solve_2();
		}
	}
	
	return 0;
	
}

