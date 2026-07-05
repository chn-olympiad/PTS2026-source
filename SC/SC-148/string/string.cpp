#include <bits/stdc++.h>
using namespace std;
const int N = 760;

int a[N], b[N];

namespace Sub1 {
	int n, k;
	void solve() {
		cin >> n >> k;
		for(int i = 0; i < n; i++) {
			char c; cin >> c;
			a[i] = c - '0';
		}
		for(int len = n; len <= 6; len++) {
			int U = (1 << len) - 1;
			for(int s = 0; s <= U; s++) {
				for(int i = 0; i < len; i++) {
					b[i] = (s >> i) & 1;
				}
			
				bool flag = 0;
				for(int i = 0; i < len - n + 1; i++) {
					bool op = 1;
					for(int j = i; j < i + n; j++) {
						if(b[j] != a[j - i]) {
							op = 0;
							break;
						}
					}
					flag = flag | op;
				}
				if(flag) {
					int sum = 0;
					for(int i = 0; i < len; i++) {
						bool op = 1;
						for(int j = i; j < len; j++) {
							if(!op) {
								sum++;
								continue;
							}
							if(b[j] > a[j - i]) {
								break;
							}
							if(op && (b[j] == a[j - i] && j - i == n - 1)) {
								break;
							}
							if(b[j] < a[j - i]) op = 0;
							sum++;
						}
						if(sum > k) break;
					}
					if(sum == k) {
						for(int i = 0; i < len; i++) {
							cout << b[i];
						}
						cout << "\n";
						return;
					}
				}
 			}
		}
		cout << "Impossible\n";
	}
}
namespace Sub2{
	int n, k, dp[2010], to[2010], c[2010];
	void solve() {
		cin >> n >> k;
		for(int i = 1; i <= n; i++) {
			char qwq; cin >> qwq;
			
		}
		
		memset(dp, 0, sizeof(dp));
		dp[0] = 1;
		for(int i = 1; i <= 410; i++) {
			int w = 0;
			for(int j = i; j >= max(0, i - n + 2); j--) w += j;
//			cout << w << "\n";
			if(w > k) break;
			c[w] = i;
			for(int j = w; j <= k; j++) {
				if(dp[j - w]) {
					dp[j] = 1;
					to[j] = w;
				}
			}
		}
		for(int i = n; i <= 410; i++) {
			int w = 0;
			for(int j = i; j >= max(0, i - n + 2); j--) w += j;
			if(k - w < 0) break;
			if(dp[k - w]) {
				for(int j = 1; j <= i; j++) {
					cout << 0;
				}
				k -= w;
				while(k) {
					cout << 1;
					for(int j = 1; j <= c[to[k]]; j++) cout << 0; 
					k -= to[k];
				} 
				cout << "\n";
				return;
			}
		}
		cout << "Impossible\n";
	}
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
	int c, T;
    cin >> c >> T;
    if(c >= 1 && c <= 3) {
        while(T--) Sub1::solve();
    }
    if(c >= 4 && c <= 6) {
        while(T--) Sub2::solve();
    }
    
    return 0;
}
/*
4 1
46 964
0000000000000000000000000000000000000000000000

*/