#include "starmap.h"
int C;

void init(int c, int t) {
	// 凭直觉，这个 p = n(n-1)/2 和 p=\infty 的答案是一样的 
	// 所以就是在 n(n-1)/2 次以内构造出一个最大的 
	C = c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    
    std::vector <int> deg(n + 5);
	for(int i = 0; i < m; i++){
		deg[u[i]]++, deg[v[i]]++;
	}
    if(5 <= C && C <= 7){
    	if(n % 2){
    		int ans = n * (n - 1);
    		for(int i = 1; i <= n; i++){
    			if(deg[i] % 2) ans--;
			}
    		report(ans / 2);
		}else{
			int ans = n * (n - 2);
			for(int i = 1; i <= n; i++){
				if(deg[i] % 2) ans++;
			} 
			report(ans / 2);
		}
	}
}
