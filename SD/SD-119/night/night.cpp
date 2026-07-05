#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 256 << 2; 
const int s = 250; 
int n, m; 
int a[maxn], la = s + 1, ra = s; 
int b[maxn], lb = s + 1, rb = s; 
int res[maxn], h = 0; 
int ans[maxn], k = 0; 

bool dfs(int num, int opt) { // num : 操作次数; opt : 当前准备操作的选项; 
	if(num > 0) res[++h] = opt; 
	if(num - 1 > n - m) {
		return false; 
	}
	if(num - 1 == n - m || ra == la) {
		int i = la, j = lb; 
		-- h; 
		while(i <= ra) {
			if(a[i] == b[j]) {
				++ i; ++ j; 
			} else {
				return false; 
			}
		}
		if(k == 0) {
			for(int i = 1; i<=h; i++) {
				ans[i] = res[i]; 
			}
			k = h; 
		}
		return true; 
	}
	if(num == 0) {
		return (dfs(num + 1, 1) || dfs(num + 1, 2)); 
	}
	/*cout << num << ':'; 
	for(int i = la; i<=ra; i++) {
		cout << a[i] << ' '; 
	} cout << '\n'; */
	int av, bv; 
	if(opt == 1) { // 左删右插  
		av = a[la], bv = a[la+1]; 
		int val = av ^ bv; 
		la += 2; 
		a[++ra] = val; 
	} else { // 右删左插 
		av = a[ra-1], bv = a[ra]; 
		int val = av ^ bv; 
		ra -= 2; 
		a[--la] = val; 
	}
	int op1 = dfs(num + 1, 1), op2 = dfs(num + 1, 2); 
	if(opt == 1) {
		a[--la] = bv; a[--la] = av; 
		ra --; 
	} else {
		a[++ra] = av; a[++ra] = bv; 
		la ++; 
	}
	--h; 
	/*cout << num << ':'; 
	for(int i = la; i<=ra; i++) {
		cout << a[i] << ' '; 
	} cout << '\n'; */
	return op1 || op2; 
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios :: sync_with_stdio(false); cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T; 
	while(T--) {
		cin >> n >> m; 
		la = s + 1; ra = s; 
		lb = s + 1; rb = s; 
		h = k = 0; 
		for(int i = 1; i<=n; i++) {
			int x; cin >> x; 
			a[++ra] = x; 
		}
		for(int i = 1; i<=m; i++) {
			int x; cin >> x; 
			b[++rb] = x; 
		}
		if(!dfs(0, 1)) {
			cout << "No\n"; 
		} else {
			cout << "Yes\n"; 
			for(int i = 1; i<=k; i++) {
				cout << ans[i] << ' ';  
			} cout << '\n'; 
			// cout << "n-m : " << n - m << '\n'; 
		}
	}
	
	
	return 0;
} 
/* 
 * Cravtug. 
 *
 * g++ checker.cpp -o checker -std=gnu++14 -O2 -static
 * ./checker <input_file> <output_file>
 *
 *  
 *
 */



