#include <bits/stdc++.h>
using namespace std;
const int N = 18;
char t[N];
int n,k;
int ans = 0x3f3f3f3f;
char s[N];
char anss[N];
void dfs(int nl){
	if(nl > 15 || nl > ans) return;
	bool ff = 0;

	for(int i = 1; i <= nl - n + 1; i++){
		int flag = 0;
		for(int j = i; j <= i + n - 1 ; j++){
			if(t[j] != s[j - i + 1]){
				flag = 1;
			}
		}
		if(!flag){
			ff = 1;
			break;
		}
	}
	if(ff){
		int qf = 0;
		for(int l = 1; l <= nl; l++){
			for(int r = l; r <= nl; r++){
				int flag = -1;
				for(int i = l; i <= r; i++){
					if(i - l + 1 > n){
						flag = 0;
						break;
					} 
					if(t[i] < s[i - l + 1]){
						flag = 1;
						break;
					} 
					if(t[i] > s[i - l + 1]){
					
						flag = 0;
						break;
					}

				}
				if(flag == -1){

					if(r - l + 1 < n)
						flag = 1; 
					else flag = 0;
				}
				if(flag){
					qf++;
				}
			}
		}
		if(qf == k){
			ans = min(nl, ans);
			for(int i = 1; i <= nl; i++){
				anss[i] = t[i];
			}
		}
	}
	t[nl + 1] = '0';
	dfs(nl + 1);
	t[nl + 1] = '1';
	dfs(nl + 1);
}
int d[12] = {0, 1, 3, 6, 10, 15, 21, 28, 36, 45, 55};
int f[55];
int qq[55][11];

void init(){
	memset(f, 0x3f, sizeof f);
	f[0] = 0;
	f[1] = 2;
	qq[1][1] = 1;
	for(int i = 2; i <= 50; i++){
		int maxx = 0x3f3f3f3f;
		int ass;
		for(int j = 1; d[j] <= i; j++){
			if(f[i - d[j]] + 1 + j < maxx){
				maxx = f[i - d[j]] + 1 + j;
				ass = j;
			}
		}
		f[i] = maxx;
		for(int j = 1; j <= 10; j++){
			qq[i][j] = qq[i-d[ass]][j];
		}
		qq[i][ass]++;
	}	
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(0);
	std::ios::sync_with_stdio(0);
	init();
	int c, T;
	cin >> c >> T;
	while(T--){
		if(c <= 3 ){
			ans = 0x3f3f3f3f;
			cin >> n >> k;
			cin >> s+1;
			dfs(0);
			if(ans == 0x3f3f3f3f) cout << "Impossible" << "\n";
			else{
				for(int i = 1; i <= ans; i++){
					cout << anss[i];
				}
				cout << "\n";
			}
		}else if(c >= 4 && c <= 6){
			cin >> n >> k;
			cin >> s+1;
			int q = n*(n+1)/2-1;
			if(q > k) cout << "Impossible\n";
			else if(q == k){
				for(int i = 1; i <= n; i++){
					cout << 0;
				}
				cout << "\n";
			}else{
				int w = k - q;
				if(w % (n-1) == 0){
					for(int i = 1; i <= n + w / (n-1); i ++){
					
						cout << 0 ; 
					}
					
					cout << "\n";
				}else{
					int y = w %(n-1);
					for(int i = 1; i <= n + w / (n-1); i ++){
						cout << 0 ; 
					}
					for(int i = 1; i <= 10; i++){
						for(int kk = 1; kk <= qq[y][i]; kk++){
							cout << 1;
							for(int k = 1; k <= i; k++){
								cout << 0;
							}					
						}
					}
					cout << "\n";
				}
			}
		}
	}
	return 0;
}
