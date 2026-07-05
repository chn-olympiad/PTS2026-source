#include <bits/stdc++.h>
#define pb push_back
using namespace std;
bool ST;

const int N = 2e2 + 5;

int C,n,k,d[20],tot[55];
string s;

void solve(){
	cin >> n >> k >> s;
	if (C && C <= 3){
		for (int len = n;len <= 15;++len){
			for (int msk = 0;msk < (1 << len);++msk){
				int x = msk;
				for (int j = 1;j <= len;++j) d[j] = 0;
				for (int j = 1;j <= len;++j) d[len - j + 1] = x % 2,x >>= 1;
				string tmp = "";bool flag = 0;
				for (int i = 1;i <= len - n + 1;++i){
					tmp = "";
					for (int j = 0;j < n;++j) tmp += (char)(d[i + j] + '0');
					if (tmp == s){flag = 1;break;}
				}if (!flag) continue;
				int tot = 0;
				for (int l = 1;l <= len;++l){
					tmp = "";
					for (int r = l;r <= len;++r){
						tmp += (char)(d[r] + '0');
						if (tmp < s) ++tot;
					}
				}if (tot == k){
					for (int i = 1;i <= len;++i) cout << d[i];
					cout << '\n';return;
				}
			}
		}cout << "Impossible\n";return;
	}
	if (4 <= C && C <= 6){
		if (k < n * (n + 1) / 2 - 1){cout << "Impossible\n";return;}
		for (int i = 1;i <= n;++i) tot[i] = i * (i + 1) / 2;
		--tot[n];k -= n * (n + 1) / 2 - 1;vector<int> ans,cur;
		int ext = 0,mn = INT_MAX;
		for (int i = 0;i <= k / (n - 1);++i){
			int x = k - (n - 1) * i;cur.clear();
			int num = n + i;
			for (int j = n;j >= 1;--j){
				while (x >= tot[j]) cur.pb(j),x -= tot[j],num += j + 1;
			}if (num < mn) mn = num,ext = i,ans = cur;
		}if (mn > 1e9){cout << "Impossible\n";return;}
		for (int i = 1;i <= n + ext;++i) cout << "0";
		for (auto v : ans){
			cout << "1";
			for (int j = 1;j <= v;++j) cout << "0";
		}cout << '\n';return;
	}
	if (7 <= C && C <= 9){
		
	}
}

bool ED;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
//	mt19937 rnd(time(0));

	int T;cin >> C >> T;
	while (T--) solve();

//	cerr << "\ntime used: " << 1.0 * clock() / CLOCKS_PER_SEC * 1000.0 << " ms\n";
//	cerr << "memory used: " << 1.0 * abs(&ST - &ED) / 1024.0 / 1024.0 << " MB"; 
	return 0;
}
