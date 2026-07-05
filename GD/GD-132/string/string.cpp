#include<bits/stdc++.h>
//#define int long long
using namespace std;
int c, T;
int n, k;
string s;
string now;
bool check(int l) {
	string x;
	int cnt = 0;
	for(int i = 0; i < l; i++) {
		x = "";
		for(int j = i; j < l; j++) {
			x.push_back(now[j]);
			if(x < s) ++cnt;
			else break;
		}
	}
//	cout << cnt << endl;
	if(cnt == k) return true;
	else return false;
}
bool flag;
void dfs(int l, int t) {
	if(flag) return ;
	if(t >= l) {
		bool flag2;
		for(int i = 0; i <= l - n; i++) {
			flag2 = true;
			for(int j = 0; j < n; j++) {
				if(now[i + j] != s[j]) {
					flag2 = false;
					break;
				}
			}
			if(flag2) break;
		}
//		cout << now[0];
//		if(flag2) cout << "!!!    " << now << endl;
		if(check(l) && flag2) {
			flag = true;
			cout << now << endl;
		}
		return ;
	}
	now.push_back('1');
	now[t] = '1';
	dfs(l, t + 1);
	now[t] = '0';
	dfs(l, t + 1);
	now.pop_back();
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--) {
		cin >> n >> k;
		cin >> s;
		if(c <= 3) {
			flag = false;
			for(int i = s.length(); i <= 15; i++) {
				dfs(i, 0);
				if(flag) break;
			}
			if(!flag) cout << "Impossible" << endl;
		} else if(c <= 6) {
			
		}
	}
	return 0;
}

//×·ÒäÉúÈÕ¿ìÀÖ£¡
//rp++;
//_liangyi2e8_ NB

