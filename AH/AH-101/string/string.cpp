#include<bits/stdc++.h>
using namespace std;

long long c, T, n, k, t, l, i, j, p, q, pi, ans;
string s;

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		cin >> n >> k >> s;
		if(c >= 1 && c <= 3){
			for(i = 0; i <= (1 << 15); i++){
				ans = 0;
				l = 0;
				t = i;
				while(t){
					l++;
					t /= 2;
				}
				for(j = 1; j <= l; j++)
					for(p = j; p <= l; p++){
						for(q = 0; q < n && j + q <= p; q++){
							if(s[q] - '0' < ((i >> (l - j - q)) & 1)){
								break;
							}
							if(s[q] - '0' > ((i >> (l - j - q)) & 1)){
								ans++;
								break;
							}
						}
						if(q < n && j + q > p)
							ans++;
					}
				for(j = 1; j <= l; j++)
					for(p = j; p <= l; p++){
						for(q = 0; q < n && j + q <= p; q++){
							if(s[q] - '0' < ((i >> (l - j - q)) & 1)){
								break;
							}
							if(s[q] - '0' > ((i >> (l - j - q)) & 1)){
								ans++;
								break;
							}
						}
						if(q < n && j + q > p)
							ans++;
					}
				if(ans == k){
					
					for(j = 1; j <= l; j++){
						cout << ((i >> (l - j)) & 1);
					}
					cout << endl;
					break;
				}
			}
			if(i > (1 << 15))
				cout << "Impossible" << endl;
		}
		if(c >= 4 && c <= 6){
			if(k < n * (n - 1) / 2)
				cout << "Impossible" << endl;
			else{
				p = 99999999;
				l = ((2 * k - n * (n - 1) ) / (n - 1) + n - 2) / 2;
				k -= (2 * l - n + 2) * (n - 1) / 2;
				for(i = 0; i <= k / (n - 1); i++){
					ans = l + i;
					t = k - i * (n - 1);
					while(t > 0){
						q = 0;
						for(j = 1; j < n; j++){
							q += j;
							if(q > t){
								q -= j;
								break;
							}
						}
						t -= q;
						ans += j;
					}
					ans++;
					if(ans < p){
						p = ans;
						pi = i;
					}
				}
				for(int i = 1; i <= l + pi; i++)
					cout << "0";
				t = k - pi * (n - 1);
				while(t){
					q = 0;
					for(j = 1; j < n; j++){
						q += j;
						if(q > t){
							q -= j;
							break;
						}
					}
					t -= q;
					cout << "1";
					for(int i = 1; i < j; i++){
						cout << "0";
					}
				}
				cout << "1" << endl;
			}
		}
	}
	return 0;
}
