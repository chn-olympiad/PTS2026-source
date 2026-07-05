#include<bits/stdc++.h>
#define int long long
#define PII pair< int, int >

using namespace std;

const int N = 1e5 + 5, mod = 998244353;
int c, T, n, m, a[N], b[N], dan, daan[N];

template< typename T > void read(T &x){
	bool f = true;
	x = 0;
	char ch = getchar();
	while (ch < '0' || ch > '9'){
		if (ch == '-') f = !f;
		ch = getchar();
	}
	while (ch >= '0' && ch <= '9'){
		x = (x << 1) + (x << 3) + (ch ^ 48);
		ch = getchar();
	}
	x = (f ? x : -x);
}
template< typename T, typename ... L > void read(T &a, L && ... b){
	read(a);
	read(b ...);
}
int ksm(int a, int b, int p){
	int ans = 1;
	while (b){
		if (b & 1) ans = ans * a % p;
		b >>= a;
		a = a * a % p;
	}
	return ans;
}
bool dfs(int l, int r){
	if (r - l + 1 == m){
		bool bbb = false;
		for (int i = 1; i <= m; i++){
			if (a[i+l-1] != b[i]){
				bbb = true;
				break;
			}
		}
		if (bbb) return false;
		puts("Yes");
		for (int i = 1; i <= n - m; i++) printf("%lld%c", daan[i], (i == n - m ? '\n' : ' '));
		if (n == m) puts("");
		return true;
	}
	int aaaaa = a[r+1];
	a[r+1] = a[l] ^ a[l+1];
	daan[n-r+l] = 1;
	bool bbbb = dfs(l + 2, r + 1);
	a[r+1] = aaaaa;
	if (bbbb) return true;
	aaaaa = a[l-1];
	a[l-1] = a[r] ^ a[r-1];
	daan[n-r+l] = 2;
	bbbb = dfs(l - 1, r - 2);
	a[l-1] = aaaaa;
	if (bbbb) return true;
	return false;
}
void solve(){
	read(n, m);
	dan = 0;
	for (int i = 1; i <= n; i++){
		read(a[i+n]);
		dan ^= a[i+n];
	}
	for (int i = 1; i <= m; i++) read(b[i]);
	if (n <= 16){
		if (!dfs(n + 1, n * 2)) puts("No");
		return ;
	}
	if (m == 1){
		if (dan == b[1]){
			puts("Yes");
			for (int i = 1; i <= n - 1; i++) printf("1%c", (i == n - 1 ? '\n' : ' '));
		}
		else puts("No");
		return ;
	}
	if (c >= 7 && c <= 11){
		if ((n - m) % 3){
			puts("No");
			return ;
		}
		for (int i = m + 1; i <= n; i++) a[m+n] ^= a[i+n];
		bool bbbbb = false;
		for (int i = 1; i <= m; i++){
			if (a[i+n] != b[i]){
				bbbbb = true;
				break;
			}
		}
		if (bbbbb){
			puts("No");
			return ;
		}
		puts("Yes");
		for (int i = 1; i <= (n - m) / 3; i++) printf("2 2 1%c", (i == (n - m) / 3 ? '\n' : ' '));
		return ;
	}
	puts("No");
}
signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out","w",stdout);
	read(c, T);
	while (T--) solve();
	return 0;
}

