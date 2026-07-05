#include <bits/stdc++.h>

bool MED;
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;
using uc = unsigned char;
using db = double;
using namespace std;

int CC, n, k;
string s, t, p;
void Main() {
	if(CC <= 3) {
		cin >> n >> k >> s;
		for(int len = 1; len <= 15; len++) {
			for(int S = 0; S < (1 << len); S++) {
				t = "";
				int fl = 0, cnt = 0;
				for(int i = 0; i < len; i++) t += (char) ('0' + (((1 << i) & S) > 0));
				for(int i = 0; i < len; i++) {
					for(int j = i; j < len; j++) {
						p = "";
						for(int l = i; l <= j; l++) p += t[l];
						if(p == s) fl = 1;
						if(p < s) cnt++;
					}
				}
				if(cnt == k && fl) {cout << t << "\n"; return ;}
			}
		}
		cout << "impossible\n";
	}
}

bool MST;
int main() {
	freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
//	fprintf(stderr, "%.3lf MB\n", (&MED - &MST) / 1048576.0);
	int TC; cin >> CC >> TC; while(TC--) Main();
	return 0;
}
//Win@2026SX_Day1#AK! 
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
