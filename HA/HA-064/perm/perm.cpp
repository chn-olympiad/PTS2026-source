#include "perm.h"

#include <algorithm>
#include <iostream>

using namespace std;

void init (int c, int t) {
    return;
}

int maxn;
int zero;
vector<int> res;
vector<int> rk;
vector<vector<int>> flag;

int my_query (int l, int r) {
	if (r < zero || zero < l) {
		return 0;
	}
	return query (l, r);
}

void fillFlag (int id, int l, int r) {
	flag[id][l]++;
	flag[id][r + 1]--;
}

bool match (int now) {
	for (int i = rk[now] + 1; i < maxn; i++) {
		if (!flag[now][i]) {
			if ((res[i] == -1) || ((res[i] != -1) && match (res[i]))) {
				res[i] = now;
				rk[now] = i;
				return true;
			}
		}
	}
	return false;
}

vector<int> perm (int n) {
    vector<vector<int>> nums(n);
    
    res.resize(n);
    fill (res.begin(), res.end(), -1);
    rk.resize(n);
    fill (rk.begin(), rk.end(), -1);
    
    maxn = n;
    zero = -1;
    
    for (int i = 0; i < n; i++) {
    	nums[i].resize(n);
	}
	
	for (int i = 0; i < n; i++) {
    	nums[i][i] = query (i, i);
    	if (nums[i][i]) {
    		zero = i;
    		break;
		}
	}
	
	for (int i = 0; i < n; i++) {
    	for (int j = i + 1; j < n; j++) {
    		nums[i][j] = my_query (i, j);
		}
	}
	
    flag.resize(n + 2);
	for (int i = 0; i <= n; i++) {
		flag[i].resize(n + 2);
    	fill (flag[i].begin(), flag[i].end(), 0);
	}
	
	for (int i = 0; i < n; i++) {
    	for (int j = i; j < n; j++) {
    		for (int num = 0; num < nums[i][j]; num++) {
    			fillFlag (num, 0, i - 1);
    			fillFlag (num, j + 1, n - 1);
			}
			fillFlag (nums[i][j], i, j);
		}
	}
	
	for (int i = 0; i < n; i++) {
		for (int j = 1; j < n; j++) {
			flag[i][j] += flag[i][j - 1];
		}
	}
	
	for (int i = n - 1; i >= 0; i--) {
    	if (rk[i] == -1) {
    		match (i);
		}
	}
    
    return res;
}