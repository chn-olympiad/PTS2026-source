#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

inline ll read(){
	ll res = 0, sgn = 1;
	char c = getchar();
	if(c == '-'){
		sgn = -1;
		c = getchar();
	}
	while(isdigit(c)){
		res = res * 10 + (c - '0');
		c = getchar();
	}
	return res * sgn;
}

bool f = 0;
int c, t, n, m;
int a[900], b[300];
int l, r;
vector <int> ans, tmp;

void dfs(int step){
	if(f) return;
	if(step > n - m){
		bool flag = 1;
		int i;
		for(i = l; i <= r; i ++)
			if(a[i] != b[i - l + 1]){flag = 0; break;}
		if(flag) f = 1, tmp = ans;
		return;
	}
	int tmpx = a[l], tmpy = a[l + 1];
	a[++ r] = a[l] ^ a[l + 1];
	l += 2;
	ans.push_back(1);
	dfs(step + 1);
	a[r --] = 0;
	l -= 2;
	ans.pop_back();
	a[l] = tmpx, a[l + 1] = tmpy;
	tmpx = a[r], tmpy = a[r - 1];
	a[-- l] = a[r] ^ a[r - 1];
	r -= 2;
	ans.push_back(2);
	dfs(step + 1);
	a[l ++] = 0;
	r += 2;
	a[r] = tmpx, a[r - 1] = tmpy;
	ans.pop_back();
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	c = read(),t = read();
	while(t --){
		f = 0;
		n = read(), m = read();
		l = 301, r = n + 300;
		for(int i = 301; i <= n + 300; i ++) 
			a[i] = read();
		for(int i = 1; i <= m; i ++)
			b[i] = read();
		dfs(1);
		if(f){
			cout << "Yes\n";
			for(auto i : tmp) cout << i << ' ';
			cout << '\n';
		}
		else cout << "No\n";
	}
	return 0;
}
//Win@2026SX_Day1#AK!
