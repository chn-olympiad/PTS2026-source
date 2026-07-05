#include <bits/stdc++.h>
#define rep(i, a, b) for(int i=a; i<=b; i++)
using namespace std;
const int N = 2e2 + 5;
long long id, T, n, k;
string s;
string sub(int t, int l, int r){
	string s = "";
	for(int i=l; i<=r; i++){
		s += char((t >> i & 1) + '0');
	}
	return s;
}
signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(nullptr) -> sync_with_stdio(false);
	for(cin >> id >> T; T --> 0;){
		cin >> n >> k >> s;
		if(id >= 1 && id <= 3){
			rep(l, n, 15) for(int t=0; t<1<<l; t++){
				rep(i, n, l) if(sub(t, i-n, i-1) == s) goto ok;
				continue; ok:; int cnt = 0;
				rep(i, 0, l-1) rep(j, i, l-1) if(sub(t, i, j) < s) cnt++;
				if(cnt == k){cout << sub(t, 0, l-1) << "\n"; goto end;}
			}
			cout << "Impossible\n"; end:;
		} else if(id >= 4 && id <= 6){
			if(k < (n + 2) * (n - 1) / 2){cout << "Impossible\n"; continue;}
			array<int, 2005> f; vector<int> r[2005];
			fill(f.begin(), f.end(), 1e9); f[0] = 0;
			for(int i=2000; i>=1; i--){
				int val = i < n ? i * (i + 1) / 2 : (i + i - n + 2) * (n - 1) / 2;
				for(int j=0; j+val<=k; j++) if(f[j] + i + 1 < f[j+val]){
					f[j+val] = f[j] + i + 1, r[j+val] = r[j], r[j+val].push_back(i);
				}
			}
			for(size_t i=0; i<r[k].size(); i++){
				for(int j=0; j<r[k][i]; j++) cout << '0';
				cout << "1\n"[i == r[k].size() - 1];
			}
		} else cout << "Impossible\n";
	}
	return 0;
}
