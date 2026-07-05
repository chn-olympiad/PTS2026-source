#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn = 250 + 50;

int c, T, n, m, a[maxn], b[maxn], f[maxn][maxn][2], pre[maxn][maxn][2], sm[maxn];

void solve1(){
	deque<int> q;
	for(int s = 0; s < (1 << (n - m)); s++){
		while(!q.empty()) q.pop_front();
		for(int i = 1; i <= n; i++) q.push_back(a[i]);
		for(int i = 0; i < n - m; i++){
			if((s >> i) & 1){
				int x = q.back(); q.pop_back();
				int y = q.back(); q.pop_back();
				q.push_front(x ^ y);
			} else {
				int x = q.front(); q.pop_front();
				int y = q.front(); q.pop_front();
				q.push_back(x ^ y);
			}
		} 
		int id = 0, flag = 1;
		for(int i : q) if(b[++id] != i) flag = 0;
		if(flag){
			cout << "Yes\n";
			for(int i = 0; i < n - m; i++){
				cout << ((s >> i) & 1) + 1;
				if(i != n - m - 1) cout << ' ';
			}
			return cout << '\n', void();
		}
	}
	cout << "No\n";
}

void solve2(){
	int x = 0;
	for(int i = 1; i <= n; i++) x ^= a[i];
	if(x == b[1]){
		cout << "Yes\n";
		for(int i = 1; i <= n - m; i++) cout << "1 ";
		cout << '\n';
	} else cout << "No\n";
}

void solve3(){
	if(n == m){
		int flag = 1;
		for(int i = 1; i <= n; i++) flag &= a[i] == b[i];
		if(flag) cout << "Yes\n\n";
		else cout << "No\n";
		return ;
	}
	for(int i = 0; i <= n; i++) for(int j = 0; j <= n; j++) for(int o : {0, 1}) f[i][j][o] = pre[i][j][0] = 0;
	f[1][0][0] = 1, f[0][1][1] = 1;
	for(int i = 0; i < n; i++){
		for(int l = 0; l <= i; l++){
			int r = i - l;
			if(f[l][r][0]){
//				cerr << l << ' ' << r << ' ' << 0 << endl;
				if(r && l + 2 <= n) f[l + 2][r - 1][0] = 1, pre[l + 2][r - 1][0] = 1;
				if(l && r + 2 <= n) f[l - 1][r + 2][0] = 1, pre[l - 1][r + 2][0] = 2; 
			} 
			if(f[l][r][1]){
				if(r && l + 2 <= n) f[l + 2][r - 1][1] = 1, pre[l + 2][r - 1][1] = 1;
				if(l && r + 2 <= n) f[l - 1][r + 2][1] = 1, pre[l - 1][r + 2][1] = 2;
			}		
		}
	}
	for(int i = 1; i <= n; i++) sm[i] = sm[i - 1] ^ a[i];
	if(sm[n] != (b[1] ^ b[2])) return cout << "No\n", void();
	
//	cerr << endl << f[31][0][0] << ' ' << f[31][0][1] << endl;
	for(int l = 1; l <= n; l++){
		for(int r = l; r <= n; r++){
			int i = l - 1, j = n - r;
			int x = sm[r] ^ sm[l - 1] ^ sm[n];
//			if(l == 32 && r == n) cerr << f[i][j][0] << ' ' << x << endl;
			if(f[i][j][0] && (x == b[1] || x == b[2]) && (f[0][r - l + 1][0] || f[0][r - l + 1][1])){
				cout << "Yes\n";
				for(int k = 0; k < n - m; k++){
					cout << 1 << ' ';
				}
				cout << '\n';
				return ;
			}
			if(f[i][j][1] && (x == b[1] || x == b[2]) && (f[r - l + 1][0][0] || f[r - l + 1][0][1])){
				cout << "Yes\n";
				for(int k = 0; k < n - m; k++){
					cout << 1 << ' ';
				}
				cout << '\n';
				return ;
			}
		}
	}
	cout << "No\n";
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
//freopen("D:\\day1\\day1\\night\\night3.in", "r", stdin);
//freopen("D:\\day1\\day1\\night\\data.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> T;
	while(T--){
		cin >> n >> m;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= m; i++) cin >> b[i];
		if(c = 2) solve1();
		else if(c == 3) solve2();
		else solve3();	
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

Yes


0 1
50 2
389498151 1001573511 402420860 232898703 574671107 458070308 193331859 160930804 490761346 249476507 365625839 312483969 719115069 797769384 724710756 949737717 281813882 741898872 443561873 694697837 519860273 36576334 740578252 456683863 980680141 809769863 432313633 237071645 880772654 524729015 720569055 898534630 503687478 38230499 43001017 56263116 1001218313 1064187628 230681693 264693300 45846668 444474258 863585659 1064048230 714641967 1021750120 759507924 366358776 773176328 203600423
934474570 917915789

Yes
2
Yes
1 1
No
Yes
2 1 2 1 1

*/

