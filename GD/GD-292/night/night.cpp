// 感觉这个不错，先开这个 
// 好玩 
#include <bits/stdc++.h>
typedef long long ll;
int T = 1, c;
namespace cjdst{
	// 1 1 2：原地不动4合1 
	// 显然不能用相等前缀确定不变的位置 
	const int N = 250, M = 50;
	int a[N + 5], b[N + 5], C[N + 5];
	int n, m;
	
	int al[N + 5], ar[N + 5], bl[N + 5], br[N + 5];
	int dp[N + 5][N + 5], dp2[N + 5][N + 5];
	int lla, lra, llb, lrb;
	
	int aa[N + 5], bb[N + 5];
	int len1, len2;
	int dp_B[N + 5][N + 5];
	
	void solve1(int n, int m, int a[N + 5], int b[N + 5], int dp[N + 5][N + 5]){
		for(int i = 1; i <= n; i++){
			C[i] = a[i];
		}
		for(int i = 1; i <= n; i++){
			a[i] ^= a[i - 1];
		}
		for(int i = 0; i <= n; i++){
			for(int j = 0; j <= n; j++){
				dp[i][j] = -1;
			}
		}
		dp[0][0] = 0;
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= m; j++){
				for(int k = 1; k <= i; k += 3){
					if(dp[i - k][j - 1] != -1 && (a[i] ^ a[i - k]) == b[j]){
						dp[i][j] = k;
					}
				}
			}
		}
		for(int i = 1; i <= n; i++){
			a[i] = C[i];
		}
	}
	void print(int n, int m, int dp[N + 5][N + 5], bool tmp){
		int x = n, y = m, ct = 0;
		while(x > 0){
			for(int i = 1; i < dp[x][y] / 3; i++){
				if(tmp) std::cout << "2 2 1 ";
				else std::cout << "1 1 2 ";
			}
			if(tmp) std::cout << "2 2 ";
			else std::cout << "1 1 ";
			x -= dp[x][y], y--, ct++;
		}
		for(int i = 1; i <= ct; i++){
			if(tmp) std::cout << "1 ";
			else std::cout << "2 ";
		}
	}
	void solve_B(){
		// 显然不可能改那 3 个 1 
		// 两个栈，然后倒来倒去 
		// 顺序还是不变的 
		// [1, 2, 3, 4], [5, 6, 7, 8, 9, 10, 11, 12], [13, 14, 15, 16, 17, 18, 19] 
		// 长度可以为 1, 4, 7, ... 
		// O(n^2m) 的 DP 
		// 终于拿到 20 分了 5555555555 
		for(int i = 1; i + 3 <= n; i++){
			aa[i] = a[i + 3];
		}
		for(int i = 1; i + 3 <= m; i++){
			bb[i] = b[i + 3];
		}
		len1 = n - 3, len2 = m - 3;
		solve1(len1, len2, aa, bb, dp_B);
		if(dp_B[len1][len2] == -1){
			std::cout << "No\n";
			return;
		}
		std::cout << "Yes\n";
		print(len1, len2, dp_B, 1);
		std::cout << '\n';
	}
	
	bool solve2(std::string s){
		int ct1 = lla, ct2 = lra;
		for(int i = lra; i >= 1; i -= 2){
			al[++ct1] = ar[i] ^ ar[i - 1];
		}
		for(int i = lla; i >= 1; i -= 2){
			ar[++ct2] = al[i] ^ al[i - 1];
		}
		solve1(ct1, llb, al, bl, dp);
		solve1(ct2, lrb, ar, br, dp2);
		for(int i = 0; i * 2 <= lla; i++){
			if(dp[lla - i * 2][llb] != -1 && dp2[lra + i][lrb] != -1){
				std::cout << "Yes\n" << s;
				for(int j = 1; j <= i; j++){
					std::cout << "1 ";
				}
				print(lla - i * 2, llb, dp, 0);
				print(lra + i, lrb, dp2, 1);
				std::cout << "\n";
				return 1;
			}
		}
		for(int i = 0; i * 2 <= lra; i++){
			if(dp[lla + i][llb] != -1 && dp2[lra - i * 2][lrb] != -1){
				std::cout << "Yes\n";
				for(int j = 1; j <= i; j++){
					std::cout << "2 ";
				}
				print(lla + i, llb, dp, 0);
				print(lra - i * 2, lrb, dp2, 1);
				std::cout << "\n";
				return 1;
			}
		}
		return 0;
	}
	
	bool solve3(){
		if(solve2("")) return 1;
		if(lla + lra < 3){// 瞎猜的 
			return 0;
		}
		if(lra >= 2 && lla % 2){
			al[lla + 1] = ar[lra - 1] ^ ar[lra];
			lla++, lra -= 2;
			if(solve2("2 ")) return 1;
			lla--, lra += 2;
		}else if(lla >= 2 && lra % 2){
			ar[lra + 1] = al[lla - 1] ^ al[lla];
			lra++, lla -= 2;
			if(solve2("1 ")) return 1;
			lra--, lla += 2;
		}
		if(lla >= 5 && lla % 2){
			int ct = lla - 3;
			al[ct] ^= al[ct + 1] ^ al[ct + 2] ^ al[ct + 3];
			lla -= 3;
			if(solve2("1 1 2 ")) return 1;
			lla += 3;
			al[ct] ^= al[ct + 1] ^ al[ct + 2] ^ al[ct + 3];
		}
		if(lra >= 5 && lra % 2){
			int ct = lra - 3;
			ar[ct] ^= ar[ct + 1] ^ ar[ct + 2] ^ ar[ct + 3];
			lra -= 3;
			if(solve2("2 2 1 ")) return 1;
			lra += 3;
			ar[ct] ^= ar[ct + 1] ^ ar[ct + 2] ^ ar[ct + 3];
		}
		return 0;
	}
	
	void solve_C(){
		// 这下两个栈都有元素了 
		// 一个栈到另一个栈是倒着的 3k+2 
		// 还有，显然只存在一个栈的元素会到另一个栈，而且只会到栈顶 
		// 当前问题：如何找到有几个是元素会到另一个栈 
		// 显然枚举吧 
		// 正解难点应该就是如何确定左栈和右栈 
		// 好玩  
		// 感觉应该是紫的样子 
		// 没跳出来，0+0+20=20遗憾离场 
		int pal = 1, par = n, pbl = 1, pbr = n;
		while(a[pal] != 1) pal++;
		while(a[par] != 1) par--;
		while(b[pbl] != 1) pbl++;
		while(b[pbr] != 1) pbr--;
		lla = lra = llb = lrb = 0;
		for(int i = pal - 1; i >= 1; i--){
			al[++lla] = a[i];
		}
		for(int i = par + 1; i <= n; i++){
			ar[++lra] = a[i];
		}
		for(int i = pbl - 1; i >= 1; i--){
			bl[++llb] = b[i];
		}
		for(int i = pbr + 1; i <= m; i++){
			br[++lrb] = b[i];
		}
		if(solve3()) return;
		
		std::cout << "No\n";
	}
	void solve(){
		std::cin >> n >> m;
		for(int i = 1; i <= n; i++){
			std::cin >> a[i];
		}
		for(int i = 1; i <= m; i++){
			std::cin >> b[i];
		}
		if(n == 1){
			if(a[1] != b[1]){
				std::cout << "No\n";
				return;
			}
			std::cout << "Yes\n\n";
			return;
		}
		if(7 <= c && c <= 11) solve_B();
		else if(12 <= c && c <= 16) solve_C();
		// 性质 D 应该是假性质吧？ 
		for(int i = 1; i <= n; i++){
			a[i] = b[i] = 0;
		}
	}
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cin >> c >> T;
	for(int _ = 1; _ <= T; _++){
		cjdst::solve();
	}

	return 0;
}


	/*if((n - m) % 3){
			std::cout << "No\n";
			return;
		}
		a[1] = a[2] = a[3] = b[1] = b[2] = b[3] = 0;
		for(int i = 5; i <= n; i++){
			a[i] ^= a[i - 1];
		}
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= n; j++){
				dp_B[i][j] = -1;
			}
		}
		dp_B[3][3] = 0;
		for(int i = 4; i <= n; i++){
			for(int j = 4; j <= m; j++){
				for(int k = 1; i - k >= 3; k += 3){
					if(dp_B[i - k][j - 1] != -1 && (a[i] ^ a[i - k]) == b[j]){
						dp_B[i][j] = k;
					}
				}
			}
		}
		if(dp_B[n][m] == -1){
			std::cout << "No\n";
			return;
		}
		std::cout << "Yes\n";
		int x = n, y = m, ct = 0;
		while(x > 3){
			for(int i = 1; i < dp_B[x][y] / 3; i++){
			}
			std::cout << "2 2 "; 
			ct++;
			x -= dp_B[x][y];
			y--;
		}
		for(int i = 1; i <= ct; i++){
			std::cout << "1 ";
		}
		std::cout << '\n';*/
