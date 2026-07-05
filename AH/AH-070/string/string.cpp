#include <bits/stdc++.h>
using namespace std;

const int N = 205;
int ysz, T, n, k;
string s, ans;

bool check(string t){
	int m = t.size();
	bool f = 0;
	for(int i = 0; i < m - n + 1; i++){
		bool g = 1;
		for(int j = i; j <= i + n - 1; j++){
			if(s[j - i] != t[j]){
				g = 0;
				break;
			}
		}
		if(g){
			f = 1;
			break;
		}
	}
	if(!f) return 0;
	int cnt = 0;
	for(int i = 0; i < m; i++){
		for(int j = i; j < m; j++){
			if(t.substr(i, j - i + 1) < s) cnt++;
		}
	}
	return cnt == k;
}

int main(){
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios :: sync_with_stdio(false);
	cin >> ysz >> T;
	while(T--){
		cin >> n >> k >> s;
		if(ysz <= 3){
			ans = "";
			for(int i = n; i <= 15; i++){
				int U = (1 << i) - 1;
				for(int S = 0; S <= U; S++){
					string res = "";
					for(int j = 1; j <= i; j++)
						res += ((S >> (j - 1)) & 1) + '0';
					if(check(res)){
						if(ans == "") ans = res;
						else if(res.size() < ans.size()) ans = res;
					}
				}
			}
			if(ans == "") cout << "Impossible\n";
			else cout << ans << '\n';
		}
		else{
			if(k < n * (n + 1) / 2 - 1){
				cout << "Impossible\n";
				continue;
			}
			if(k == n * (n + 1) / 2 - 1){
				cout << s << '\n';
				continue;
			}
		}
	}
	
	return 0;
}
