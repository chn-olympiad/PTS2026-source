/*
bro you are good
just do it
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long
#define L(i,j,k) for(int i = (j);i <= (k);++i)
#define R(i,j,k) for(int i = (j);i >= (k);--i)
const int T = 2e3+10;
int n,m,op;
string s;
void solve() {

}
int dp[T];
int pre[T];
int vw[T],val[T];
int g(int x) {
	if(x < n) return x*(x-1)/2;
	return n*(n-1)/2+(x-n)*(n-1);
}
bool cmp(int a,int b) {
	return a > b;
}
void sol2() {
	cin >> n >> m;
	//50 2000
	cin >> s;
	
	memset(dp,63,sizeof(dp));
	memset(pre,0,sizeof(pre));
	if(m < n*(n-1)/2) {
//		cout << "??\n";
		cout << "Impossible\n";
		return ;
	}
//	cout << g(300) << '\n';
//	cout << m << '\n';
	int xian = m;
	L(i,n,xian) {
		if(g(i) > m) {
			xian = i-1;
			break;
		}
		dp[g(i)] = i;
		pre[g(i)] = i;
	}
//	cout << xian << '\n';
	L(i,1,xian) {
		L(j,g(i),m) {
			if(dp[j] > dp[j-g(i)]+i+1) {
				dp[j] = dp[j-g(i)]+i+1;
				pre[j] = i;
			}
		}
	}
	if(dp[m] >= 3*m) {
		cout << "Impossible\n";
		return ;
	}
	vector<int>v;
	int x = m;
	int cnt = 0;
	while(x) {
		v.push_back(pre[x]);
		x -= g(pre[x]);
		cnt++;
	}
//	cout << g(336) << ' ' << g(4) << ' ' << g(1) << ' ' << g(335) + g(5) + g(2) << '\n';
	sort(v.begin(),v.end(),cmp);
	for(auto a : v) {
//		cout << a << ' ';
		L(i,1,a) cout << 0;
		cnt--;
		if(cnt != 0) cout << 1;
//		cout << "()" << g(a) << "(\n";
	}
	cout << '\n';
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);
	int t;cin >> op >> t;
	if(4 <= op && op <= 6) {
		while(t--)
			sol2();
	}
//	while(t--)
//	solve();
	return 0;
}

