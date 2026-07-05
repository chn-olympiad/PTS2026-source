#include "starmap.h"
#include <bits/stdc++.h>
const int N = 505;
int n, m, i, j, k, x, y, cnt, ans, f[N][N];
std::vector <int> z[N*N];


//void report(int c){
//	printf("(%d)\n", c);
//}
//void invert(std::vector<int> u){
//	printf("%d %d %d\n", u[0], u[1], u[2]);
//}


void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for(i=0; i<m; i++){
    	x = u[i], y = v[i];
    	f[x][y] = f[y][x] = 1;
	}
	for(i=1; i<=n; i++){
		for(j=i+1; j<=n; j++){
			if(f[i][j]) continue;
			for(k=j+1; k<=n; k++){
				if(f[i][k] || f[j][k]) continue;
				z[++cnt].push_back(i), z[cnt].push_back(j), z[cnt].push_back(k);
				f[i][j] = f[j][i] = f[i][k] = f[k][i] = f[j][k] = f[k][j] = 1;
			}
		}
	}
	for(i=1; i<=n; i++){
		for(k=0, j=1; j<=n; j++){
			if(i==j || f[i][j]) continue;
			if(!k) k = j;
			else{
				z[++cnt].push_back(i), z[cnt].push_back(j), z[cnt].push_back(k);
				f[i][j] = f[j][i] = f[i][k] = f[k][i] = 1;
				f[k][j] ^= 1, f[j][k] ^= 1;
				k = 0;
			}
		}
	}
	for(ans=0, i=1; i<=n; i++){
		for(j=i+1; j<=n; j++) ans += f[i][j];
	}
	report(ans);
	for(i=1; i<=cnt; i++) invert(z[i]);
	for(i=1; i<=cnt; i++) z[i].clear();
	cnt = 0;
	for(i=1; i<=n; i++) for(j=1; j<=n; j++) f[i][j] = 0;
}


//int main(){
//	int c, T, n, m, k, p;
//	std::vector <int> u, v;
//	scanf("%d%d",&c, &T);
//	while(T--){
//		scanf("%d%d%d%d", &n, &m, &k, &p);
//		u.clear(), v.clear();
//		for(i=1; i<=m; i++){
//			int x, y;
//			scanf("%d%d", &x, &y);
//			u.push_back(x), v.push_back(y);
//		}
//		starmap(n, m, k, p, u, v);
//	}
//	return 0;
//}
