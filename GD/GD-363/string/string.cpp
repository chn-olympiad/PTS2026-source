#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int c, t, n, k;
string s;
int dp[4005][2005];
pii f[4005][2005];

bool check(string s, string t){
	bool ok = false;
	int sizs = s.size() - 1, sizt = t.size() - 1;
	for(int i = 1; i + sizs - 1 <= sizt && !ok; i++){
		string v = "#";
		for(int j = 0; j < sizs; j++){
			v += t[i + j];
		}
		if(v == s) ok = true;
	}
	if(!ok) return false;
	int cnt = 0;
	for(int l = 1; l <= sizt; l++){
		for(int r = l; r <= sizt; r++){
			string v = "#";
			for(int i = l; i <= r; i++){
				v += t[i];
			}
			if(v < s) cnt++;
		}
	}
	return cnt == k;
}

void solve1(){
	for(int i = 1; i <= 15; i++){
		for(int j = 0; j < (1 << i); j++){
			string v = "#";
			for(int k = 0; k < i; k++){
				if((j >> k) & 1) v += '1';
				else v += '0';
			}
			if(check(s, v)){
				for(int k = 1; k <= i; k++){
					cout << v[k];
				}
				cout << endl;
				return;
			}
		}
	}
	cout << "Impossible" << endl;
}

int calc(int x){
	if(x < n){
		return x * (x + 1) / 2; 
	}
	return x * (x + 1) / 2 - (x - n + 1) * (x - n + 2) / 2;
}

void print(int x, int y){
	if(f[x][y].second == -1){
		for(int i = 1; i <= x; i++){
			cout << 0;
		}
		return;
	}
	print(f[x][y].first, f[x][y].second);
	cout << 1;
	for(int i = f[x][y].first + 2; i <= x; i++){
		cout << 0;
	}
}

void solve2(){
	for(int i = 0; i <= 2 * k; i++){
		for(int j = 0; j <= k; j++){
			dp[i][j] = false, f[i][j] = {0, 0};
		}
	} 
	for(int i = n; i <= 2 * k; i++){
		if(calc(i) <= k){
			dp[i][calc(i)] = true;
			f[i][calc(i)] = {i, -1};
		} 
	}
	for(int i = n + 1; i <= 2 * k; i++){
		for(int j = 0; j <= k; j++){
			for(int l = n; l < i && !dp[i][j]; l++){
				if(j - calc(i - l - 1) >= 0){
					if(dp[l][j - calc(i - l - 1)]){
						dp[i][j] = true, f[i][j] = {l, j - calc(i - l - 1)};
					}
				}else break;
			}
		}
	}
	for(int i = n; i <= 2 * k; i++){
		if(dp[i][k]){
			print(i, k);
			cout << endl;
			return;
		}
	}
	cout << "Impossible" << endl;
}

void solve(){
	cin >> n >> k >> s;
	s = '#' + s;
	if(c == 0 || (c >= 1 && c <= 3)){
		solve1();
	}else{
		solve2();
	}
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> t;
	while(t--) solve();
	return 0;
}
