#include "perm.h"

int C, T;
void init(int c, int t) {
    C = c, T = t;
	return;
}
std::vector<int> perm(int n) {
	std::vector <int> ans;
	int vis[100007];
	for(int i=0;i<=100007;i++) vis[i] = 0;
	for(int i=1;i<=n-1;i++) {
		int num = query(i,n-1);
		for(int i=num;i<=n-1;i++) {
			if(!vis[i]) {
				ans.push_back(i);
				vis[i] = 1;
				break;
			} 
		}
	}
	for(int i=0;i<=n-1;i++){
		if(!vis[i]) {
			ans.push_back(i);
			vis[i] = 1;
			break;
		} 
	}
	return ans;
}

