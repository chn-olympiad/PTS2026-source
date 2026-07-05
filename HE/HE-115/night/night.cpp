#include <iostream>
using namespace std;

const int MXN = 255;
int c, t, n, m, a[MXN], b[MXN];
int nima, nimb;

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout); 
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> c >> t;
	while (t--){
		nima = nimb = 0;
		cin >> n >> m;
		for (int i = 1; i <= n; i += 1){
			cin >> a[i];
			nima ^= a[i];
		}
		for (int i = 1; i <= m; i += 1){
			cin >> b[i];
			nimb ^= b[i];
		}
		if (nima == nimb){
			cout << "Yes\n";
			for (int i = 1; i <= n - m; i += 1)
				cout << "1 ";
			cout << '\n';
		}else cout << "No\n";
	}
	
	return 0;
} 


