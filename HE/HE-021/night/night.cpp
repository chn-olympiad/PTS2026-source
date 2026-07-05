#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 260;

int C, t, n, m, a[N], b[N], c[N], q[5 * N], hd, tl = -1;

bool check(){
	while(hd <= tl) q[hd] = 0, hd++;
	hd = n + 1, tl = n;
	for(int i = 1;i <= n;i++){
		q[++tl] = a[i];
	}
	for(int i = 1;i <= n - m;i++){
		if(c[i] == 1){
			q[++tl] = q[hd] ^ q[hd + 1];
			q[hd] = q[hd + 1] = 0;
			hd += 2;
		} else {
			q[--hd] = q[tl] ^ q[tl - 1];
			q[tl] = q[tl - 1] = 0;
			tl -= 2;
		}
//		for(int j = hd;j <= tl;j++){
//			cout << q[j] << ' ';
//		}
//		cout << '\n';
	}
	
	for(int i = hd;i <= tl;i++){
		if(q[i] != b[i - hd + 1]) return 0;
	}
	return 1;
}

bool dfs(int x){
	if(x == n - m + 1){
		if(check()){
			return 1;
		}
		return 0;
	}
	c[x] = 1;
	if(dfs(x + 1)) return 1;
	c[x] = 2;
	if(dfs(x + 1)) return 1;
	return 0;
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	
	cin >> C >> t;
	while(t--){
		cin >> n >> m;
		ll sum = 0;
		for(int i = 1;i <= n;i++){
			cin >> a[i];
			sum ^= a[i];
		}
		for(int i = 1;i <= m;i++){
			cin >> b[i];
		}
		if(n == 1){
			if(m > 1) cout << "No\n";
			else if(m == 1 && a[1] != b[1]) cout << "No\n";
			else cout << "Yes\n\n";
		} else if(n <= 16){
			if(dfs(1)){
				cout << "Yes\n";
				for(int i = 1;i <= n - m;i++){
					cout << c[i] << ' ';
				}
				cout << '\n';
			} else {
				cout << "No\n";
			}
		} else if(m == 1){
			if(sum == m){
				cout << "Yes\n";
				for(int i = 1;i < n;i++) cout << "1 ";
				cout << '\n';
			} else {
				cout << "No\n";
			}
		}
		
		
		
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
7 2
3 3 5 6 1 2 8
11 3
*/
