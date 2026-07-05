#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e6 + 5;
int c, T, a[N], b[N];
int n, m;
signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		cin >> n >> m;
		int ins = 0; 
		for(int i = 1; i <= n; i++){
			cin >> a[i];
			ins ^= a[i];
		}
		for(int i = 1; i <= m; i++)cin >> b[i];
		if(m == 1){
			if(ins != b[1])puts("No");
			else{
				puts("Yes");
				for(int i = 1; i <= n - 1; i++)cout << 1; 
			}
		}
		else puts("No");
	}
	return 0;
}