#include "perm.h"
#include <vector>
int typ = 0;
void init(int c, int t) {
	if (c <= 8 || c == 13 || c == 14) typ = 1; // solvebf();
	else if (c == 11 || c == 12) typ = 2; // solveB();
	else if (c == 9 || c == 10) typ = 3; // solveA();
	else typ = 4; 
    return;
}
std::vector<int> q;
void solvebf(int n);
void solveA(int n);
void solveB(int n);
void solve(int n);
std::vector<int> perm(int n) {
	if (typ == 1) solvebf(n);
	else if (typ == 2) solveB(n);
	else if (typ == 3) solveA(n);
	else solve(n);
	return q;
}

void solvebf(int n) {
	q.clear();
	for (int i = 0; i < n; i ++)
		q.push_back(-1);
	int l = -1, r = -1, val = 1;
	// find 0
	for (int i = 0; i < n; i ++) {
		if (query(i, i) == 1) {
			q[i] = 0;
			l = i; r = i;
			break;
		}
	}
	while (val < n) {
		//bool found = false;
		for (int i = l - 1; i >= 0; i --) {
			int now = query(i, r);
			if (now > val) {
				l = i;
				for (int j = val, p = l; j < now; p ++) {
					if (q[p] == -1) {
						q[p] = j;
						j ++;
					}
				}
				val = now;
				//found = true;
				break;
			}
		}
		for (int i = r + 1; i < n; i ++) {
			int now = query(l, i);
			if (now > val) {
				r = i;
				for (int j = val, p = r; j < now; p --) {
					if (q[p] == -1) {
						q[p] = j;
						j ++;
					}
				}
				val = now;
				//found = true;
				break;
			}
		}
	}
	//return q;	
}
bool vis[30004];
int p[30004];
void solveA(int n) {
	q.clear();
	for (int i = 0; i < n; i ++)
		q.push_back(-1), vis[i] = 0;
	for (int i = 0; i < n - 1; i ++)
		p[i] = query(0, i);
	q[0] = 0; q[n - 1] = p[n - 2];
	vis[q[0]] = 1; vis[q[n - 1]] = 1;
	for (int i = 1; i < n - 1; i ++) {
		if (p[i] > p[i - 1]) {
			q[i] = p[i - 1];
			vis[q[i]] = 1;
		}
	}
	int num = 0;
	for (int i = 0; i < n; i ++) {
		if (q[i] == -1) {
			while (vis[num] && num < n) num ++;
			q[i] = num;
			vis[num] = 1;
		}
	}
	
}
void solveB(int n) {
	q.clear();
	for (int i = 0; i < n; i ++)
		q.push_back(-1), vis[i] = 0;
	// prefix
	q[0] = query(1, n - 1); vis[q[0]] = 1;
	int val = q[0], pos = -1;
	for (int l = 2; l < n; l ++) {
		int now = query(l, n - 1);
		if (now == val) {
			pos = l - 1;
			break;
		}
		val = now;
		q[l - 1] = now;
		vis[now] = 1;
	}
	if (pos == -1) pos = n;
	// suffix
	q[n - 1] = query(0, n - 2); vis[q[n - 1]] = 1;
	val = q[n - 1];
	for (int r = n - 3; r >= pos; r --) {
		int now = query(0, r);
		//if (now == val) break;
		val = now;
		q[r + 1] = now;
		vis[now] = 1;
	}
	for (int i = 0; i < n; i ++)
		if (!vis[i]) q[pos] = i;
}
int s[30004];
void solve(int n) {
	q.clear();
	for (int i = 0; i < n; i ++)
		q.push_back(-1), vis[i] = 0;
	for (int i = 0; i < n - 1; i ++)
		p[i] = query(0, i);
	for (int i = n - 1; i >= 0; i --)
		s[i] = query(i, n - 1);
	q[0] = s[1]; q[n - 1] = p[n - 2];
	vis[q[0]] = 1; vis[q[n - 1]] = 1;
	for (int i = 1; i < n - 1; i ++) {
		if (p[i] > p[i - 1]) {
			q[i] = p[i - 1];
			vis[q[i]] = 1;
		}
	}
	for (int i = n - 2; i >= 0; i --) {
		if (s[i] > s[i + 1]) {
			q[i] = s[i + 1];
			vis[q[i]] = 1;
		}
	}
	int num = 0;
	for (int i = 0; i < n; i ++) {
		if (q[i] == -1) {
			while (vis[num] && num < n) num ++;
			q[i] = num;
			vis[num] = 1;
		}
	}
}
