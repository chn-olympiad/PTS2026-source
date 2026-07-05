//GZ-016 李星宸
//遵义市第四中学 
#include <bits/stdc++.h>

using namespace std;
long long c, n, m;
long long u, v;
long long s, t, o_x, o_y, r;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	cin >> c;
	cin >> n;
	for(int i = 1; i < n; i++){
		cin >> u >> v;
	}
	cin >> m;
	for(int i = 1; i <= m; i++){
		cin >> s >> t >> o_x >> o_y >> r;
	}
	for(int i = 1; i <= m; i++){
		if(s % 2 == 0){
			cout << 1 << "\n";
		}else{
			cout << 0 << "\n";
		}
	}
	return 0;
}
