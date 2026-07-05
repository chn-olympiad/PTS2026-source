#include <bits/stdc++.h>
using namespace std;
int c, T, n, m, a[505], b[505], f[100005];
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		cin >> n >> m;
		int xr = 0;
		for(int i = 1; i <= n; i++) cin >> a[i], xr ^= a[i];
		for(int i = 1; i <= m; i++) cin >> b[i], xr ^= b[i];
		if(xr){ cout << "No\n"; continue;}
		if(m == 1){
			cout << "Yes\n";
			for(int i = 1; i <= n - 1; i++) cout << "1 "; cout << '\n';
			continue;
		}
		if(n <= 16){
			for(int i = 0; i < (1 << n - m); i++){
				vector <int> d;
				for(int j = 1; j <= n; j++) d.push_back(a[j]);
				for(int j = 0; j < n - m; j++)
					if(i >> j & 1){
						int t = d[0] ^ d[1]; vector <int> c;
						for(int j = 2; j < d.size(); j++) c.push_back(d[j]); c.push_back(t);
						d = c;
					} else{
						int t = d[d.size() - 2] ^ d.back(); vector <int> c = {t};
						for(int j = 0; j + 2 < d.size(); j++) c.push_back(d[j]);
						d = c;
					}
				int fl = 1;
				for(int j = 0; j < m; j++) fl &= d[j] == b[j + 1];
				if(fl){
					cout << "Yes\n", xr = 1;
					for(int j = 0; j < n - m; j++) cout << (i >> j & 1? 1: 2) << ' ';
					cout << '\n';
					break;
				}
			}
			if(!xr) cout << "No\n";
			continue;
		}
		if(m == 2){
			int ans = 0;
			for(int i = 3; i <= n; i += 3){
				int s = 0;
				for(int j = i; j; j--){
					s ^= a[j];
					if(j % 3 != 1 && s == b[1]) ans = 1;
				}
				s = 0;
				if(i == n){
					for(int j = i; j; j--){
						s ^= a[j]; int t = s;
						if(j % 3 != 1){
							for(int k = 0; k < j - 1; k++){
								t ^= a[k];
								if(k % 3 == 0 && t == b[1]) ans = 1;
							}
						}
					}
				}
			}
			if(ans){
				cout << "Yes\n";
				for(int i = 1; i <= n - 1; i++) cout << "1 "; cout << '\n';
			} else cout << "No\n";
			continue;
		}
	}
	return 0;
}
