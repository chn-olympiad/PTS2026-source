#include <bits/stdc++.h>
using namespace std;
int n,m,a[300],b[300];
deque<int> q;
void solve1() {
	for(int st = 0;st < (1 << (n - m));st++) {
		q.clear();
		for(int i = 1;i <= n;i++)  q.push_back(a[i]);
		for(int i = 0;i < n - m;i++) {
			if(st & (1 << i)) {
				int tmp = q.front();
				q.pop_front();
				q.push_back(tmp ^ q.front());
				q.pop_front();
			}
			else {
				int tmp = q.back();
				q.pop_back();
				q.push_front(tmp ^ q.back());
				q.pop_back();
			}
		}
		bool flag = 1;
		for(int i = 1;i <= m;i++,q.pop_front()) {
			if(b[i] != q.front()) {
				flag = 0;
				break;
			}
		}
		if(flag) {
			cout << "Yes\n"; 
			for(int i = 0;i < n - m;i++) {
				if(st & (1 << i))  cout << "1 ";
				else  cout << "2 ";
			}
			cout << '\n';
			return;
		}
	}
	cout << "No\n";
}
void solve2() {
	int sum = 0;
	for(int i = 1;i <= n;i++)  sum ^= a[i];
	if(sum != b[1])  cout << "No\n";
	else {
		cout << "Yes\n";
		for(int i = 1;i <= n - 1;i++)  cout << "1 ";
		cout << '\n';
	}
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int IDX,T;  cin >> IDX >> T;
	while(T--) {
		cin >> n >> m;
		for(int i = 1;i <= n;i++)  cin >> a[i];
		for(int i = 1;i <= m;i++)  cin >> b[i];
		if(IDX >= 1 && IDX <= 2)  solve1();
		if(IDX == 3)  solve2();
	}
	return 0;
}
