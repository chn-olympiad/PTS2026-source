#include<bits/stdc++.h>
#define endl '\n'
#define MSOD

using namespace std;
using ll = long long;

constexpr ll N = 5e3 + 5, M = 998244353;

int n, k;
string s, t;
vector<string> ok;
inline void solve() {
	cin>>n>>k>>s;
	for(int len = n ; len <= 15 ; len ++) {
		for(int S = 0 ; S < (1 << len) ; S ++) {
			string ss;
			for(int i = 0 ; i < len ; i ++) {
				ss += ((S & (1 << i)) ? '1' : '0');
			}
			bool ok = false;
			for(int i = 0 ; i + n - 1 < len ; i ++) {
				if(ss.substr(i, n) == s) {ok = true;break;}
			}
			if(!ok) {continue;}
			int cnt = 0;
			for(int i = 0 ; i < len ; i ++) {
				for(int j = 1 ; i + j - 1 < len ; j ++) {
					if(ss.substr(i, j) < s) {
						cnt ++;
					}
				}
			}
			if(cnt == k) {
				cout<<ss<<endl;
				return;
			}
		}
	}
	cout<<"Impossible"<<endl;
	return;
}
signed main() {
	ios::sync_with_stdio(false), cout.tie(0), cin.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int TC = 1;
#ifdef MSOD
	cin>>TC>>TC;
#endif
	while(TC --) {solve();}
	return 0;
}
