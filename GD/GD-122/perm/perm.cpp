#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN = 3e4 + 5;
void init(int c, int t) {return ;}
int n, cnt, a[MAXN], used[MAXN];
struct node{
	int x, y;
	bool operator < (const node &zzz)const{
		return x < zzz.x;
	}
}b[MAXN];
int ask(int x, int y){
	return query(x - 1, y - 1);
}
vector <int> ans;
vector<int> perm(int n) {
	memset(a, 0, sizeof(a));
	memset(used, 0, sizeof(used));
	ans.clear();
	int pos = 0, ct = n;cnt = 0;
	for(int i = 2;i <= n;i ++){
		int h = ask(i, n);
		if(h == 0){
			used[0] = 1;
			pos = i - 1;
			break;
		}
		else{
			if(h < ct)a[i - 1] = h, ct = h, used[h] = 1;
			else b[++ cnt] = {h, i - 1};
		}
	}
	ct = n;
	for(int i = n - 1;i >= pos;i --){
		int h = ask(1, i);
		if(h < ct)a[i + 1] = h, ct = h, used[h] = 1;
		else b[++ cnt] = {h, i + 1};
	}
	sort(b + 1, b + cnt + 1);
	for(int i = 0, j = 0;i < n;i ++){
		if(!used[i])a[b[++ j].y] = i;
	}
//	for(int i = 1;i <= n;i ++)printf("%d ", a[i]);
//	puts("");
	for(int i = 1;i <= n;i ++)ans.push_back(a[i]);
	return ans;
}
