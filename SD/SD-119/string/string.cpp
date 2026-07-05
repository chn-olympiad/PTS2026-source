#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 255 + 100;
int n, k; 

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios :: sync_with_stdio(false); cin.tie(0), cout .tie(0);
	int c, T; cin >> c >> T; 
	while(T--) {
		cin >> n >> k; 
		char a[maxn]; 
		for(int i = 1; i <= n; i++) {
			cin >> a[i]; 
		}
		int num = (n * (n+1) >> 1); 
		if(num == k) {
			for(int i = 1; i<=n; i++) {
				cout << a[i]; 
			} cout << '\n'; 
		} else if(num > k) {
			cout << "Impossible\n"; 
		} else {
			int now = 0, cnt = 0; 
			while(now < k) {
				int res = 0; 
				cnt++; 
				for(int i = 1; i<=n; i++) {
					res += n+cnt - i + 1; 
				}
				now = res; 
			}
			for(int i = 1; i<=n; i++) cout << a[i]; 
			for(int i = 1; i<cnt; i++) cout << 0; 
			cout << '\n'; 
		}
	}


	return 0;
}



