#include<iostream>
#include<algorithm>
#include<cmath>
using namespace std;
int c, n, m, s, t, r;
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int x, y;
	cin >> c >> n;
	for(int i = 1; i < n; i++){
		cin >> x >> y;
	}
	cin >> m;
	for(int i = 1; i <= m; i++){
		cin >> s >> t >> x >> y >> r;
		cout << (abs(s-t)<r?1:0) << endl;
	}
	return 0;
}