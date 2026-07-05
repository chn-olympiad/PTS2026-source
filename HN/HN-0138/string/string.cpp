#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <string>
using namespace std;
typedef long long ll;
ll n,m,ans;
ll a[25],dp[2005][55];
string s,ANS;
pair<ll,ll> pre[2005][55];

bool check(ll l,ll r){
	for(int i = l;i <= min(r,l + n - 1);i++){
		if(a[i] > s[i - l + 1] - '0') return 0;
		if(a[i] < s[i - l + 1] - '0') return 1;
	}
	return (r - l + 1 < n);
}

bool check(ll l){
	ll r = l + n - 1;
	for(int i = l;i <= r;i++){
		if(a[i] != s[i - l + 1] - '0') return 0;
	}
	return 1;
}

void dfs(ll step){
	// cout << step << " ";
	// for(int i = 1;i <= step;i++){
	// 	cout << a[i];
	// }
	// cout << "\n";
	if(ans == 1) return ;
	ll tmp = 0;
	for(int i = 1;i <= step;i++){
		for(int j = i;j <= step;j++){
			if(check(i,j)){
				tmp++;
			}
		}
	}
	bool F = 0;
	for(int i = 1;i <= step - n + 1;i++){
		if(check(i)){
			F = 1;
			break;
		}
	}
	if(tmp == m && F){
		string tmp = "";
		for(int i = 1;i <= step;i++){
			tmp += char(a[i] + '0');
		}
		if(ans == 0 || ANS.size() > tmp.size()) ANS = tmp;
		ans = 1;
		return ;
	}
	if(tmp > m || step >= 15) return ;
	for(int i = 0;i <= 1;i++){
		a[step + 1] = i;
		dfs(step + 1);
	}
	return ;
}

void solveA(){
	ans = 0;
	ANS = "";
	cin >> n >> m >> s;
	s = '#' + s;
	dfs(0);
	if(ans == 0) cout << "Impossible\n";
	else cout << ANS << "\n";
	return ;
}

void solveB(){
	cin >> n >> m >> s;
	if(n == 1 || n * (n + 1) / 2 - 1 > m){
		cout << "Impossible\n";
		return ;
	}
	m -= n * (n + 1) / 2 - 1;
	for(int i = 0;i <= m + 1;i++){
		for(int j = 0;j <= n;j++){
			dp[i][j] = 1e18;
			pre[i][j] = {0,0};
		}
	}
	dp[m][n - 1] = n;
	for(int i = m;i >= 0;i--){
		for(int j = n - 1;j >= 0;j--){
			if(dp[i][j] == 1e18) continue;
			if(dp[i][0] > dp[i][j] + 1){
				pre[i][0] = {i,j};
				dp[i][0] = dp[i][j] + 1;
			}
			if(i >= min(n - 1,j + 1ll) && dp[i - min(n - 1,j + 1ll)][min(n - 1,j + 1ll)] > dp[i][j] + 1){
				pre[i - min(n - 1,j + 1ll)][min(n - 1,j + 1ll)] = {i,j};
				dp[i - min(n - 1,j + 1ll)][min(n - 1,j + 1ll)] = dp[i][j] + 1;
			}
		}
	}
	// for(int i = 0;i <= m;i++){
	// 	for(int j = 0;j < n;j++){
	// 		cout << dp[i][j] << " ";
	// 	}
	// 	cout << "\n";
	// }
	ll mn = 1e18;
	pair<ll,ll> pos;
	for(int i = 0;i < n;i++){
		if(mn > dp[0][i]){
			mn = dp[0][i];
			pos = {0,i};
		}
	}
	if(mn == 1e18){
		cout << "Impossible\n";
		return ;
	}
	cout << s;
	for(int i = n + 1;i <= mn;i++){
		if(pos.second == 0){
			cout << "1";
		}else{
			cout << "0";
		}
		// cout << pos.first << " " << pos.second << "\n";
		pos = pre[pos.first][pos.second];
	}
	cout << "\n";
	return;
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	ll id,T;
	cin >> id >> T;
	if(0 <= id && id <= 3){
		while(T--) solveA();
	}
	if(4 <= id && id <= 6){
		while(T--) solveB();
	}
	// if(7 <= id && id <= 9){
	// 	while(T--) solveC();
	// }
	// if(10 <= id && id <= 12){
	// 	while(T--) solveD();
	// }
	return 0;
}
