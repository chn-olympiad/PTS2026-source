#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int maxn = 205;
const int inf = 1e9 + 7;
char ch[maxn];
bool ans, vis[maxn];
int n, k;
bool check(int h){
	int cnt = 0;
	for(int i = 1;i <= h;i++){
		int st = i, st1 = 1;
		while(st1 <= n && vis[st] == ch[st1] - '0') st++, st1++;
		if(st1 > n) cnt += n - 1;
		else if(vis[st] < ch[st1] - '0') cnt += h - i + 1;
		else cnt += st1 - 1;
//		cout << i << ' ' << cnt << endl;
	}
//	cout << cnt << endl;
	return cnt == k;
}
void dfs(int x, int h, int p, int len){
	if(x == h){
		for(int i = 1, j = h;i <= n;i++, j++) vis[j] = ch[i] - '0';
		x = p;
	}
	if(ans) return ;
	if(x > len){
//		for(int i = 1;i <= len;i++) cout << vis[i];
//		cout << endl;
		if(check(len)){
			ans = 1;
			for(int i = 1;i <= len;i++) cout << vis[i];
		}
		return ;
	}
	vis[x] = 1;
	dfs(x + 1, h, p, len);
	vis[x] = 0;
	dfs(x + 1, h, p, len);
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int id, t;
	cin >> id >> t;
	while(t--){
		if(id <= 3){
			ans = 0;
			cin >> n >> k;
			for(int i = 1;i <= n;i++) cin >> ch[i];
			for(int i = n;i <= 15;i++){
				for(int j = 1;j + n - 1 <= i;j++){
					for(int k = 1;k <= i;k++) vis[k] = 0;
					dfs(1, j, j + n, i);
					if(ans) break;
				}
				if(ans) break;
			}
			if(ans == 0) cout << "Impossible";
			cout << endl;
		}else if(id <= 6){
			cin >> n >> k;
			for(int i = 1;i <= n;i++) cin >> ch[i];
			k -= n * (n + 1) / 2;
			k++;
			if(k < 0) cout << "Impossible";
			else{
				for(int i = 1;i <= n;i++) cout << 0;
				int mm = 0, p = inf, d = 0;
				int f = k;
				while(k >= n - 1){
					k -= n - 1;
//					cout << 0;
					mm++;
					int k1 = k, z = mm;	
					for(int i = n - 1;i >= 1;i--){
						while(k >= i * (i + 1) / 2){
							k -= i * (i + 1) / 2;
							mm += i + 1;
//							cout << 1;
//							for(int j = 1;j <= i;j++) cout << 0;
						}
					}
					if(k == 0){
						if(mm < p) p = mm, d = z;
					}
					mm = z;
					k = k1;
				}
				k = f, mm = 0;
				while(k >= n - 1){
					k -= n - 1;
					cout << 0;
					mm++;
					if(mm == d){
						for(int i = n - 1;i >= 1;i--){
							while(k >= i * (i + 1) / 2){
								k -= i * (i + 1) / 2;
//								mm += i + 1;
								cout << 1;
								for(int j = 1;j <= i;j++) cout << 0;
							}
						}
					}
				}
			}
			cout << endl;
//			cout << k << endl;
		}else if(id <= 9){
			cin >> n >> k;
			for(int i = 1;i <= n;i++) cin >> ch[i];
			k -= n * (n + 1) / 2 - 1;
			if(k < 0) cout << "Impossible";
			else{
				
			} 
		}
	}
	return 0;
}
/*

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 1
3 9
101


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



*/
