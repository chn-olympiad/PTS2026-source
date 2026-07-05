#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
void init(int c,int t)
{
	C = c,T = t;
	return;
}
int N,P[30005],f[30005];
struct node{
	int p,v;
}t[30005];
bool cmp(node A,node B)
{
	return A.v < B.v;
}
vector<int> ret;
vector<int> perm(int n)
{
	memset(P,0,sizeof P);
	memset(f,0,sizeof f);
	int p0 = n - 1,pos = 0;
	for(int i = 0;i < n - 1;i++)
	{
		P[i] = query(i + 1,n - 1);
		if(i != 0 && P[i] == P[i - 1])
			t[++pos] = {i,P[i]};
		else f[P[i]] = 1;
		if(P[i] == 0)
		{
			p0 = i;
			break;
		}
	}
	for(int i = n - 1;i > p0;i--)
	{
		P[i] = query(0,i - 1);
		if(i != n - 1 && P[i] == P[i + 1])
			t[++pos] = {i,P[i]};
		else f[P[i]] = 1;
	}
	sort(t + 1,t + 1 + pos,cmp);
	ret.clear(),ret.shrink_to_fit();
	for(int i = 0;i < n;i++)
		ret.push_back(P[i]);
	for(int i = 1,j = 1;i < n;i++)
	{
		if(!f[i])
		{
			ret[t[j].p] = i,j++;
		}
	}
	return ret;
}