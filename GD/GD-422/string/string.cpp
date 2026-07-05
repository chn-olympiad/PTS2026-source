#include <bits/stdc++.h>
#define fi first
#define se second
#define pii pair<int,int>
using namespace std;
const int N = 205;

int n,k,id,flag,len;
string s;
int a[N],b[N];
void check(){
	int tmp = 0;
	for (int i = 1;i <= len - n + 1;i++){
		if (tmp) break;
		for (int j = 1,p = i;j <= n;j++,p++) if (a[j] != b[p]) tmp = -1;
		if (tmp == -1) tmp = 0;else tmp = 1;
	}if (!tmp) return;
	int cnt = 0;
	for (int lim = 1;lim <= len;lim++){
		for (int i = 1,j = i + lim - 1;j <= len;i++,j++){
			int cmp = 0;
			for (int p = i,q = 1;p <= j && q <= n;p++,q++){
				if (a[q] == b[p]) continue;
				if (a[q] < b[p]) cmp = -1;else cmp = 1;
				break;
			}if (cmp == 1 || (cmp == 0 && lim < n)) cnt++;
		}
	}
	if (cnt == k){
		flag = 1;
		for (int i = 1;i <= len;i++) cout << b[i];
		cout << "\n";
	}
}
void dfs(int step){
	if (flag) return;
	if (step == len + 1) return check();
	b[step] = 0;dfs(step + 1);b[step] = 1;dfs(step + 1);
}
void solve(){
	cin >> n >> k >> s;s = " " + s;flag = 0;
	for (int i = 1;i <= n;i++) a[i] = s[i] - '0';
	if (1 <= id && id <= 3){
		len = n - 1;while (len <= 16){len++;dfs(1);if (flag) return;}
		if (!flag) cout << "Impossible\n";	
		return;
	}
	else if (4 <= id && id <= 6){
		int cnt = (n + 2) * (n - 1) / 2;
		if (cnt > k) cout << "Impossible\n";
		else{
			int del = k - cnt;
			if (del == 0){
				for (int i = 1;i <= n;i++) cout << 0;cout << "\n";
				return;
			}
			int len = 10000000,id = 0;
			for (int m = n;m <= k;m++){
				int cnt = (2 * m - n + 2) * (n - 1) / 2;
				if (cnt > k) break;
				int sum = m,x = n - 1;
				while (cnt < k){
					sum++;
					while (x * (x + 1) / 2 > k - cnt) x--;
					sum += x;cnt += x * (x + 1) / 2;
				}if (sum < len) len = sum,id = m;
			}
			int cnt = (2 * id - n + 2) * (n - 1) / 2;
			vector<int> ans;for (int i = 1;i <= id;i++) ans.push_back(0);
			int x = n - 1;
			while (cnt < k){
				ans.push_back(1);
				while (x * (x + 1) / 2 > k - cnt) x--;
				cnt += x * (x + 1) / 2;
				for (int i = 1;i <= x;i++) ans.push_back(0);
			}for (int x : ans) cout << x;cout << "\n";
//			cerr << cnt << " " << id << " " << len << "\n";
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T;cin >> id >> T;while (T--) solve();
	return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

4 1
7 2000
0000000
*/
