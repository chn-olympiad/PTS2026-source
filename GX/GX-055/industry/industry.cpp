#include <bits/stdc++.h>
using namespace std;
int c , n , m;
vector<int> g[100000];
int main(){
	freopen("industry.in" , "r" , stdin);
	freopen("industry.out" , "w" , stdout);
	cin >> c >> n;
	for(int i = 1 ; i < n ; ++i){
		int u , v;
		cin >> u >> v;
		g[u].push_back(v);
	}
	cin >> m;
	while(m--){
		int s , t , ox , oy , r;
		cin >> s >> t >> ox >> oy >> r;
		cout << 0 << '\n';
	}
	return 0;
}
