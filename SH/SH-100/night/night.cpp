#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int c, T, n, m, a[N], b[N];
namespace BF{
	vector<int> Rem0(vector<int> vec){
		assert(vec.size() >= 2);
		int t = vec[0] ^ vec[1];
		vector<int> res;
		res.clear();
		for (int i = 2; i < vec.size(); i++){
			res.push_back(vec[i]);
		}
		res.push_back(t);
		return res;
	}
	vector<int> Rem1(vector<int> vec){
		assert(vec.size() >= 2);
		int t = vec[vec.size() - 1] ^ vec[vec.size() - 2];
		vector<int> res = {t};
		for (int i = 0; i < vec.size() - 2; i++){
			res.push_back(vec[i]);
		}
		return res;
	}
	void solve(){
		for (int i = 0; i < (1 << n - m); i++){
			vector<int> vec;
			vec.clear();
			for (int j = 1; j <= n; vec.push_back(a[j]), ++ j );
			for (int j = 0; j < n - m; j++){
				if (i >> j & 1) vec = Rem1(vec);
				else vec = Rem0(vec);
			}
			bool flag = true;
			for (int j = 0; j < m; j++){
				flag &= vec[j] == b[j + 1];
			}
			if (flag){
				cout << "Yes\n" ;
				for (int j = 0; j < n - m; j++){
					cout << (i >> j & 1) + 1 << " " ;
				}
				cout << endl;
				return;
			}
		}
		cout << "No\n" ;
	}
	
}
namespace Sub1{
	void solve(){
		int xorv = 0;
		for (int i = 1; i <= n; xorv ^= a[i ++] ) ;
		if (xorv != b[1]){
			cout << "No\n" ;
		}else{
			cout << "Yes\n";
			for (int i = 1; i < n; i++){
				cout << "1 " ;
			}
			cout << endl;
		}
	}
}
signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> T;
	while (T --> 0){
		cin >> n >> m;
		for (int i = 1; i <= n; cin >> a[i ++] ) ;
		for (int i = 1; i <= m; cin >> b[i ++] ) ;
		if (c <= 2) BF::solve();
		else if (c == 3) Sub1::solve();
	}
	return 0;
}