#include <bits/stdc++.h>

bool MED;
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;
using uc = unsigned char;
using db = double;
using namespace std;

int n, m, a[56], b[56], c[56];
void Main() {
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i + n];
	for(int i = 1; i <= m; i++) cin >> b[i];
	if(n == m) {
		for(int i = 1; i <= n; i++) if(a[i + n] != b[i]) {cout << "No\n"; return ;}
		cout << "Yes\n\n";
	}
	for(int i = 0; i < (1 << (n - m)); i++) {
		for(int i = 1; i <= n; i++) c[i + n] = a[i + n];
		int l = n + 1, r = n + n;
		for(int j = 0; j < (n - m); j++) {
			if((1 << j) & i) {
				c[++r] = (c[l] ^ c[l + 1]);
				l += 2;
			} else {
				c[--l] = (c[r] ^ c[r - 1]);
				r -= 2;
			}
		}
		int fl = 1;
		for(int j = 1; j <= m; j++) {
			if(b[j] != c[j + l - 1]) fl = 0;
		}
		if(fl) {
			cout << "Yes\n";
			for(int j = 0; j < n - m; j++) {
				if((1 << j) & i) {
					cout << 1 << " ";
				} else cout << 2 << " ";
			}
			cout << "\n\n";
			return ;
		}
	}	
	cout << "No" << "\n";
}

bool MST;
int main() {
	freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
//	fprintf(stderr, "%.3lf MB\n", (&MED - &MST) / 1048576.0);
	int CC, TC; cin >> CC >> TC; while(TC--) Main();
	return 0;
}
//Win@2026SX_Day1#AK! 
