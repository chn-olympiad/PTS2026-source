#include <iostream>
#include <fstream>
#include <vector>
#include <deque>

using namespace std;

ifstream fin("right.in");
ofstream fout("right.out");

const int kN = 251;

int C, T, n, m, fl, a[kN], b[kN];
vector<int> vec, ans;
deque<int> dq;

void Dfs() {
	if (fl)
		return;
	if (dq.size() == m) {
		fl = 1;
		for (int i = 1; i <= m; i++)
			fl &= dq[i - 1] == b[i];
		if (fl)
			ans = vec;
		return;
	}
	vec.push_back(1);
	int a, b;
	a = dq.front(), dq.pop_front();
	b = dq.front(), dq.pop_front();
	dq.push_back(a ^ b);
	Dfs();
	vec.pop_back(), vec.push_back(2);
	dq.pop_back(), dq.push_front(b), dq.push_front(a);
	a = dq.back(), dq.pop_back();
	b = dq.back(), dq.pop_back();
	dq.push_front(a ^ b);
	Dfs();
	vec.pop_back(), dq.pop_front(), dq.push_back(b), dq.push_back(a);
}

int main() {
	fin.tie(0)->sync_with_stdio(0);
	fin >> C >> T;
	while (T--) {
		fin >> n >> m, dq.clear(), fl = 0;
		for (int i = 1; i <= n; i++)
			fin >> a[i], dq.push_back(a[i]);
		for (int i = 1; i <= m; i++)
			fin >> b[i];
		if (n - m <= 20) {
			vec.clear();
			Dfs();
			if (fl) {
				fout << "Yes\n";
				for (int i : ans)
					fout << i << ' ';
				fout << '\n';
			} else
				fout << "No\n";
		} else if (m == 1) {
			int t = 0;
			for (int i = 1; i <= n; i++)
				t ^= a[i];
			if (t != b[1]) {
				fout << "No\n";
				continue;
			}
			fout << "Yes\n";
			for (int i = 1; i <= n - 1; i++)
				fout << "1 ";
			fout << '\n';
		} else {
			int t = 0, _t = 0;
			for (int i = 1; i <= n; i++)
				t ^= a[i];
			for (int i = 1; i <= m; i++)
				_t ^= b[i];
			if (t != _t)
				fout << "No\n";
			else
				fout << "Yes\n";
		}
	}
	return 0;
}