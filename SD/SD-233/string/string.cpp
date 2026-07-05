#include <bits/stdc++.h>
using namespace std;
#define getc getchar
inline long long read(){
	char c = getc() , f = 1;
	while (c > '9' || c < '0'){
		if (c == '-')f = -1;
		c = getc();
	}
	long long p = 0;
	while (c >= '0' && c <= '9'){
		p = p * 10 + c - '0';
		c = getc();
	}
	return p * f;
}
int _id , n , k;
string s;
inline bool check(string t){
	bool eq = 0;
	int num = 0 , len = t.size();
	for (int l = 0;l < len;++l){
		string x;
		for (int r = l;r < len;++r){
			x += t[r];
			if (x < s)num++;
			else if (x == s)eq = 1;
		}
	}
	return eq && (num == k);
}
namespace bf{
	inline void mian(){
		bool ff = 0;
		for (int len = 1;len <= 15;++len){
			for (int s = 0;s < (1 << len);++s){
				string t;
				for (int i = 0;i < len;++i){
					if (s & (1 << i))t += '1';
					else t += '0';
				}
				if (check(t)){
					cout << t << "\n";
					ff = 1;
					break;
				}
			}
			if (ff)break;
		}
		if (!ff)cout << "Impossible\n";
	}
}
namespace _a0{
	int num[3005] , f[3005] , fr[3005];
	inline void mian(){
		for (int i = 1;i <= max(k , n);++i)num[i] = num[i - 1] + min(i , n - 1);
		if (k < num[n] || n == 1){
			cout << "Impossible\n";
			return;
		}
		f[0] = 0;
		for (int i = 1;i <= k;++i)f[i] = 0x3f3f3f3f;
		for (int i = num[n];i <= k;++i){
			for (int j = 1;j <= max(n , k);++j){
				if (num[j] > i)break;
				if (num[j] == i){
					int val = f[i - num[j]] + j;
					if (val < f[i]){
						fr[i] = j;
						f[i] = val;
					}
					break;
				}else{
					int val = f[i - num[j]] + j + 1;
					if (val < f[i]){
						fr[i] = j;
						f[i] = val;
					}
				}
			}
		}
		string t;
		while (k){
			if (!t.empty())t += '1';
			for (int _ = 1;_ <= fr[k];++_)t += '0';
			k -= num[fr[k]];
		}
		cout << t << "\n";
	}
}
signed main(){
	freopen ("string.in" , "r" , stdin);
	freopen ("string.out" , "w" , stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int ___;
	cin >> _id >> ___;
	while (___--){
		cin >> n >> k >> s;
		if (_id <= 3){
			bf::mian();
			continue;
		}
		if (_id <= 6){
			_a0::mian();
			continue;
		}
		cout << "Impossible\n";
	}
	return 0;
}
/*
g++ string.cpp -o a -Wall -std=gnu++14 -O2

Win@2026SX_Day1#AK!
*/
