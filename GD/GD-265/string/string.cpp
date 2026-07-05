#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn = 3005;

int c, T, n, k;
string s;

void solve1(){
	for(int len = n; len <= 15; len++){
		for(int i = 0; i < 1 << len; i++){
			int f1 = 0, f2 = 0; string t = "";
			for(int j = 0; j < len; j++) t.push_back(char('0' + ((i >> j) & 1)));
			for(int l = 0; l < len; l++){
				for(int r = l; r < len; r++){
					string tp = t.substr(l, r - l + 1);
					if(r - l + 1 == n && tp == s) f1 = 1;
					if(tp < s) f2++;
				}
			}
			if(f1 && f2 == k) return cout << t << '\n', void();
		}
	}
	cout << "Impossible\n";
}

int sum(int l, int r){
	l = max(l, 0);
	if(l > r) return 0;
	return (l + r) * (r - l + 1) / 2;
}

void solveA(){
	if(sum(2, n) > k) return cout << "Impossible\n", void();
	if(n == 1){
		if(k) return cout << "Impossible\n", void();
		else cout << "0\n";
	}
	string t = "";
	bool fl = 0;
	while(k){
		int l = 1, r = k, res = 0;
		while(l <= r){
			int mid = (l + r) >> 1;
			if(sum(mid - n + 2, mid) <= k) res = mid, l = mid + 1;
			else r = mid - 1;
		}
		if(fl) t.push_back('1');
		k -= sum(res - n + 2, res), fl = 1;
		for(int i = 1; i <= res; i++) t.push_back('0');
	}
	cout << t << '\n';
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
//	freopen("D:\\day1\\day1\\string\\string2.in", "r", stdin);
//	freopen("D:\\day1\\day1\\string\\data.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> T;
	while(T--){
		cin >> n >> k >> s;
		if(c <= 3) solve1();
		else 
		if(c <= 6) solveA();
	}
	return 0; 
}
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

10
Impossible
0101
011100
001100

0 1
7 2000
0000000

*/
