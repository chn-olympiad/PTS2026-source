#include <bits/stdc++.h>

#define int long long 

#define PII pair<int, int>

#define mkp make_pair

using namespace std;

struct HashMAP {
	vector<int> mp[100004];//100003
	void insert(int num) {
		for (auto k : mp[num % 100003]) {
			if (k == num) return;
		}
		mp[num % 100003].push_back(num);
	}
	void erase(int num) {
		for (auto& k : mp[num % 100003]) {
			if (k == num) {
				k = 0;
				return;
			}
		}
	}
	bool chk(int num) {
		for (auto k : mp[num % 100003]) {
			if (k == num) return true;
		}		
		return false;
	}
	void clear() {
		for (int i = 0; i <= 100003; ++i) {
			mp[i].clear();
		}
	}
};

const int N = 210;
const int K = 3010;

int n, k;
string s;
int c;
string res;
int st;
int avg;
int maxlen;
HashMAP hsh1, hsh2;

PII hashSTR(string hsh) {
	int BAse1 = 131313;
	int BAse2 = 372814;
	int Mod1 = 998244353;
	int Mod2 = 1e9 + 7;
	int tmp1 = 0;
	for (auto k : hsh) {
		tmp1 = tmp1 * BAse1 + k - '0' + 1;
		tmp1 %= Mod1;
	} 	
	int tmp2 = 0;
	for (auto k : hsh) {
		tmp2 = tmp2 * BAse2 + k - '0' + 1;
		tmp2 %= Mod2;
	}
	return mkp(tmp1, tmp2);
} 

void instr(string hsh) {
	PII rdy = hashSTR(hsh);
	hsh1.insert(rdy.first);
	hsh2.insert(rdy.second);
}

bool exs(string hsh) {
	PII rdy = hashSTR(hsh);
	if (hsh1.chk(rdy.first) && hsh2.chk(rdy.second)) {
		return true;
	}
	return false;
}

bool check_less(string a, string b) {
	//检查a 和 b 的字典序
	int ll = min(a.length(), b.length());
	for (int i = 0; i < ll; ++i) {
		if (a[i] < b[i]) return true;
		if (a[i] > b[i]) return false;
	} 
	//前面相等，检查后面的长度
	if (a.length() == ll && b.length() == ll) {
		return false;
	}
	else if (a.length() != ll) {
		//a 后面还有
		return false; 
	} 
	else {
		//b后面还有
		return true; 
	}
}

bool check(string t) {
	//检查
	//0-based
	int flag = 0;
	for (int i = 0; i < t.length() - s.length() + 1; ++i) {
		//查询 [i, i + s.length() - 1] 这个范围内的东西
		string substr = "";
		for (int j = i; j <= i + s.length() - 1; ++j) substr += t[j];
		if (substr == s) {
			flag = true;
			break;
		}
		if (flag) break;
	}
	if (flag) ;
	else return false;
	int cnt = 0;
	int len = t.length();
	for (int l = 0; l < len; ++l) {
		if (cnt > k) return false;
		string substr = ""; 
		for (int r = l; r < len; ++r) {
			//检查字典序是否小于
			if (cnt > k) return false;
			substr += t[r];
			if (check_less(substr, s)) {
				cnt++;	
			}
		}
	} 
	if (cnt != k) return false;
	return true;
}

void bfs_with_orig(bool add_tm_chk) {
	//重构bfs 
	hsh1.clear();
	hsh2.clear();
	queue<string> q;
	q.push(s);
	while (!q.empty()) {
		string p = q.front();
		q.pop();
		//查看p
		if (exs(p) || p.length() > maxlen) continue;
		else {
			instr(p);
		}
//		cout << p << "\n";
		if (check(p)) {
			res = p;
			return;
		} 
		if (add_tm_chk && clock() - st > avg) {
			res = "Impossible";
			return;
		}
		//扩展
		string ext0 = "0";
		string ext1 = "1";
		q.push(ext0 + p);
		q.push(ext1 + p);
		q.push(p + ext0);
		q.push(p + ext1); 
	}
	if (res == "")
		res = "Impossible";
}

void solve() {
	if (c >= 1 && c <= 3) {
		maxlen = 15;	
		res = "";
		st = clock();
		bfs_with_orig(0);
		if (res == "") res = "Impossible";
		cout << res << "\n";
	}
	else {
		//剩下的
		maxlen = 1e5;
		res = "";
		st = clock();
		bfs_with_orig(1);
		if (res == "") res = "Impossible";
		cout << res << "\n";		 
	}
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int T;
	cin >> c >> T;
	avg = 2300 / T;
	while (T--) {
		int tmp_ln;
		cin >> tmp_ln >> k;
		cin >> s;
		solve();
	}
	return 0;
}
