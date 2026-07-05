#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
vector<int> e[N];

int read(){
	int s = 0, f = 1; char ch = getchar();
	while(!isdigit(ch){
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(isdigit(ch)){
		s = s * 10 + ch - '0';
		ch = getchar();
	}
	return s * f;
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c = read();
	int n = read();
	for(int i = 1; i <= n-1; i++){
		int u, v;
		u = read();
		v = read();
		e[
	}
	int m; cin >> m;
	while(m--){
		int s, t, x, y, r;
		s = read(), t = read();
		x = read(), y = read();
		r = read();
		cout << s + t + x - y - r << '\n';
	}
	return 0;
}
