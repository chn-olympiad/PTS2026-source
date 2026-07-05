#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int M = 5000 + 10;
int n, k, len, c, T, f[M];
char s[M], t[M];
string ss;
bool ans = 0;
bool use[M];
vector < int > vec;

string get(int l, int r, char *b) {
	string m;
	for (int i = l; i <= r; i ++) 
		m += b[i];
	return m;
}

void dfs(int step) {
	if (step > len) {
		bool flag = 0;
		for (int i = 1; i + n - 1 <= len; i ++) {
			string w = get(i, i + n - 1, t);
			if (w == ss) flag = 1;
		}
		if (!flag) return ;
		int sum = 0;
		for (int i = 1; i <= len; i ++) {
			for (int j = i; j <= len; j ++) {
				string w = get(i, j, t);
				if (w < ss) sum ++;
			}
		}
		if (sum == k) {
			ans = 1;
			return ;
		}
		return ;
	}
	t[step] = '0'; dfs(step + 1);
	if (ans == 1) return ;
	t[step] = '1'; dfs(step + 1); 
}

void work() {
	memset(f, 0x3f, sizeof(f));
	for (int i = 1; i <= k; i ++) use[i] = 0;
	f[1] = 1; use[1] = 1;
	for (int i = 2; i <= n - 1; i ++) {
		int sum = i * (i + 1) / 2;
		if (sum > k) break ;
		f[sum] = i; use[sum] = 1;
	}
	int m = n * (n + 1) / 2; m --;
	if (k < m) {
		cout << "Impossible\n";
		return ;
	}
	f[m] = n;
	int now = m + n - 1, tim = n + 1;
	while (now <= k) {
		f[now] = tim; use[now] = 1;
		tim ++, now += n - 1;
	}
	for (int i = 2; i <= k; i ++) {
		for (int j = i - 1; j >= m; j --) 
			f[i] = min(f[i], f[j] + f[i - j] + 1);
	}
}

void output(int now) {
	int minn = 1e9, pos = 0;
	for (int i = now - 1; i + 1 >= n * (n + 1) / 2; i --) {
		if (f[i] + f[now - i] + 1 < minn) {
			pos = i;
			minn = f[i] + f[now - i] + 1;
		}
	}
	if (minn > f[now]) {
		vec.push_back(f[now]);
		return ;
	}
	if (use[pos]) vec.push_back(f[pos]);
	else output(pos);
	if (use[now - pos]) vec.push_back(f[now - pos]);
	else output(now - pos);
}

void solve() {
	cin >> n >> k; bool flag = 1; vec.clear();
	cin >> ss; ans = 0;
	for (int i = 1; i <= n; i ++) s[i] = ss[i - 1], flag &= (s[i] == '0');
	if (flag) {
		work();
		if (f[k] == 0x3f3f3f3f) return ;
		output(k); int tot = 0;
		sort(vec.begin(), vec.end(), greater < int > ());
		for (int i = 0; i < (int)vec.size(); i ++) {
			if (i != 0) cout << "1";
			for (int j = 1; j <= vec[i]; j ++) cout << "0";
			tot += vec[i];
		}
		cout << "\n";
	} else {
		for (len = n; len <= 15; len ++) {
			dfs(1);
			if (ans) {
				for (int i = 1; i <= len; i ++) cout << t[i];
				cout << "\n";
				return ;
			}
		}
		cout << "Impossible\n";		
	}
}

int main() {
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin >> c >> T;
	while (T --) solve();
	
	return 0;
}
