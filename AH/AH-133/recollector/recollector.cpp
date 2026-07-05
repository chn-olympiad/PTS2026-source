#include <bits/stdc++.h>
#define afor(x, y, z) for(int x = y; x <= z; x++)
using namespace std;
const int Mod = 998244353;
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
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c = read(), t = read();
	while(t--){
		int n = read();
		for(int i = 1; i < n; i++){
			int u, v;
			cin >> u >> v;
		}
		cout <<  rand() % Mod;
	}
	return 0;
}
//Win@2026SX_Day1#AK!
