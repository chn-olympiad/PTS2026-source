#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int rp = 114514;
#define GDOI rp+=
int C;
void init(int c,int t){
	C = c;
	GDOI 2026;
	rp++;
	return ;
}

bool used[30005];
int minn[30005];
vector <int> perm(int n){
	vector <int> ans;
	ans.clear();
	ans.shrink_to_fit();
	for (int i = 0;i < n;i++) ans.push_back(-1),used[i] = false,minn[i] = -1;
	int pos = 0;
	if (C == 11 || C == 12){
		for (int i = 0;i < n - 1;i++){
			int x = query(i + 1,n - 1);
			ans[i] = x;
			if (x == 0){
				pos = i;
				break;
			}
		}
		for (int i = n - 1;i > pos;i--){
			int x = query(0,i - 1);
			ans[i] = x;
		}
		return ans;
	}
	if (C != 9 && C != 10 && 1 <= C && C <= 3){
		for (int i = 0;i < n;i++){
			int x = query(i,i);
			if (x == 1){
				pos = i;
				ans[i] = 0;
				used[0] = true;
				break;
			}
		}
	}
	if ((1 <= C && C <= 3) || C == 9 || C == 10){
		int lst = n + 1;
		for (int i = 0;i < pos;i++){
			int x = query(i + 1,n - 1);
			if (x < lst){
				lst = x;
				ans[i] = x;
				used[x] = true;
			}
			else minn[i] = lst + 1;
		}
		lst = n + 1;
		for (int i = n - 1;i > pos;i--){
			int x = query(0,i - 1);
			if (x < lst){
				lst = x;
				ans[i] = x;
				used[x] = true;
			}
			else minn[i] = lst + 1;
		}
	}
	else{
		int pos = 0;
		int lst = n + 1;
		for (int i = 0;i < n - 1;i++){
			int x = query(i + 1,n - 1);
			if (x < lst){
				lst = x;
				ans[i] = x;
				used[x] = true;
			}
			else minn[i] = x;
			if (x == 0){
				pos = i;
				break;
			}
		}
		lst = n + 1;
		for (int i = n - 1;i > pos;i--){
			int x = query(0,i - 1);
			if (x < lst){
				lst = x;
				ans[i] = x;
				used[x] = true;
			}
			else minn[i] = x;
		}
	}
	for (int i = 0;i < n;i++){
		if (used[i]) continue;
		for (int j = 0;j < n;j++){
			if (minn[j] != -1 && i >= minn[j]){
				ans[j] = i;
				used[i] = true;
				minn[j] = -1;
				break;
			}
		}
	}
	return ans;
}
