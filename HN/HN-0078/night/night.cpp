#include<bits/stdc++.h>
using namespace std; 
#define fer(i, a, b, args...) for(int i = (a), ##args; i <= (b); i++)
#define fel(i, a, b, args...) for(int i = (a), ##args; i >= (b); i--)
#define fcr(i, a, b, args...) for(int i = (a), ##args; i < (b); i++)
#define fcl(i, a, b, args...) for(int i = int(a) - 1, ##args; i >= (b); i--)
template <typename T> void chmax(T &x, T y) { if(y > x) x = y; }
template <typename T> void chmin(T &x, T y) { if(y < x) x = y; }
using LL = long long;
constexpr int N = 250 + 10; 
#define fi first
#define se second
#define epbk push_back
int n, m; 
int a[N], b[N]; 
namespace SUBTASK1 {
	int t[1010]; 
	int head, tail; 
	void work() {
		fcr(x, 0, 1 << (n - m)) {
			head = 500; tail = head + n - 1; 
			fer(i, 1, n) t[head + i - 1] = a[i]; 
			fcr(i, 0, n - m) {
				if(!((x >> i) & 1)) {
					t[++tail] = t[head] ^ t[head + 1]; 
					head += 2; 
				} else {
					t[--head] = t[tail] ^ t[tail - 1]; 
					tail -= 2; 
				}
			}
			bool flag = 1; 
			fer(i, head, tail) {
				if(t[i] != b[i - head + 1]) {
					flag = 0; 
					break; 
				}
			}
			if(flag) {
				cout << "Yes" << endl; 
				fcr(i, 0, n - m) cout << ((x >> i) & 1) + 1 << ' '; 
				cout << endl; 
				return; 
			}
		}
		cout << "No" << endl; 
	}
}
namespace SUBTASK3 {
	void work() {
		int sum = 0; 
		fer(i, 1, n) sum ^= a[i]; 
		if(sum != b[1]) {
			cout << "No" << endl; 
		} else {
			cout << "Yes" << endl; 
			fcr(i, 0, n - m) cout << 1 << ' '; 
			cout << endl; 
		}
	}
}
// namespace SUBTASKB {
// 	int f[N][N]; //序列 a 的第 ℹ 项，匹配到了序列 b 的第 j 项
// 	void putans(int n, int m) {
// 		if(!f[n][m]) return; 
// 		cout << 2 << ' ' << 2 << ' '; 
// 		// fer(i, 1, f[n][m] / 2) cout << 2 << ' '; 

// 		putans(n - f[n][m], m - 1); 


// 	}
// 	void work() {
// 		int sum = 0; 
// 		fer(i, 1, n) sum ^= a[i]; 
// 		fer(i, 1, m) sum ^= b[i]; 
// 		if(sum != 0) {
// 			cout << "No" << endl; 
// 			return; 
// 		}
// 		fer(i, 0, n) {
// 			fer(j, 0, m) {
// 				f[i][j] = -1; 
// 			}
// 		}
// 		fer(i, 1, n) a[i] ^= a[i - 1]; 
// 		f[3][3] = 0; 
// 		fer(i, 4, n) {
// 			f[i][i] = 0; 
// 			fer(j, 4, i) {
// 				if((a[j] ^ a[j - 1]) != b[j]) {
// 					f[i][i] = -1; 
// 				}
// 			}
// 			fcr(j, 4, i) {
// 				for(int k = 4; k <= i; k += 4) {
// 					if((a[i] ^ a[i - k]) != b[j]) continue; 
// 					if(f[i - k][j - 1] != -1) {
// 						f[i][j] = k; 
// 						break; 
// 					}
// 				}
// 			}
// 		}
// 		if(f[n][m] == -1) {
// 			cout << "No" << endl; 
// 			return; 
// 		}
// 		cout << "Yes" << endl; 
// 		putans(n, m); 
// 		cout << endl; 
// 	}
// }
signed main() {
	// freopen("night2.in", "r", stdin); 
	freopen("night.in", "r", stdin); 
	freopen("night.out", "w", stdout); 
	ios::sync_with_stdio(0); 
	cin.tie(0); cout.tie(0); 
	int taskid, T; 
	cin >> taskid >> T; 
	while(T--) {
		cin >> n >> m; 
		fer(i, 1, n) cin >> a[i]; 
		fer(i, 1, m) cin >> b[i]; 
		if(taskid <= 2) {
			SUBTASK1::work(); 
		} else if(taskid == 3) {
			SUBTASK3::work(); 
		} 
		// else if(taskid <= 11 && taskid >= 7) {
		// 	SUBTASKB::work(); 
		// }
	}
	return 0; 
}