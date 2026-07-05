#include <iostream>
#include <deque>
#include <cstring>
#define int long long
#define endl '\n'
using namespace std;

const int N = 255;

int n, m, a[N], b[N], ans[N], op[N];
int sum1[N], sum2[N];
bool flag;

void dfs(int x, deque<int> a) {
	if(flag) return;
	if(x == n - m + 1) {
		deque<int> tmp = a;
		for(int i = 1; i <= m; i++) {
			if(b[i] != tmp.front()) return;
			tmp.pop_front();
		}
		flag = 1;
		for(int i = 1; i <= n; i++) ans[i] = op[i];
		return;
	}
	deque<int> tmp = a;
	int b = tmp.front();
	tmp.pop_front();
	int y = tmp.front();
	tmp.pop_front();
	int z = b ^ y;
	tmp.push_back(z);
	op[x] = 1;
	dfs(x + 1, tmp);
	tmp = a;
	b = tmp.back();
	tmp.pop_back();
	y = tmp.back();
	tmp.pop_back();
	z = b ^ y;
	tmp.push_front(z);
	op[x] = 2;
	dfs(x + 1, tmp);
}

void subtask12() {
	flag = 0;
	cin >> n >> m;
	deque<int> tmp;
	for(int i = 1; i <= n; i++) {
		cin >> a[i];
		tmp.push_back(a[i]);
	}
	for(int i = 1; i <= m; i++) cin >> b[i];
	dfs(1, tmp);
	if(flag) {
		cout << "Yes" << endl;
		for(int i = 1; i <= n - m; i++) cout << ans[i] << ' ';
		cout << endl; 
	}
	else cout << "No" << endl;
}

void subtask3() {
	cin >> n >> m;
	int res = 0;
	for(int i = 1; i <= n; i++) {
		cin >> a[i];
		res ^= a[i];
	}
	cin >> b[1];
	if(res == b[1]) {
		cout << "Yes" << endl;
		for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
		cout << endl;
	}
	else cout << "No" << endl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	if(c <= 2 || (17 <= c && c <= 19)) {
		while(t--) subtask12();
	}
	else if(c == 3) {
		subtask3();
	}
	else {
		while(t--) {
			cin >> n >> m;
			memset(ban1, 0, sizeof(ban1));
			memset(ban2, 0, sizeof(ban2));
			sum1[0] = sum2[n + 1] = 0;
			for(int i = 1; i <= n; i++) {
				cin >> a[i];
				sum1[i] = sum1[i - 1] ^ a[i];
	//			cout << sum1[i] << ' ';
			}
	//		cout << endl;
			for(int i = n; i >= 1; i--) {
				sum2[i] = sum2[i + 1] ^ a[i];
			}
	//		for(int i = 1; i <= n; i++) cout << sum2[i] << ' ';
	//		cout << endl;
			bool fla = 1;
			for(int i = 1; i <= m; i++) {
				cin >> b[i];
				bool flag = 0;
				for(int j = 1; j <= n; j++) {
					if(flag) break;
					for(int k = n; k >= j; k--) {
						if((sum1[j] ^ sum2[k]) == b[i]) {
							flag = 1;
	//						cout << j << ' ' << k << ' ' << b[i] << endl;
							break;
						}
					}
				}
				fla &= flag;
			}
			if(fla) {
				cout << "Yes" << endl;
				for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
				cout << endl;
			}
			else cout << "No" << endl;
		}
	}
	return 0;
}
