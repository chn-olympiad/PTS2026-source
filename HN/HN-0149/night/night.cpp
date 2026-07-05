#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 257;
int c, t, n, m, a[N], b[N];
deque<int> dq;
vector<int> v;
bool flag;

void dfs(int x){
	if(flag) return;
	if(x == m){
		deque<int> o = dq;
		for(int i = 1; i <= m; i++){
			if(o.front() != b[i]) return;
			o.pop_front();
		}
		flag = 1;
		cout << "Yes\n";
		for(int i : v) cout << i << ' ';
		cout << '\n';
		return;
	}
	int A = dq.front();
	dq.pop_front();
	int B = dq.front();
	dq.pop_front();
	dq.push_back(A ^ B);
	v.push_back(1);
	dfs(x - 1);
	//
	v.pop_back();
	dq.pop_back();
	dq.push_front(B);
	dq.push_front(A);
	//
	A = dq.back();
	dq.pop_back();
	B = dq.back();
	dq.pop_back();
	dq.push_front(A ^ B);
	v.push_back(2);
	dfs(x - 1); 
	//
	v.pop_back();
	dq.pop_front();
	dq.push_back(B);
	dq.push_back(A);
}

void S(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
	if(m == 1){
		int sum = 0;
		for(int i = 1; i <= n; i++) sum ^= a[i];
		if(sum == b[1]){
			cout << "Yes\n";
			for(int i = 1; i < n; i++) cout << "1 ";
			cout << '\n';
		}else cout << "No\n";
	}else{
		dq.clear();
		for(int i = 1; i <= n; i++) dq.push_back(a[i]);
		flag = 0; dfs(n);
		if(!flag) cout << "No\n";
	}
}

signed main(){
	ios::sync_with_stdio(0), cin.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while(t--) S();
	return 0;
}
