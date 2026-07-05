

#include <cstdio>
#include <deque>
#include <iostream>
#include <vector>

using namespace std;

const int N = 255;

int c;
int t;
int n;
int m;
int a[N];
int b[N];
deque<int> nums;
bool flag;
vector<int> res;

bool dfs (int cc, deque<int> now) {
	if (cc > n - m) {
		for (int i = 0; i < m; i++) {
			if (now[i] != b[i]) {
				return false;
			}
		}
		flag = true;
		return true;
	}
	
	deque<int> l = now;
	deque<int> r = now;
	
	l.push_back(l[0] ^ l[1]);
	l.pop_front();
	l.pop_front();
	
	r.push_front(*r.rbegin() ^ *(r.rbegin() + 1));
	r.pop_back();
	r.pop_back();
	
	if (dfs (cc + 1, l)) {
		res.push_back(1);
		return true;
	}
	if (dfs (cc + 1, r)) {
		res.push_back(2);
		return true;
	}
	return false;
}

int main () {
	
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	
	cin >> c >> t;
	for (int index = 1; index <= t; index++) {
		cin >> n >> m;
		nums.clear();
		for (int i = 0; i < n; i++) {
			cin >> a[i];
			nums.push_back(a[i]);
		}
		for (int i = 0; i < m; i++) {
			cin >> b[i];
		}
		
		flag = false;
		res.clear();
		dfs (1, nums);
		
		if (flag) {
			cout << "Yes" << endl;
			for (int i = res.size() - 1; i >= 0; i--) {
				cout << res[i] << ' ';
			}
			cout << endl;
		}
		else {
			cout << "No" << endl;
		}
	}
	
	return 0;
}