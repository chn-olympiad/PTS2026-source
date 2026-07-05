#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 210;

int c, T, n, k, g;
string t, ans;

string Two(int x, int len){
	string s = "";
	while(x){
		if(x & 1) s += '1';
		else s += '0';
		x >>= 1;
	}
	while(s.size() < len) s += '0';
	
	reverse(s.begin(), s.end());
	return s;
}

bool Solve(int s, int len){
	int f = 0, sum = 0;
	for(int i = 0;i <= len - n;i++){
		int o = ((s >> (len - n - i)) & ((1 << n) - 1));
		if(o == g){
			f = 1;
			break;
		}
	}
	if(!f) return 0;
	
	//cout << Two(s, len) << '\n';
	for(int l = 1;l <= len;l++){
		for(int i = 0;i <= len - l;i++){
			int o = ((s >> (len - l - i)) & ((1 << l) - 1)), h = g;
			//cout << Two(o, l) << ' ' << Two(h, n) << '\n';
			if(l < n){
				o <<= (n - l);
			} else if(l > n){
				h <<= (l - n);
			}
			//cout << Two(o, max(l, n)) << ' ' << Two(h, max(l, n)) << "\n\n";
			if(o < h || (o == h && l < n)){
				sum++;
				//cout << sum << '\n';
			}
			if(sum > k) return 0;
		}
	}
	if(sum == k) return 1;
	return 0;
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	
	cin >> c >> T;
	while(T--){
		cin >> n >> k >> t;
		g = 0;
		for(int i = 0;i < n;i++){
			g *= 2;
			if(t[i] == '1') g++;
		}
		if(n <= 15){
			bool flag = 0;
			for(int len = n;len <= 15;len++){
				for(int i = 0;i < (1 << len);i++){
					if(Solve(i, len)){
						cout << Two(i, len) << '\n';
						flag = 1;
						break;
					}
				}
				if(flag) break;
			}
			if(!flag) cout << "Impossible\n";
		}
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

0 1
4 17
1100
*/
