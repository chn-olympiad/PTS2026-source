#include <bits/stdc++.h>
using namespace std;
const int inf = 1e9+10;
const int mxn = 205, mxk = 3010;
int Sub, n, k;
char a[mxn];
namespace Sub0{
	int m;
	char b[mxn];
	bool chk(int len){
		int i, j, cnt = 0;
		for(i = 1; i <= len; i++){
			for(j = i; j <= len && j - i + 1 <= n; j++){
				if(b[j] < a[j - i + 1]){
					cnt += len - j + 1;
					break;
				}else if(b[j] > a[j - i + 1]){
					break;
				}else if(j - i + 1 < n){
					cnt++;
				}
			}
		}
		return cnt == k;
	}
	void solve(){
		int i, j, p;
		for(m = 0; n + m <= 15; m++){
			for(i = 0; i <= m; i++){
				for(j = 0; j < 1 << m; j++){
					for(p = 0; p < i; p++){
						b[p + 1] = (j >> p & 1) + '0';
					}
					for(p = 1; p <= n; p++){
						b[p + i] = a[p];
					}
					for(p = i; p < m; p++){
						b[p + n + 1] = (j >> p & 1) + '0';
					}
					if(chk(n + m)){
//						printf("%d %d %d\n", m, i, j);//
						for(i = 1; i <= n + m; i++){
							printf("%c", b[i]);
						}
						printf("\n");
						return;
					}
				}
			}
		}
		printf("Impossible\n");
	}
}
namespace Sub1{
	int c[mxk << 1], f[mxk << 1], g[mxk << 1];
	bool solve(){
		int i, j;
		for(i = 1; i <= n; i++){
			if(a[i] != '0') return false;
		}
		if(n <= 1 || k < (n * (n + 1) >> 1) - 1){
			printf("Impossible\n"); return true;
		}
		for(i = 1; i < n; i++){
			c[i] = i * (i + 1) >> 1;
		}
		for(1; i <= k; i++){
			c[i] = (n * (n + 1) >> 1) - 1 + (i - n) * (n - 1);
		}
		for(i = 0; i <= k; i++) f[i] = inf;
		for(i = n; i <= k && c[i] <= k; i++){
			f[c[i]] = i; g[c[i]] = i;
		}
		for(i = 1; i <= k; i++){
			if(f[i] > k << 1) continue;
			for(j = 1; j <= k && i + c[j] <= k; j++){
				if(f[i] + j + 1 < f[i + c[j]]){
					f[i + c[j]] = f[i] + j + 1;
					g[i + c[j]] = j;
				}
			}
//			printf("f %d %d %d\n", i, f[i], g[i]);
		}
		for(i = k; i > 0; i -= c[g[i]]){
			j = g[i];
//			printf("%d %d %d\n", i, j, f[i]);
			while(j--) printf("0");
			if(i > c[g[i]]) printf("1");
//			system("pause");//
		}
		printf("\n");
		return true;
	}
}
//namespace Sub2{
//	bool solve(){
//		int i;
//		for(i = 1; i <= n; i++){
//			if(a[i] != '1') return false;
//		}
//		
//		return true;
//	}
//}
void solve(){
	scanf("%d%d %s", &n, &k, a + 1);
//	Sub1::solve();//
	if(Sub1::solve()) return;
	Sub0::solve();
//	if(n <= 15 && k <= 200){
//		Sub0::solve();
//	}
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int t = 1;
	scanf("%d%d", &Sub, &t);
	while(t--) solve();
	return 0;
}
