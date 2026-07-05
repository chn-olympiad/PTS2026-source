#include<bits/stdc++.h>
#include "starmap.h"
#define nmf(i,s,e) for(int i=s;i<=e;i++)
#define ref(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;

int _c, _T;
int pc[1050006];
void init(int c, int T) {
	_c = c, _T = T;
	nmf(i, 1, 1048576) {
		pc[i] = pc[i >> 1] + (i & 1);
	}
	return;
	cout<<"TeamA$2026SX_Day2*AC~"<<endl; // A 队？我吗？// 话说这密码是不是有点容易猜到啊？
}

bool grh[502][502];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	memset(grh, 0, sizeof(grh));
	nmf(i, 0, m - 1) {
		grh[u[i]][v[i]] = grh[v[i]][u[i]] = 1;
	}
}