#include <bits/stdc++.h>
using namespace std;
int a[80], b[80], c[80];
int way[80];
int n, m;
int orz = 0;
void dfs(int q){
	if(orz == 1) return;
	if(q == n - m){
		
		for(int i = 1; i <= n; i++){
			c[i + n - m] = a[i];
		}
		
		int l = n - m + 1, r = n - m + n; 
		for(int i = 1; i <= n - m; i++){

			if(way[i] == 1){
				r++;
				c[r] = c[l] ^ c[l+1];
				l += 2;
			}else{
				l--;
				c[l] = c[r] ^ c[r-1];
				r -= 2;
			}

		}
		int flag  = 1;
		for(int i = l; i <= r; i++){
			if(c[i] != b[i - l + 1]){
				flag = 0;
			}
		}
		if(flag){
			cout << "Yes\n";
			for(int i = 1; i <= n - m; i++){
				cout << way[i] << " ";
			}
			cout << "\n";
			orz = 1;
		}
		return;
	}	
	way[q + 1] = 1;
	dfs(q+1);
	way[q + 1] = 2;
	dfs(q+1);
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(0);
	std::ios::sync_with_stdio(0);
	int c, t;
	cin >> c >> t;
	while(t--){
		
		cin >> n >> m;
		orz = 0;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int j = 1; j <= m; j++) cin >> b[j];
		if(m == 1){
			int x = 0;
			for(int i = 1; i <= n; i++){
				x = x ^ a[i];
			}
			if(x == b[1]){
				cout << "Yes\n";
				for(int i = 1; i <= n-1; i++)cout << 1 <<" ";
				cout << "\n";
			} else{
				cout << "No\n";
			}
			continue;
		}		
		dfs(0);
		if(!orz) cout << "No\n";
	}

	return 0;
}
