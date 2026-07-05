#include <iostream>
#define int long long 
using namespace std;

int c, t, n, k, s, ans;

inline int Get(int k, int l, int r){
	return (k >> (l - 1)) & ((1 << (r - l + 1)) - 1);
}

inline bool check(int t, int len){
	for (int l = 1; l + n - 1 <= len; l += 1){
		if (Get(t, l, l + n - 1) == s) return true;
	}
	return false;
}

inline int count1(int t, int tlen, int p, int plen){
	int res = 0;
	for (int l = 1; l + plen - 1 <= tlen; l += 1){
		if (Get(t, l, l + plen - 1) == p) 
			res += tlen - l - plen + 2;
	}
	return res;
}

inline int count2(int t, int tlen, int p, int plen){
	int res = 0;
	for (int l = 1; l + plen - 1 <= tlen; l += 1){
		if (Get(t, l, l + plen - 1) == p) res += 1;
	}
	return res;
}

bool solve(int len){
	for (int t = 0; t < (1 << len); t += 1){
		if (!check(t, len)) continue;
		int res = 0;
		for (int r = 0; r < n; r += 1){
			if (!Get(s, r + 1, r + 1)) continue;
			int p = Get(s, 1, r);
			res += count1(t, len, p, r + 1);
		}
		for (int r = 1; r < n; r += 1)
			res += count2(t, len, Get(s, 1, r), r);
		if (res == k) {ans = t; return true;}
	}
	return false;
}

signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> c >> t;
	if (1 <= c && c <= 3){
		while (t--){
			s = 0;
			cin >> n >> k;
			for (int i = 1; i <= n; i += 1){
				char c;
				cin >> c;
				s |= (c - '0') << (i - 1);
			}
			for (int len = n; len <= 15; len += 1){
				if (solve(len)){
					for (int i = 1; i <= len; i += 1)
						cout << Get(ans, i, i);
					cout << '\n';
					goto END;
				}
			}
			cout << "Impossible\n";
			END:;
		}
	}else if (4 <= c && c <= 6){
		while (t--){
			cin >> n >> k;
			for (int i = 1; i <= n; i += 1){
				char c;
				cin >> c;
				s |= (c - '0') << (i - 1);
			}
			int res = n * (n + 1) / 2 - 1, len = n;
			for (; res < k; len += 1, res += n - 1);
			if (res == k){
				for (int i = 1; i <= len; i += 1)
					cout << '0';
				cout << '\n';
			}else{
				cout << "Impossible\n";
			}
		}
	} 
	
	return 0;
}

//It's been a long day
//Without you my friend
//I'll tell you all about it when I see you again
//We're come a long way
//From where we begin
//Oh I'll tell you all about it when I see you again
//When I see you again 


