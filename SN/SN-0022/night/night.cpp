#include<iostream>
#include<algorithm>
#include<cstring>
using namespace std;
const int N = 700;
int c, t, n, m;
bool cor;
int a[N], b[N];
void check(int l, int r, string s){
	int i, j;
	for(j = 1, i = l; i <= r; i++, j++){
		if(b[j] != a[i])
			return;
	}
	cor = 1;
	cout << "Yes\n";
	for(i = 0; i < n-m; i++)
		cout << s[i] << ' ';
	cout << "\n";
}
void dfs(int d, int l, int r, string s)
{
	int tmp;
	if(cor)
		return;
	if(d == n-m){
		check(l, r, s);
		return;
	}
	//1
	tmp = a[r+1];
	a[r+1] = a[l]^a[l+1];
	dfs(d+1, l+2, r+1, s+"1");
	a[r+1] = tmp;
	//2
	tmp = a[l-1];
	a[l-1] = a[r]^a[r-1];
	dfs(d+1, l-1, r-2, s+"2");
	a[l-1] = tmp;
}
void init(){
	memset(a, 0, sizeof(a));
	memset(b, 0, sizeof(b));
}
void solve(){
	int i;
	cor = 0;
	cin >> n >> m;
	for(i = 1; i <= n; i++)
		cin >> a[i+n];
	for(i = 1; i <= m; i++)
		cin >> b[i];
	if(m == 1){
		int tmp = 0;
		for(i = 1+n; i <= n+n; i++)
			tmp ^= a[i];
		if(tmp == b[m]){
			cout << "Yes\n";
			for(i = 1; i <= n-m; i++)
				cout << '1' << ' ';
			cout << '\n';
		}
		else
			cout << "No\n";
		return;
	}
	dfs(0, 1+n, n+n, "");
	if(!cor)
		cout << "No\n";
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while(t--){
		solve();
	}
	return 0;
}
