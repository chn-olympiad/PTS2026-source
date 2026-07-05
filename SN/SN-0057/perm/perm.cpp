//xianshitieyizhongxue wangzhengqinghe 13891989834 chusan
#include<bits/stdc++.h>
#include"perm.h"
#define fir first
#define sec second
#define mkp make_pair
#define ll long long
#define inf 1000000010
#define infll 4000000000000000010ll
#define maxn 30000
using namespace std;
int P[maxn + 10];
map<int, int> mp; 
set<int> st;
int qry(int l, int r)
{
	int t = l * maxn + r;
	if (mp.count(t)) return mp[t];
	return (mp[t] = query(l, r));
}
void init(int byx, int aqx)
{
	
}
vector<int> perm(int n)
{
	vector<int> res; mp.clear();
	for (int i = 0;i < n;i++) P[i] = -1; 
	for (int i = 0;i < n;i++) res.push_back(-1);
	for (int i = 0;i < n;i++) st.insert(i);
	int l = 0, r = n - 1; 
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (qry(0, mid)) r = mid - 1, P[0] = mid;
		else l = mid + 1;
	}
	res[P[0]] = 0; st.erase(P[0]);
	int curl = P[0], curr = P[0];
	for (int i = 1;i < n;)
	{
		if (qry(0, curr) > i)
		{
			for (int j = curl - 1;j >= 0;j--)
			{
				if (qry(j, curr) == i) continue;
				res[j] = i; P[i] = j; st.erase(j); curl = j;
				i++; int t = qry(j, curr);
				while (i < t)
				{
					int x = *st.lower_bound(curl);
					res[x] = i; P[i] = x; st.erase(x);
					i++;
				}
				break;
			}
		}
		else
		{
			for (int j = curr + 1;j < n;j++)
			{
				if (qry(curl, j) == i) continue;
				res[j] = i; P[i] = j; st.erase(j); curr = j;
				i++; int t = qry(curl, j);
				while (i < t)
				{
					int x = *st.lower_bound(curl);
					res[x] = i; P[i] = x; st.erase(x);
					i++;
				}
				break;
			}
		}
	}
	return res;
}
