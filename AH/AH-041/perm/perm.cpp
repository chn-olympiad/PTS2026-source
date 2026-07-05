#include <iostream>
#include "perm.h"
#include <vector>
int C, T;
void init(int c, int t) {
	C = c, T = t;
	return ;
}
bool vis[30005];
int mark[30005];
std::vector<int> perm(int n) {
	for (int i = 0; i <= 30000; i++) vis[i] = 0, mark[i] = 0;
	std::vector<int> ans(n, -1);
	int Q, L = -1, Zero = -1;
	for (int i = 1; i < n; i++) {
		Q = query(i, n - 1);
		if (Q == 0) {Zero = i - 1; ans[i - 1] = 0, vis[0] = 1; break;}
		if (Q != L) ans[i - 1] = Q, vis[Q] = 1;
		else mark[i - 1] = Q + 1;
		L = Q;
	}
	L = -1;
	for (int i = n - 2; i > Zero; i--) {
		//Q = query(Zero, i);
		Q = query(0, i);
		if (Q != L) ans[i + 1] = Q, vis[Q] = 1;
		else mark[i] = Q + 1;
		L = Q;
	}
	for (int i = 0; i < n; i++) {
        //std::cout << mark[i] << ' ';
		if (ans[i] == -1) {
			for (int j = mark[i]; j < n; j++) {
				if (!vis[j]) {
					vis[j] = 1;
					ans[i] = j;
					break;
				}
			}
		}
	}
	return ans;
}
//TeamA$2026SX_Day2*AC~
//用wjh30年单身换我T1 AC
