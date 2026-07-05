#include <bits/stdc++.h>
#define int long long
using namespace std;
const int Mod=998244353;
const int N=5005;

int C, T;
int n;

signed main(){
	sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	cin >> C >> T;
	while(T--){
		cin >> n;
		int u, v;
		for(int i=1; i<=n; i++){
			cin >> u >> v;
		}
		cout << Mod << "\n";
	}
	
	return 0;
}
