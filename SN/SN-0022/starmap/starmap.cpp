#include"starmap.h"
const int N = 505;
bool mat[N][N];
int ans = 0, cnt = 0;
std::vector<std::vector<int>> inv;
void init(int c, int t){
	return;
}
void rept(int n){
//	for(int i = 1; i <= n; i++){
//		for(int j = 1; j <= n; j++)
//			std::cout << mat[i][j] << ' ';
//		std::cout << "\n";}
	for(int i = 1; i <= n; i++)
		for(int j = i+1; j <= n; j++)
			if(mat[i][j])
				ans++;
	report(ans);
	for(auto x : inv)
		invert(x);
}
void starmap(int n, int m, int K, int p, std::vector<int> U, std::vector<int> V){
	int i, j, k, u, v;
	ans = 0, cnt = 0;
	inv.clear();
	for(int i = 1; i <= n; i++)
		for(int j = i+1; j <= n; j++)
			mat[i][j] = 0;
	for(i = 0; i < m; i++){
		u = U[i], v = V[i];
		if(u > v) std::swap(u, v);
		mat[u][v] = 1;
	}
	if(K == 2){//K=2
		for(i = 1; i <= n; i++){
			for(j = i+1; j <= n; j++){
				if(!mat[i][j]){
					mat[i][j] = 1, cnt++;
					inv.push_back({i, j});
				}
				if(cnt == p){
					rept(n);
					return;
				}
			}
		}
		rept(n);
	}
	else if(K == 3){//K=3
		for(i = 1; i <= n; i++){//row
			for(j = i+1; j <= n; j++){
				if(mat[i][j])
					continue;
				for(k = j+1; k <= n; k++){
					if(!mat[i][k] && !mat[j][k])
						break;
				}
				if(k <= n){
					if(!mat[i][j] && !mat[i][k]){
						mat[i][j] ^= 1, mat[i][k] ^= 1, mat[j][k] ^= 1;
						cnt++;
						inv.push_back({i, j, k});
					}
					if(cnt == p){
						rept(n);
						return;
					}
					continue;
				}
				for(k = j+1; k <= n; k++){
					if(!mat[i][k])
						break;
				}
				if(k > n)
					break;
				if(!mat[i][j] && !mat[i][k]){
					mat[i][j] ^= 1, mat[i][k] ^= 1, mat[j][k] ^= 1;
					cnt++;
					inv.push_back({i, j, k});
				}
				if(cnt == p){
					rept(n);
					return;
				}
			}
		}
		for(i = 1; i <= n; i++){//col
			for(j = 1; j <= i-1; j++){
				if(mat[j][i])
					continue;
				for(k = j+1; k <= i-1; k++){
					if(!mat[k][i] && !mat[j][k])
						break;
				}
				if(k <= i-1){
					if(!mat[j][i] && !mat[k][i]){
						mat[j][i] ^= 1, mat[k][i] ^= 1, mat[j][k] ^= 1;
						cnt++;
						inv.push_back({i, j, k});
					}
					if(cnt == p){
						rept(n);
						return;
					}
					continue;
				}
				for(k = j+1; k <= i-1; k++){
					if(!mat[k][i])
						break;
				}
				if(k > i-1)
					break;
				if(!mat[j][i] && !mat[k][i]){
					mat[j][i] ^= 1, mat[k][i] ^= 1, mat[j][k] ^= 1;
					cnt++;
					inv.push_back({i, j, k});
				}
				if(cnt == p){
					rept(n);
					return;
				}
			}
		}
		rept(n);
	}
	else{
		report((n*n-n)/2-(k-1)+(n%2?1:0));
	}
	return;
}