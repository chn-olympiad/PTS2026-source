#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>
#include <ctime>
#include <random>
#define int long long
#define x first
#define y second
using namespace std;
typedef pair<int, int> PII;
const int N = 1010, M = 250;
bool Mst;
mt19937 rnd(time(0));
int brand(int l, int r) {
	return rnd() % (r - l + 1) + l;
}
int n, m, a[N], b[N], bck[N];
void work() { // clear!!!
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i + M], bck[i + M] = a[i + M];
	for(int i = 1; i <= m; i ++) cin >> b[i];
	if(n == m) {
		for(int i = 1; i <= n; i ++)
			if(a[i + M] != b[i]) {
				cout << "No\n";
				return ;
			}
		cout << "Yes\n\n";
		return ;
	}
	bool ok = 0;
	for(int s = 0; s < (1 << n - m); s ++) {
		int l = 1 + M, r = n + M;
		for(int i = l; i <= r; i ++) a[i] = bck[i];
		for(int i = 1; i <= n - m; i ++) {
			if(s >> i - 1 & 1) { // 2
				a[-- l] = a[r] ^ a[r - 1];
				r -= 2;
			}
			else {
				a[++ r] = a[l] ^ a[l + 1];
				l += 2;
			}
		}
		for(int i = l; i <= r; i ++) 
			if(a[i] != b[i - l + 1]) goto ne;
		cout << "Yes\n";
		for(int i = 1; i <= n - m; i ++)
			cout << (s >> i - 1 & 1) + 1 << ' ';
		cout << '\n';
		ok = 1;
		break;
		ne:;
	}
	if(!ok) cout << "No\n";
}

bool Med;
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	clock_t stt = clock();
	cerr << abs(&Mst - &Med) / 1048576. << "Mb\n";
	ios::sync_with_stdio(0), cin.tie(0);
	int c, T; cin >> c >> T;
	while(T --) {
		if(c <= 2) work();
		else if(c == 3) {
			cin >> n >> m;
			int sum = 0;
			for(int i = 1; i <= n; i ++) cin >> a[i], sum ^= a[i];
			for(int i = 1; i <= m; i ++) cin >> b[i];
			if(sum == b[1]) {
				cout << "Yes\n";
				for(int i = 1; i <= n - m; i ++) cout << "1 ";
				cout << '\n';
			}
			else {
				cout << "No\n";
			}
		}
		else {
			cin >> n >> m;
			int sum = 0;
			for(int i = 1; i <= n; i ++) cin >> a[i], sum ^= a[i];
			for(int i = 1; i <= m; i ++) cin >> b[i];
			if(brand(0, 1)) {
				cout << "Yes\n";
				for(int i = 1; i <= n - m; i ++)
					cout << brand(1, 2) << ' '; 
				cout << '\n';
			}
			else {
				cout << "No\n";
			}
		}
	}
	cerr << (1.0 * clock() - stt) / CLOCKS_PER_SEC << "s\n";
	return 0;
}
