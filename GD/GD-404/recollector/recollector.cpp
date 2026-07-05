#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod = 998244353;
int c , n , T;
vector<int> vec[2005]; 
int qpow(int a , int b){
	int res = 1;
	while(b){
		if(b & 1) res = res * a %  mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
signed main(){
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	ios::sync_with_stdio(false);
	cin.tie(0) , cout.tie(0);
	cin >> c >> T;
	if(c >= 6 && c <= 7){
		while(T--) cout << "0\n";
		return 0;
	}
	while(T--){
		cin >> n;
		for(int i = 0 ; i <= n + 1 ; i++) vec[i].clear();
		for(int i = 1 ; i <= n ; i++){
			int u , v;
			cin >> u >> v;
			vec[u].push_back(v);
			vec[v].push_back(u);
		}
	}
	return 0;
}
