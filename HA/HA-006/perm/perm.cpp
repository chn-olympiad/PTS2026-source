#include<bits/stdc++.h>	
#include "perm.h"
using namespace std;
const int N = 3e4 + 10;
void init(int c, int t){
	return ;
}
struct Quest{
	int pos, val;
	friend bool operator < (Quest x, Quest y){
		return x.val > y.val;
	}
};
int a[N];
int b[N];
bool flag[N];
vector<Quest> que;
vector<int> perm(int n){
	int l = 0, r = n - 1;
	que.clear();
	for(int i = 0; i < n; i++){
		b[i] = -1;
		a[i] = -1;
		flag[i] = 0;
	}
	a[0] = query(1, n - 1);
	a[n - 1] = query(0, n - 2);
	while(l < r){
		int v1 = a[l], v2 = a[r];
		if(l + 1 == r){
			if(v1 == 0 || v2 == 0) {
				b[l + 1] = 0;
			}
			else{
				a[l + 1] = 0;
			}
			break;
		}
		if(v1 > v2){
			while(1){
				int val = query(l + 2, n - 1);
				if(val != v1){
					v1 = val;
					a[l + 1] = v1;
				}
				else{
					b[l + 1] = v1;
				}
			 	l++;
			 	if(l + 1 >= r) break;
			 	if(v1 < v2) break;
			}
			if(l + 1 >= r) break;
		}
		else{
			while(1){
				int val = query(0, r - 2);
				if(val != v2){
					v2 = val;
					a[r - 1] = v2;
				}
				else{
					b[r - 1] = v2;
				}
			 	r--;
			 	if(l + 1 >= r) break;
			 	if(v1 > v2) break;
			}
			if(l + 1 >= r) break;
		}
	}
	for(int i = 0; i < n; i++){
		if(a[i] != -1){
			flag[a[i]] = 1;
		}
	}
	int nv = -1;
	for(int i = n - 1; i >= 0; i--){
		if(!flag[i]){
			nv = i;
			break;
		}
	}
	if(nv == -1){
		vector<int> ans; ans.clear();
		for(int i = 0; i < n; i++){
			ans.push_back(a[i]);
		}
		return ans;
	}
	for(int i = 0; i < n; i++){
		if(b[i] != -1){
			que.push_back({i, b[i]});
		}
	}
	sort(que.begin(), que.end());
	for(auto y: que){
		a[y.pos] = nv;
		for(int i = nv - 1; i >= 0; i--){
			if(!flag[i]){
				nv = i;
				break;
			}
		}
	}
	vector<int> ans; ans.clear();
	for(int i = 0; i < n; i++){
		ans.push_back(a[i]);
	}
	return ans;
} 