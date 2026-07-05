#include "starmap.h"

void init(int c, int t){
	return ;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if(k == 3){
		int p[505], mx = 0, id = 0;
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= n; j++) p[j] = n & 1;
			for(int j = 0; j < m; j++){
				int x = u[j], y = v[j];
				if(x == i || y == i) p[x ^ y ^ i] ^= 1;
				else p[x] ^= 1, p[y] ^= 1;
			}
			int cnt = 0;
			for(int j = 1; j <= n; j++){
				if(i != j) cnt += (p[j] == 0);
			}
			if(mx < (n - 1) * (n - 2) / 2 + cnt / 2 + (n - 1 - cnt)) mx = (n - 1) * (n - 2) / 2 + cnt / 2 + (n - 1 - cnt), id = i;
		}
		bool e[505][505];
		for(int i = 1; i <= n; i++){
			for(int j = 1; j <= n; j++){
				e[i][j] = 0;
			}
		}
		report(mx);
		for(int j = 1; j <= n; j++) p[j] = n & 1;
		for(int j = 0; j < m; j++){
			int x = u[j], y = v[j];
			if(x == id || y == id) p[x ^ y ^ id] ^= 1;
			else p[x] ^= 1, p[y] ^= 1, invert(std::vector<int>{x, y, id}), e[x][y] = e[y][x] = true;
		}
		for(int l = 1; l <= n; l++)
			for(int r = l + 1; r <= n; r++){
				if(l == id || r == id || e[l][r]) continue;
				invert(std::vector<int>{l, r, id});
				e[l][r] = e[r][l] = true;
			}
		int lst = 0;
		for(int j = 1; j <= n; j++){
			if(id != j && p[j] == 0){
				if(lst) invert(std::vector<int>{lst, j, id}), lst = 0;
				else lst = j;
			}
		}
	}
}
