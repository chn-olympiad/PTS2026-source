#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t)
{
	return;
}

map<pair<int,int>,int> dic;

int que(int l,int r)
{
	if (dic.count({l,r})) return dic[{l,r}];
	return dic[{l,r}] = query(l,r);
}

vector<int> perm(int n)
{
	dic.clear();
	dic[{0,n-1}] = n;
	vector<int> ret(n,-1);
	int L = n,Lval = 0,R,Rval;
	for (int i = n-1;i >= 0;i--)
	{
		int t = que(0,i);
		if (t >= 1) L = i,Lval = t;
		else break;
	}
	ret[L] = 0;
	R = L,Rval = que(R,n-1);
	set<int> pos;
	for (int i = 1;i < n;i++)
	{
		int flag = 0;
		while (Rval == i) flag = 1,Rval = que(--R,n-1),pos.insert(R);
		while (Lval == i) flag = 2,Lval = que(0,++L),pos.insert(L);
		if (flag == 1) ret[R] = i,pos.erase(R);
		else if (flag == 2) ret[L] = i,pos.erase(L);
		else ret[*pos.begin()] = i,pos.erase(pos.begin());
	}
	return ret;
}
