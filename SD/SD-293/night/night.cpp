#include <iostream>
#include <deque>
using namespace std;
const int MAXN = 310;
int C, T;
int n, m, arr2[MAXN];
int flag = 0, res[MAXN];
deque<int> arr1;
bool check() {
	deque<int> tmp = arr1;
	for(int i = 1; i <= m; i++, tmp.pop_front())
		if(tmp.front() != arr2[i]) return false;
	return true;
}
void dfs(int id) {
	if(arr1.size() == m) {
		if(check())
			flag = 1;	
		return;
	}
	res[id] = 1;
	int k1_ = arr1.front(); arr1.pop_front();
	int k2_ = arr1.front(); arr1.pop_front();
	arr1.push_back(k1_ ^ k2_);
	dfs(id + 1);
	if(flag) return;
	arr1.pop_back(), arr1.push_front(k2_), arr1.push_front(k1_);
	
	res[id] = 2;
	k1_ = arr1.back(); arr1.pop_back();
	k2_ = arr1.back(); arr1.pop_back();
	arr1.push_front(k1_ ^ k2_);
	dfs(id + 1);
	if(flag) return;
	arr1.pop_front(), arr1.push_back(k2_), arr1.push_back(k1_);
}
void ReadIn_() {
	cin >> n >> m;
	arr1.clear(), flag = 0;
	for(int i = 1; i <= n; i++) {
		int t_;
		cin >> t_;
		arr1.push_back(t_);	
	}
	for(int i = 1; i <= m; i++) cin >> arr2[i];
}
void solve1() {
	dfs(0);
	if(flag) {
		cout << "Yes" << endl;
		for(int i = 0; i < n - m; i++)
			cout << res[i] << " ";
		cout << endl; 
	}
	else cout << "No" << endl;
}
void solve2() {
	int res = 0;
	while(!arr1.empty()) res ^= arr1.back(), arr1.pop_back();
	if(res != arr2[1]) cout << "No" << endl;
	else {
		cout << "Yes" << endl;
		for(int i = 0; i < n - m; i++) cout << "1 ";
		cout << endl;
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> T;
	while(T--) {
		ReadIn_();
		if(C == 0 || C == 1 || C == 2) solve1();
		if(C == 3) solve2();
	}
	return 0;
}
