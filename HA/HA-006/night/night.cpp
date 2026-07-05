#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
inline int read(){
	int t = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9'){if(ch == '-') f = -f; ch = getchar();}
	while(ch >= '0' && ch <= '9') {t = t * 10 + ch - '0'; ch = getchar();}
	return t * f;
}
int n, m;
const int N = 2e5 + 10;
int a[N], b[N];

void work(){
	n = read();
	m = read();
	for(int i = 1; i <= n; i++){
		a[i] = read();
	}
	for(int i = 1; i <= m; i++){
		b[i] = read();
	}
	if(m == 1){
		int sum = 0;
		for(int i = 1; i <= n; i++){
			sum ^= a[i];
		}
		if(sum == b[1]){
			cout << "Yes\n";
			for(int i = 1; i < n; i++){
				cout << 1 << ' ';
			}
			cout << '\n';
			return ;
		}
		else{
			cout << "No\n";
			return ;
		}
	}
}
signed main(){
#ifdef Air
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
#endif
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	read();
	int TCS = read();
	while(TCS --){
		work();
	}	
	return 0;
}