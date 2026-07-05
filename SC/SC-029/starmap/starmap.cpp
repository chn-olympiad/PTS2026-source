#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 500;
int d[N + 5],e[N + 5][N + 5];
vector <vector <int> > ans,upd;
int n,k;
void init(int c,int t)
{
	
}
void _invert(vector <int> &a)
{
	ans.push_back(a);
	for(int i = 0;i < a.size();i++)
	for(int j = 0;j < a.size();j++)
		if(i != j)
		{
			if(e[a[i]][a[j]]&&e[a[i]][a[j]] != 2)d[a[i]]++;
			else d[a[i]]--;
			e[a[i]][a[j]] ^= 1;
		}
}
void calc(int a,int b,int c,int d)
{
	vector <int> node;
	node.push_back(0);
	node.push_back(0);
	for(int t = 1;t <= n;t++)
		if(t != a&&t != b&&t != c&&t != d&&node.size() < k)
			node.push_back(t);
	node[0] = a;node[1] = b;_invert(node);
	node[0] = b;node[1] = c;_invert(node);
	node[0] = c;node[1] = d;_invert(node);
	node[0] = d;node[1] = a;_invert(node);
}
vector <int> lst;
void _Calc(vector <int> &a,vector <int> &b)
{
	vector <int> now;
	for(auto u : a)now.push_back(u);
	for(auto u : b)now.push_back(u);
	sort(now.begin(),now.end());
	now.erase(unique(now.begin(),now.end()),now.end());
	if(now.size() == 4)return calc(now[0],now[1],now[2],now[3]);
	if(a[2] == b[2])swap(a[2],a[1]),swap(b[2],b[1]);
	if(a[0] == b[0])swap(a[0],a[1]),swap(b[0],b[1]);
	calc(a[0],a[1],a[2],b[2]);
	calc(a[0],b[2],b[1],b[0]);
	calc(a[0],b[0],b[2],a[2]);
}
void Calc(vector <int> &a)
{
	if(a.size() & 1)
	{
		vector <int> now;
		now.push_back(a[0]);
		now.push_back(*prev(a.end()));
		a.pop_back();
		now.push_back(*prev(a.end()));
		if(lst.empty())lst = now;
		else _Calc(now,lst),lst.clear();
	}
	for(int i = 3;i < a.size();i += 2)
		calc(a[0],a[i - 2],a[i - 1],a[i]);
}
void dfs(int u,int st,vector <int> &now)
{
	if(u == st&&!now.empty())return;
	now.push_back(u);
	for(int i = 1;i <= n;i++)
		if(u != i&&!e[u][i])
		{
			d[u]--;
			d[i]--;
			e[u][i] = e[i][u] = 1;
			dfs(i,st,now);
			return;
		}
}
void write()
{
	int res = 0;
	for(int i = 1;i <= n;i++)
		for(int j = i + 1;j <= n;j++)
			if(e[i][j] == 1)res++;
	report(res);
	for(auto now : ans)
	{
		invert(now);
	}
	ans.clear();
}
vector <int> A,B;
void starmap(int _n,int m,int _k,int p,vector <int> u,vector <int> v)
{
	n = _n;k = _k;
	lst.clear();
	for(int i = 1;i <= n;i++)d[i] = n - 1;
	for(int i = 1;i <= n;i++)
		for(int j = 1;j <= n;j++)e[i][j] = 0;
	for(int i = 0;i < m;i++)
	{
		d[u[i]]--,d[v[i]]--;
		e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
	}
	if(k == 2)
	{
		report(n * (n - 1) / 2);
		for(int i = 1;i <= n;i++)
			for(int j = i + 1;j <= n;j++)
				if(!e[i][j])
				{
					vector <int> now;
					now.clear();
					now.push_back(i);
					now.push_back(j);
					invert(now);
				}
		return;
	}
	if(k == 3)
	{
		for(int i = 1;i <= n;i++)
		{
			for(int j = 1,_j = 0;j <= n;j++)
				if(i != j&&!e[i][j])
				{
					if(_j)
					{
						vector <int> now;now.clear();
						now.push_back(i);
						now.push_back(j);
						now.push_back(_j);
						_invert(now);
						_j = 0;
					}
					else _j = j;
				}
		}
		write();
		return;
	}
	if(!(k & 1))
	{
		vector <int> node;
		for(int i = 1,j = 0;i <= n;i++)
			if(d[i] & 1)
			{
				if(!j)j = i;
				else
				{
					node.clear();node.push_back(0);
					for(int t = 1;t <= n;t++)
						if(t != i&&t != j&&node.size() < k)
							node.push_back(t);
					node[0] = i;_invert(node);
					node[0] = j;_invert(node);
					j = 0;
				}
			}
	}
	else
	{
		A.clear();B.clear();
		int _A = 0,_B = 0;
		for(int i = 1,j = 0;i <= n;i++)
			if(d[i] & 1)
			{
				if(!j)A.push_back(i),j = 1;
				else B.push_back(i),j = 0;
			}
			else if(!_A)_A = i;
			else if(!_B)_B = i;
		if(A.size() != B.size())exit(1);
		for(int i = 0;i < A.size();i++)
			if(e[A[i]][B[i]])
			{
				if(_A&&_B)calc(A[i],B[i],_A,_B);
				else if(i != 0&&i != 1)calc(A[i],B[i],B[0],B[1]);
				else if(i == 0)calc(A[i],B[i],B[1],B[2]);
				else if(i == 1)calc(A[i],B[i],B[0],B[2]);
			}
		for(int i = 0;i < A.size();i++)
			d[A[i]]--,d[B[i]]--,e[A[i]][B[i]] = e[B[i]][A[i]] = 2;
	}
	upd.clear();
	for(int i = 1;i <= n;i++)
	{
		int res = 0;
		for(int j = 1;j <= n;j++)
		{
			if(j == i)continue;
			res += !e[i][j];
		}
	}
	for(int i = 1;i <= n;i++)
	{
		vector <int> now;
		while(d[i])
		{
			dfs(i,i,now);
			upd.push_back(now);
			now.clear();
		}
	}
	for(auto now : upd)
	{
		for(int i = 1;i < now.size();i++)
		{
			e[now[i]][now[i - 1]] = e[now[i - 1]][now[i]] = 0,
			d[now[i]]++,d[now[i - 1]]++;
		}
		int u = *prev(now.end());
		e[now[0]][u] = e[u][now[0]] = 0;
		d[now[0]]++,d[u]++;
	}
	for(auto now : upd)
	{
		Calc(now);
	}
	write();
}