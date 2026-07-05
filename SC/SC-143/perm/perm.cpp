#include <deque>
#include "perm.h"

int c, t, n;
void init(int C, int T) {
	c = C, t = T; 
    return;
}
const int N = 3e4 + 5;
std::deque<int> head[N], left, right;//关键点之间的数列，零点左右关键点 
int dir[N], nxt[N], pre[N], pos[N], spc[N];//关键点的方向，关键点的前驱后继，关键点的位置，关键点的剩余空间 
std::vector<int> Ans;//目标 
void workl(int &l, int &r, int &mx){
	int x = left.back(), lst = x - mx;
	left.pop_back();
	nxt[x] = l;
	pre[l] = x;
	l = x;
	spc[l] = pos[nxt[l]] - pos[l];
	int now = l;
	while(lst){
		while(!spc[now])now = nxt[now];
		if(dir[now])head[now].push_front(mx + lst);
		else head[now].push_back(mx + lst);
		spc[now]--, lst--;
	}
	mx = x;
	return void();
}
void workr(int &l, int &r, int &mx){
	int x = right.front(), lst = x - mx;
	right.pop_front();
	nxt[r] = x;
	pre[x] = r;
	r = x;
	spc[r] = pos[r] - pos[pre[r]];
	int now = r;
	while(lst){
		while(!spc[now])now = pre[now];
		if(dir[now])head[now].push_front(mx + lst);
		else head[now].push_back(mx + lst);
		spc[now]--, lst--;
	}
	mx = x;
	return void();
}
void spawn(){
	int l = 0, r = 0, mx = 0;
	while(!left.empty() && !right.empty()){
		if(left.back() < right.front())workl(l, r, mx);
		else workr(l, r, mx);
	}
	while(!left.empty())workl(l, r, mx);
	while(!right.empty())workr(l, r, mx);
	int now = l; mx++;
	while(mx < n){
		while(!spc[now])now = nxt[now];
		if(!dir[now])head[now].push_back(mx);
		else head[now].push_front(mx);
		mx++;
	}
	do{
		while(!head[l].empty()){
			Ans.push_back(head[l].front());
			head[l].pop_front();
		}
		if(l == r)break;
		l = nxt[l];
	}while(1);
	return void();
}
void get(int &l, int &r, int &tar){
	int val = query(0, r);
	if(val != tar){
		int L = 0, R = l - 1;
		while(L < R){
			int mid = L + R + 1 >> 1;
			int val = query(mid, r);
			if(val == tar)R = mid - 1;
			else L = mid;
		}
		l = L, dir[tar] = 0;
		pos[tar] = l;
		left.push_front(tar);
	}
	else{
		int L = r + 1, R = n - 1;
		while(L < R){
			int mid = L + R >> 1;
			int val = query(l, mid);
			if(val == tar)L = mid + 1;
			else R = mid;
		}
		r = R, dir[tar] = 1;
		pos[tar] = r;
		right.push_back(tar);
	}
	return tar = query(l, r), void();
}
std::vector<int> perm(int n_){
	n = n_;
	int l = 0, r = n - 1;
	while(l < r){
		int mid = l + r >> 1;
		int val = query(0, mid);
		if(val)r = mid;
		else l = mid + 1;
	}
	head[0].push_back(0);
	pos[0] = l;
	int now = 1;
	while(now < n)get(l, r, now);
	spawn();
	return Ans;
}