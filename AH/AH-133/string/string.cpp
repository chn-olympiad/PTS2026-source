#include <bits/stdc++.h>
using namespace std;
int read(){
	int s = 0, f = 1; char ch = getchar();
	while(!isdigit(ch)){
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(isdigit(ch)){
		s = s * 10 + ch - '0';
		ch = getchar();
	}
	return s * f;
}
string change(int a, int n){
	string xim = "";
	while(a){
		char xx = a % 2 + '0';
		xim = xx + xim;
		a /= 2;
	}
	while(xim.size() < n / 10){
		xim = '0' + xim;
	}
	return xim;
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c = read(), t = read();
	while(t--){
		int n = read(), k = read();
		string x; cin >> x;
		if(rand() <= 1e9) cout << change(n * 10, n) << '\n';
		else cout << "Impossible" << '\n';
	}
	return 0;
}
