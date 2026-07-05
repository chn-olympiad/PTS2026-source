#include <bits/stdc++.h>
#define fi first
#define se second
#define pii pair<int,int>
using namespace std;
const int N = 255;

int n,m,id;
int a[N],b[N];
int suma,sumb;
int op[N],flag;
deque<int> d;
int c[N];
void check(){
	while (!d.empty()) d.pop_back();
	for (int i = 1;i <= n;i++) d.push_back(a[i]);
	for (int i = 1;i <= n - m;i++){
		if (op[i] == 1){
			int tp1 = d.front();d.pop_front();
			int tp2 = d.front();d.pop_front();
			d.push_back(tp1 ^ tp2);
		}else{
			int bk1 = d.back();d.pop_back();
			int bk2 = d.back();d.pop_back();
			d.push_front(bk1 ^ bk2);
		}
	}
	for (int i = 1;i <= m;i++){
		c[i] = d.front();d.pop_front();
		if (c[i] != b[i]) return;
	}flag = 1;
	cout << "Yes\n";
	for (int i = 1;i <= n - m;i++) cout << op[i] << " ";
	cout << "\n";
}
void dfs(int step){
	if (flag) return;
	if (step == n - m + 1) return check();
	op[step] = 1;dfs(step + 1);op[step] = 2;dfs(step + 1);
}
int cntt1[30],cntt2[N];
void solve(){
	cin >> n >> m;suma = sumb = 0;
	for (int i = 1;i <= n;i++) cin >> a[i],suma ^= a[i];
	for (int i = 1;i <= m;i++) cin >> b[i],sumb ^= b[i];
	if (suma != sumb){cout << "No\n";return;}
	if (n == m){cout << "Yes\n\n";return;}
	if (m == 1){
		cout << "Yes\n";
		for (int i = 1;i < n;i++){cout << 1 << " ";}cout << "\n";
		return;
	}
	if (n <= 16){
		flag = 0;dfs(1);
		if (!flag) cout << "No\n";
		return;
	}memset(cntt1,0,sizeof(cntt1));
	memset(cntt2,0,sizeof(cntt2));
	for (int i = 1;i <= n;i++)
		for (int j = 0;j < 30;j++)
			if ((a[i] >> j) & 1) cntt1[j]++;
	for (int i = 1;i <= m;i++)
		for (int j = 0;j < 30;j++)
			if ((b[i] >> j) & 1) cntt2[j]++;
	for (int i = 0;i < 30;i++) if (cntt1[i] < cntt2[i]){cout << "No\n";return;}
	cout << "Yes\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T;cin >> id >> T;while (T--) solve();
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
*/ 
