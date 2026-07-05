#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline ll read(){
	ll res = 0, flg = 1;
	char c = getchar();
	for(; c > '9' || c < '0'; c = getchar()) if(c == '-') flg = -flg;
	for(; c >= '0' && c <= '9'; c = getchar()) res = res * 10 + (c - '0');
	return res * flg;
}
#define rep(i, l, r) for(int i = l; i <= r; i++)
#define per(i, l, r) for(int i = l; i >= r; i--)
#define fpf(...) fprintf(stderr, __VA_ARGS__)

#define FILE_NAME "string"
int Test_case_id, Test_case_num;

namespace T1_3{
	const int N = 20;
	int n, k;
	string s;
	bool check(string t){
		int n2 = t.size();
		
		bool flg1 = 0;
		for(int l = 0, r = l + n - 1; r < n2; l++, r++){
			bool tmp = 1;
			rep(i, l, r){
				if(t[i] != s[i - l]) tmp = 0;
			}
			flg1 |= tmp;
		}
		
		if(!flg1) return 0;
		
		int ans = 0;
		rep(l, 0, n2 - 1){
			rep(r, l, n2 - 1){
				string tmp = t.substr(l, r - l + 1);
				if(tmp < s) ans++;
			}
		}
		if(ans != k) return 0;
		return 1;
	}
	void solve(){
		n = read(), k = read();
		cin >> s;
		rep(len, n, 15){
			rep(st, 0, (1 << len) - 1){
				string t;
				rep(i, 1, len){
					if(st & (1 << (i - 1))){
						t += '0';
					}else{
						t += '1';
					}
				}
				if(check(t)){
					cout << t << '\n';
					return; 
				}
			}
		}
		cout << "Impossible\n";
	}
}

void solve_test_case(){
	if(Test_case_id <= 3){
		T1_3::solve();
		return;
	}
}
signed main(){
	#ifndef LOCAL_TEST
		#ifdef FILE_NAME
			freopen(FILE_NAME ".in", "r", stdin);
			freopen(FILE_NAME ".out", "w", stdout);
		#endif
	#endif
	
	#ifdef LOCAL_TEST
	
	#endif
	Test_case_id = read(), Test_case_num = read();
	while(Test_case_num--){
		solve_test_case();
	}
	return 0;
}

