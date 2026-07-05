#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define debug(x) cerr << #x << " " << x << endl;
inline int read() {
	int x = 0, f = 1; char ch = getchar();
	while (ch < '0' || ch > '9') {if (ch == '-') f = -1; ch = getchar();}
	while (ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void solve() {
    
}
int main() {
//	wtf name = industry
//	freopen("industry.in", "r", stdin);
//	freopen("industry.out", "w", stdout);
	int T = 1, c = 0;
//	c = read(), T = read();
	while (T--) solve();
	return 0;
}

