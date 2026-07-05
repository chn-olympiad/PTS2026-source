#include<bits/stdc++.h>
#define ll long long
#define F first
#define S second
#define pii pair<int, int>
#define vc vector
#define vci vc<int>
#define psb push_back
using namespace std;
int C, t, n, m, a[200005], b[200005], c[200005], l, r;
void slv(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
//	cout << "!!!" << endl;
	if(n == m){
		int fl = 1;
		for(int i = 1; i <= n; i++) fl &= (a[i] == b[i]);
		if(fl) puts("Yes"), puts("");
		else puts("No");
		return ;
	}
	if(m == 1){
		int ans = 0;
		for(int i = 1; i <= n; i++) ans ^= a[i];
		if(ans == b[1]){
			puts("Yes");
			for(int i = 1; i < n; i++) cout << 1 << ' ';
			cout << endl;
		}
		puts("No");
		return ;
	}
	if(C <= 2){
//		cout << n - m << "!!!!!" << endl;
		for(int i = 0; i < (1 << (n - m)); i++){
			l = 1000, r = l - 1;
			for(int j = 1; j <= n; j++) c[++r] = a[j];
			for(int j = 0; j < n - m; j++)
				if((i >> j) & 1){
					c[--l] = c[r] ^ c[r - 1];
					r -= 2;
				}
				else{
					c[++r] = c[l] ^ c[l + 1];
					l += 2;
				}
//			cout << i << ':' << endl;
//			for(int j = l; j <= r; j++) cout << c[j] << ',';
//			cout << endl;
			int fl = 1;
			for(int j = 1, k = l; j <= m; j++, k++) fl &= (c[k] == b[j]);
			if(fl){
				puts("Yes");
				for(int j = 0; j < n - m; j++) cout << ((i >> j) & 1) + 1 << ' ';
				cout << endl;
				return ;
			}
		}
		puts("No");
		return ;
	}
	puts("No");
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> t;
	while(t--) slv();
	return 0;
}
