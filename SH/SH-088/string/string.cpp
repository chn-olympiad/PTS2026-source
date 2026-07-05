#include <bits/stdc++.h>
using namespace std;
#define int long long
int C, t, n, k;
string s;
int cnt = 0;
string solvea(){
	for (int len = s.size(); len <= 15; len++){
		for (int i = 0; i < (1 << len); i++){
			string c = "";
			for (int j = 0; j < len; j++){
				if (i >> j & 1){
					c = c + "1";
				}
				else{
					c = c + "0";
				}
			}
			int ans = -1e18;
			for (int l = 0; l < len; l++){
				bool f = 1;
				for (int w = l; w < l + n; w++){
					if (c[w] != s[w - l]){
						f = 0;
						break;
					}
				}
				if (f){
					ans = 0;
					break;
				}
			}
			if (ans != 0){
				continue;
			}
			for (int l = 0; l < len; l++){
				for (int r = l; r < len; r++){
					for (int w = l; w <= r; w++){
						if (w - l >= n){
							break;
						}
						if (c[w] < s[w - l]){
							ans++;
							break;
						}
						if (c[w] > s[w - l]){
							break;
						}
						if (w == r && w - l + 1 < n){
							ans++;
						}
					}
				}
			}
			if (ans == k){
				return c;
			}
		}
	}
	return "Impossible";
}
signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> C >> t;
	while (t--){
		cin >> n >> k;
		cin >> s;
		if (C <= 3){
			cout << solvea() << endl;
			continue;
		}
		int st = n;
		for (int i = 0; i < n; i++){
			if (s[i] != s[0]){
				st = i;
				break;
			}
		}
		if (n == 1 && s[0] == '0'){
			cout << "Impossible" << endl;
			continue;
		}
		if (C <= 6){
			int tmp = (1 + n) * n / 2 - 1;
			if (k < tmp){
				cout << "Impossible" << endl;
			} 
			else{
				k -= tmp;
				for (int i = 1; i <= k; i++){
					cout << "01";
				}
				cout << s << endl;
			}
		}
		else if (C <= 9 || (C <= 12 && s[0] == '1')){
			int a = -1, b, c;
			for (int i = 0; i <= 100; i++){
				for (int j = n; j <= 100; j++){
					for (int u = 0; u <= 100; u++){
						int now = (i + j + u + 1 + j + u) * i / 2;
						now += (n + u) * (n + u - 1) / 2;
						now += (n - 1) * (j - n + 1);
						if (now == k){
							a = i;
							b = j;
							c = u;
						}
					}
				}
			}
			if (a == -1){
				cout << "Impossible" << endl;
			}
			else{
				for (int i = 1; i <= a; i++){
					cout << "0";
				}
				for (int i = 1; i <= b; i++){
					cout << "1";
				}
				for (int i = 1; i <= c; i++){
					cout << "0";
				}
				cout << endl;
			}
		}
		else if (C <= 12 && st == 1){
			int tmp = n - 1, len;
			if (k < tmp){
				cout << "Impossible" << endl;
			} 
			else{
				cout << s;
				for (int i = 0; i <= 100; i++){
					if (i * (i + 1) / 2 >= k - tmp){
						len = i;
						break;
					}
				}
				tmp = k - tmp;
				for (int i = 0; i < len; i++){
					if (i + (len - 1) * len / 2 == tmp){
						cout << "1";
					}
					else{
						cout << "0";
					}
				}
				cout << endl;
			}
		}
		else if (C <= 12 && st > 1){
			int tmp = n - 1 + (st - 1) * st / 2;
			if (k < tmp){
				cout << "Impossible" << endl;
			} 
			else{
				k -= tmp;
				for (int i = 1; i <= k; i++){
					cout << "01";
				}
				cout << s << endl;
			}
		}
	}
	return 0;
}
