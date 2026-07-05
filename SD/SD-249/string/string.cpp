#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 5010, mod = 998244353;

int n, k;
char a[MAXN], b[MAXN];

bool flag ;

bool check(int len){
	for(int i = 1; i <= len; i++){
		for(int j = i; j <= len; j++){
			if(n != j-i+1) continue;
			int p1 = i, p2 = 1;
			bool bok = true;
			for(; p1 <= j && p2 <= n; p1++, p2++){
				if(b[p1] != a[p2])
					bok = false;
			}
//			cout << i << ' ' << j << "   " << bok << endl;;
			if(bok)
				return true;
		}
	}
	return false;
}

void dfs(int len, int id){
	if(flag) return ;
	if(id == len){
		int cnt = 0;
//		cout << "debug : ";
//		for(int i = 1; i <= len; i++)
//			cout << b[i];
//		cout << endl;
		for(int i = 1; i <= len; i++){
			for(int j = i; j <= len; j++){
				int p1 = i, p2 = 1;
				bool bok = false;
				for(; p1 <= j && p2 <= n; p1++, p2++){
					if(b[p1] != a[p2]){
						if(b[p1] < a[p2]){
							bok = true;
							break;
						}
					}else {
						if(p1 == j && p2 < n){
							bok = true;
//							p2++;
//							for(; p2 <= n; p2++)
//								if(a[p2] == '1'){
//									bok = true;
//									break;
//								}
						}
					}
				}
				if(bok) cnt++;
			}
		}
//		cout << cnt << endl;
		if(cnt == k){
			if(!check(len)) return ;
//			cout << "Ans : ";
			for(int i = 1; i <= len; i++)
				cout << b[i] ;
			cout << endl;
			flag = true;
		}
		return ;
	}
	b[id+1] = '0';
	dfs(len, id+1);
	b[id+1] = '1';
	dfs(len, id+1);
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios :: sync_with_stdio(0);
	int c, _;
	cin >> c >> _;
	if(c <= 3){
		while(_--){
			cin >> n >> k;
			flag = false;
			for(int i = 1; i <= n; i++)
				cin >> a[i];
			int az = 0;
			for(int i = n; i <= 15 && !flag; i++){
				dfs(i, 0);
				if(flag) az = i;
			}
			if(!flag) puts("Impossible");
			else {
//				cout << "Ans : " ;
//				for(int i = 1; i <= az; i++)
//					cout << b[i] ;
//				cout << endl;
			}
		}
	}
		
	return 0;
}
