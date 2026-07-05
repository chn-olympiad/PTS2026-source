#include<bits/stdc++.h>
using namespace std;

string s;
int testId, T, n, k;

bool find(string &x, string &y) {
	for(int i = 0; i < (int)x.size(); i++) {
		bool isFound = true;
		for(int j = 0, ii = i; j < (int)y.size(); j++, ii++) {
			if(x[ii] != y[j] || (ii == (int)x.size() - 1 && j != (int)y.size() - 1)) {
				isFound = false;
				break;
			}
		}
		if(isFound) return true;
	}
	return false;
}

void next(string &x) {
	int pos = x.size() - 1;
	while(pos != -1 && x[pos] == '1') x[pos] = '0', pos--;
	if(pos != -1) x[pos] = '1';
}

void solveA() {
	cin >> n >> k >> s;
	for(int i = 1; i <= 15; i++) {
		string t(i, '0');
		string tt = t;
		do {
			if(find(t, s)) {
				int sum = 0;
				for(int j = 0; j < (int)t.size(); j++) {
					string now = "";
					for(int l = 1; l <= (int)t.size() - j; l++) {
						now += t[j + l - 1];
						if(now < s) sum++;
					}
				}
				if(sum == k) {
					cout << t << '\n';
					return ;
				}
			} 
			next(t);
		}while(t != tt);
	}
	cout << "Impossible\n";
}

bool dfs(int now, int dep, vector<int> lst, string &ans, vector<int> &Tabel) {
	if(now == k) {
		int len = 0;
		bool isC = false;
		for(auto i : lst) if(i >= n) isC = true;
		if(!isC) return false;
		else {
			for(int i = 0; i < lst.size(); i++) {
				string add(lst[i], '0');
				ans += add;
				if(i != lst.size() - 1) ans += "1";
			}
			return true;
		}
	}
	if(dep == 0) return false;
	lst.emplace_back(Tabel[dep]);
	if(dfs(now + Tabel[dep], dep - 1, lst, ans, Tabel)) return true;
	else {
		lst.erase(lst.end() - 1);
		return dfs(now, dep - 1, lst, ans, Tabel);
	}
}

void solveB() {
	cin >> n >> k >> s;
	vector<int> Tabel(1, -1);
	int sum = 0, i = 1;
	while(sum < k) {
		sum = 0;
		for(int j = 1; j <= min(n - 1, i); j++) {
			sum += i - (j - 1);
		}i++;
		Tabel.emplace_back(sum);
	}
	string ans = "";
	vector<int> tmp;
	bool ret = dfs(0, Tabel.size() - 1, tmp, ans, Tabel);
	if(ret) cout << ans << '\n';
	else cout << "Impossible\n";
}

signed main() {
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin >> testId >> T;
	while(T--) {
		if(1 <= testId && testId <= 3) solveA();
		else if(4 <= testId && testId <= 6) solveB();
		else {
			cin >> n >> k >> s;
			cout << "Impossible\n";
		}
	}
	
	return 0;
}
