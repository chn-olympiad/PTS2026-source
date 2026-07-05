#include <fstream>
#include <iostream>
#include <vector>
#include <deque>
#include <map>

using namespace std;

ifstream fin("string.in");
ofstream fout("string.out");

const int kN = 201;

map<string, int> mp;
int C, T, n, k;
deque<char> dq;
string s, ans;
char ch;

void Dfs() {
	string c = "";
	for (auto i : dq)
		c.push_back(i);
	if (mp[c])
		return;
	mp[c] = 1;
	if (dq.size() > 15)
		return;
	int res = 0;
	for (int l = 0; l < dq.size(); l++) {
		string f = "";
		for (int r = l; r < dq.size(); r++) {
			f += dq[r];
			if (f < s)
				res++;
		}
	}
	if (res == k && (ans.size() > dq.size() || ans.empty())) {
		ans = "";
		for (auto i : dq)
			ans += i;
		return;
	}
	dq.push_back('1');
	Dfs();
	dq.pop_back(), dq.push_back('0');
	Dfs();
	dq.pop_back(), dq.push_front('1');
	Dfs();
	dq.pop_front(), dq.push_front('0');
	Dfs();
	dq.pop_front();
}

int main() {
	fin.tie(0)->sync_with_stdio(0);
	fin >> C >> T;
	while (T--) {
		fin >> n >> k;
		dq.clear(), mp.clear(), s = ans = "";
		for (int i = 1; i <= n; i++)
			fin >> ch, dq.push_back(ch), s += ch;
		if (C <= 3) {
			Dfs();
			if (ans.empty())
				fout << "Impossible\n";
			else
				fout << ans << '\n';
		} else {
			fout << "Impossible\n";
		}
	}
	return 0;
}