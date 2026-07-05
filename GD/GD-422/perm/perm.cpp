#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 + 5;

vector<int> ans;
int lft,rgh;
int vis[N];
int a[N];
int cid;
void init(int c,int t){cid = c;return;}
queue<int> q;
int get(int n){
	if (9 <= cid && cid <= 10) return 0;
	int l = 0,r = n - 1,mid = 0,res = 0;
	while (l <= r){
		mid = (l + r) >> 1;
		if (query(0,mid) > 0) res = mid,r = mid - 1;
		else l = mid + 1;
	}return res;
}
vector<int> perm(int n){
    ans.clear();lft = rgh = 0;
    for (int i = 0;i < n;i++) vis[i] = a[i] = -1;
    while (!q.empty()) q.pop();
    int st = 0;st = get(n);
	a[st] = 0;vis[0] = 1;lft = rgh = st;
    int mx = 1;
    while (mx < n){
    	if (rgh != n - 1 && query(lft,n - 1) > mx){
    		int ask = 0;
    		while (1){
    			ask = query(lft,rgh + 1);
    			if (ask > mx){break;}
				rgh++;q.push(rgh);
			}rgh++;a[rgh] = mx;vis[mx] = 1;
			for (int j = mx + 1;j < ask;j++){
				int i = q.front();q.pop();
				a[i] = j,vis[j] = 1;
			}
			mx = ask;
		}else{
			int ask = 0;
    		while (1){
    			ask = query(lft - 1,rgh);
    			if (ask > mx){break;}lft--;q.push(lft);
			}lft--;a[lft] = mx;vis[mx] = 1;
			for (int j = mx + 1;j < ask;j++){
				int i = q.front();q.pop();
				a[i] = j,vis[j] = 1;
			}
			mx = ask;
		}
	}for (int i = 1,j = 0;i <= n;i++){
		if (a[i] != -1) continue;
		while (vis[j] != -1) j++;
		a[i] = j;vis[j] = 1;
	}
//	cout << lft << " " << rgh << " " << mx << "\n";
//	for (int i = 0;i < n;i++) cout << a[i] << " ";cout << "\n";
	for (int i = 0;i < n;i++) ans.push_back(a[i]);
    return ans;
}//g++ grader.cpp tst.cpp -o tst -std=gnu++14 -O2 -static
