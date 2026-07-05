#include "perm.h"
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
using namespace std;
const int MAXN = 3e4 + 5;
const int INF = 1e9 + 5;

int id;
vector<int> Ans;
int A[MAXN];
bool vis[MAXN];

void init(int c, int t) {
	id = c;
    return ;
}

vector<int> perm(int n) {
    Ans.clear();
    memset(A, -1, sizeof(A));
    int Min = INF; int pos = n - 1, pos_zeroo;
    while(true) {
    	pos --;
    	if(pos == -1) { pos_zeroo = 0; A[0] = 0; break ;}
    	int x = query(0, pos);
    	if(x < Min) Min = x, A[pos + 1] = x;
    	if(x == 0) { pos_zeroo = pos + 1; break ; }
	}
	pos = 0; Min = INF;
	while(true) {
		pos ++;
		if(pos == pos_zeroo + 1) break ;
		int x = query(pos, n - 1);
		if(x < Min) Min = x, A[pos - 1] = x;
		if(x == 0) { break ; }
	}
	memset(vis, false, sizeof(vis));
	for(int i = 0; i < n; i ++) if(A[i] != -1) vis[A[i]] = true;
	int cnt = 0;
	for(int i = 0; i < n; i ++) if(A[i] == -1) {
		while(vis[cnt]) cnt ++;
		A[i] = cnt;
		vis[cnt] = true;
	}
	for(int i = 0; i < n; i ++) Ans.push_back(A[i]);
	return Ans;
}

