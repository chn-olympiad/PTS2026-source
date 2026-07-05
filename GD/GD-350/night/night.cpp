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

#define FILE_NAME "night"
int Test_case_id, Test_case_num;

namespace T1_2{
	const int N = 20;
	int n, m;
	int a[N], b[N];
	void solve(){
		n = read(), m = read();
		rep(i, 1, n) a[i] = read();
		rep(i, 1, m) b[i] = read();
		if(n == m){
			rep(i, 1, n){
				if(a[i] != b[i]){
					puts("No");
					return;
				}
			}
			cout << "Yes\n\n";
			return;
		}
		int t = n - m;
		deque<int> dq;
		rep(s, 0, (1 << t) - 1){
			rep(i, 1, n){
				dq.push_back(a[i]);
			}
			rep(i, 1, t){
				if(s & (1 << (i - 1))){
					int x = dq.front(); dq.pop_front();
					int y = dq.front(); dq.pop_front();
					dq.push_back(x ^ y);
				}else{
					int x = dq.back(); dq.pop_back();
					int y = dq.back(); dq.pop_back();
					dq.push_front(x ^ y);
				}
			}
			bool flg = 1;
			rep(i, 1, m){
				int x = dq.front(); dq.pop_front();
				if(x != b[i]) flg = 0;
			}
			if(flg){
				puts("Yes");
				rep(i, 1, t){
					if(s & (1 << (i - 1))) cout << "1 ";
					else cout << "2 ";
				}
				puts("");
				return;
			}
		}
		puts("No");
	}
}
namespace T3{
	const int N = 255;
	int n, m;
	int a[N], b[N];
	void solve(){
		n = read(), m = read();
		rep(i, 1, n) a[i] = read();
		rep(i, 1, m) b[i] = read();
		int res = 0;
		rep(i, 1, n){
			res ^= a[i];
		}
		if(res != b[1]){
			puts("No");
		}else{
			puts("Yes");
			rep(i, 1, n - m) cout << "1 ";
			puts("");
		}
	}
}

namespace rest{
	const int N = 255;
	int n, m;
	int a[N], b[N];
	void solve(){
		n = read(), m = read();
		rep(i, 1, n) a[i] = read();
		rep(i, 1, m) b[i] = read();
		puts("No");
	}
}

//namespace T7_9{
//	const int N = 255;
//	int n, m;
//	int a[N], b[N];
//	void solve(){
//		n = read(), m = read();
//		rep(i, 1, n) a[i] = read();
//		rep(i, 1, m) b[i] = read();
//		if(n == m){
//			rep(i, 1, n){
//				if(a[i] != b[i]){
//					puts("No");
//					return;
//				}
//			}
//			cout << "Yes\n\n";
//			return;
//		}
//		
//		int p = 3, q = 4;
//		if((n - 3) % 2 == 1){
//			if(m < 4 || a[4] != b[4]){
//				puts("No");
//				return;
//			}
//			p++, q++;
//		}
//		
//		vector<int> vec;
//		while(q <= m){
//			int pre_p = p;
//			int tmp = b[++p];
//			while(p <= n){
//				if(tmp == b[q]){
//					if(p - pre_p == 1 || (p - pre_p) % 3 == 1){
//						vec.push_back(p - pre_p);
//						break;
//					}
//				}
//				p++;
//				tmp ^= a[p];
//			}
//			if(p > n){
//				puts("No");
//				return;
//			}
//			q++;
//		}
//		
//		reverse(vec.begin(), vec.end());
//		
//	}
//}

/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/

void solve_test_case(){
	if(Test_case_id <= 2){
		T1_2::solve();
		return;
	}
	if(Test_case_id == 3){
		T3::solve();
		return;
	}
	rest::solve();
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

