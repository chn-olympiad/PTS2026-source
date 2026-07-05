#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c, int t) {
	C = c;
    return;
}
vector<int>ans;
int a[30005];
bool vis[30005];
vector<int> perm(int n) {
	ans.clear();
	if (n == 1){
		ans.push_back(0);
		return ans;
	}
	for (int i = 0; i < n; i++){
		a[i] = -1;
		vis[i] = 0;
	}
	if (C == 9 || C == 10){
		a[0] = 1;
		for (int i = 1; i < n; i++){
			a[i] = query(0, i);
		}
		for (int i = n - 1; i > 0; i--){
			if (a[i - 1] != a[i]){
				a[i] = a[i - 1];
				vis[a[i]] = 1;
			}
			else{
				a[i] = -1;
			}
		}
		a[0] = 0;
		vis[0] = 1;
		for (int i = 1, j = 1; i < n && j < n; ){
			while (a[i] != -1 && i < n){
				i++;
			}
			while (vis[j] && j < n){
				j++;
			}
			if (i < n && j < n){
				a[i] = j;
				vis[j] = 1;
			}
		}
		for (int i = 0; i < n; i++){
			//cout << a[i] << " ";
			ans.push_back(a[i]);
		}
		//cout << endl;
		return ans;
	}
	int l, tmpa = query(1, n - 1), tmpb = query(0, n - 2);
	if (tmpa == 0){
		l = 0;
		for (int i = 1; i < n; i++){
			if (i == n - 1){
				a[i] = tmpb;
			}
			else{
				a[i] = query(0, i - 1);
			}
			vis[a[i]] = 1;
		}
	}
	else if (tmpb == 0){
		l = n - 1;
		for (int i = 0; i < l; i++){
			if (i == 0){
				a[i] = tmpa;
			}
			else{
				a[i] = query(i + 1, n - 1);
			}
			vis[a[i]] = 1;
		}
	}
	else{
		bool flag = 1;
		for (int i = 0; i < n; i++){
			if (flag){
				if (i == 0){
					a[i] = tmpa;
				}
				else{
					a[i] = query(i + 1, n - 1);
				}
			}
			else{
				if (i == n - 1){
					a[i] = tmpb;
				}
				else{
					a[i] = query(0, i - 1);
				}
			}
			vis[a[i]] = 1;
			if (a[i] == 0){
				l = i;
				flag = 0;
			}
		}
	}
	a[l] = 0;
	vis[0] = 1;
	if (C == 11 || C == 12){
		for (int i = 0; i < n; i++){
			ans.push_back(a[i]);
		}
		return ans;
	}
	for (int i = l - 1; i > 0; i--){
		if (a[i] == a[i - 1]){
			a[i] = -a[i];
		}
	}
	for (int i = l + 1; i < n - 1; i++){
		if (a[i] == a[i + 1]){
			a[i] = -a[i];
		}
	}
	for (int i = l - 1, j = l + 1, u = 1; (i >= 0 || j < n) && u < n;){
		while (i >= 0 && a[i] > 0){
			i--;
		}
		while (j < n && a[j] > 0){
			j++;
		}
		while (vis[u] && u < n){
			u++;
		}
		if (u < n && (i >= 0 || j < n)){
			//cout << i << " " << j << " " << u << endl;
			if (j >= n){
				a[i] = u;
			}
			else if (i < 0){
				a[j] = u;
			}
			else if (-a[i] < u){
				a[i] = u;
			}
			else{
				a[j] = u;
			}
			vis[u] = 1;
		}
	}
	for (int i = 0; i < n; i++){
		//cout << a[i] << " ";
		ans.push_back(a[i]);
	}
	//cout << endl;
    return ans;
}
