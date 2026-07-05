#include "perm.h"

const int N = 3e4 + 10;
int a[N], b[N];

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	if(n == 2){
		if(query(0, 0) == 1) a[1] = 0, a[2] = 1;
		else a[1] = 1, a[2] = 0;
		return std::vector<int>{a[1], a[2]};
	}
	if(n == 3){
		if(query(1, 2) == 0){
			a[1] = 0;
			if(query(0, 1) == 2) a[2] = 1, a[3] = 2;
			else a[2] = 2, a[3] = 1; 
		}
		if(query(1, 2) == 1){
			a[1] = 1;
			if(query(0, 1) == 2) a[2] = 0, a[3] = 2;
			else a[2] = 2, a[3] = 0;
		}
		return std::vector<int>{a[1], a[2], a[3]};
	}
	int sum = 0;
	int l = 0, r = n-1;
	for(int i = 0; i <= n-1; i++){
		for(int j = 0; j <= n-1; j++){
			int mid = l + r >> 1; int set = 0;
			if(query(0, mid) == 0 && query(mid + 1, r) == 0)
			a[i] = 0, set = j;
		}
			//for(int j = 0; j <= (l + r)/ 2; j++){
				//if(query(0, j) 
			//}
	}
	while(sum != n){
		for(int i = 0; i <= n-1; i++){
		for(int j = 0; j <= n-1; j++){
			if(a[j] == 0){
				if((query(0, j) == 0 && query(j+1, n-1) == i)
				 ||(query(0, j) == i && query(j+1, n-1) == 0)){
					a[i] = j;
					++sum;
				}
			}else 
				break;
		}
		}
	}
	if(n == 4)
		return std::vector<int>{a[1], a[2], a[3], a[4]};
	if(n == 5)
		return std::vector<int>{a[1], a[2], a[3], a[4], a[5]};
	if(n == 6)
		return std::vector<int>{a[1], a[2],
			a[3], a[4], a[5], a[6]};
	if(n == 7)
		return std::vector<int>{a[1], a[2], a[3], 
			a[4], a[5], a[6], a[7]};
	if(n == 8)
		return std::vector<int>{a[1], a[2], a[3], 
			a[4], a[5], a[6], a[7], a[8]};
	if(n == 9)
		return std::vector<int>{a[1], a[2], a[3], a[4],
			 a[5], a[6], a[7], a[8], a[9]};
	if(n == 10)
		return std::vector<int>{a[1], a[2], a[3], a[4],
			 a[5], a[6], a[7], a[8], a[9], a[10]};
}
