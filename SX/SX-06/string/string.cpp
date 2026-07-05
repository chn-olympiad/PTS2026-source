#include <bits/stdc++.h>
#define getchar_unlocked getchar
using namespace std;
typedef long long LL;

constexpr int N = 205;

int read(){
	int x = 0, f = 1; char c = getchar_unlocked();
	while(c < '0' || c > '9'){if(c == '-') f = -1; c = getchar_unlocked();}
	while(c >= '0' && c <= '9'){x = (x << 1) + (x << 3) + (c ^ 48); c = getchar_unlocked();}
	return x * f;
}

int C, T, n, k;
char a[N];

namespace sub1{
	void _main(){
		cin >> n >> k >> (a + 1);
		for(int l = 1; l <= 15; l++){
			for(int i = 0; i < (1 << l); i++){
				int cnt = 0;
				bool flag = 0;
				for(int j = 1; j <= l; j++){
					int slf = 0, num = 0;
					for(int k = j; k <= l; k++){
						if(k - j + 1 <= n){
							slf = (slf << 1) + (a[k - j + 1] - '0');
							num = (num << 1) + ((i >> l - k) & 1);
							if(slf > num){cnt += l - k + 1; break;}
							else if(slf < num) break;
							else if(k - j + 1 == n) flag = 1;
							else cnt++;
						}
						else break;
					}
				}
				if(flag && cnt == k){
					for(int j = l; j; j--)
						cout << ((i >> j - 1) & 1);
					cout << '\n';
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
}

namespace sub2{
	constexpr int inf = 0x3f3f3f3f;
	int dp[N * 10], num[N * 10];
	vector<int> vc;
	void Clean(){
		memset(num, 0, sizeof num);
        vc.clear();
	}
	void print(int x){
		if(!x) return;
		for(int i = 2000; i; i--) if(x >= num[i]) {
			if(dp[x] == dp[x - num[i]] + i + 1){
				vc.push_back(i);
				print(x - num[i]);
				return;
			}
		}
	}
	void _main(){
		cin >> n >> k >> (a + 1);
		for(int i = 1; i <= 2000; i++){
			if(i >= n) num[i] = num[i - 1] + n - 1;
			else num[i] = (i * (i + 1) >> 1);
		}
		memset(dp, 0x3f, sizeof dp);
		dp[0] = 0;
		for(int i = 1; i <= k; i++)
			for(int j = 1; j <= 2000 && num[j] <= i; j++)
				dp[i] = min(dp[i], dp[i - num[j]] + j + 1);
		if(dp[k] == inf) cout << "Impossible";
		else{
			print(k);
			sort(vc.begin(), vc.end());
			int sz = vc.size();
            reverse(vc.begin(), vc.end());
            if(vc[0] < n) cout << "Impossible";
			else for(int i = 0; i < sz; i++){
				for(int j = 1; j <= vc[i]; j++)
					cout << 0;
				if(i != sz - 1) cout << 1;
			}
		}
		cout << '\n';
		Clean();
	}
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0);
	cin >> C >> T;
	if(C <= 3){
		while(T--) sub1::_main();
	}
	else{
		while(T--) sub2::_main();
	}
	return 0;
}