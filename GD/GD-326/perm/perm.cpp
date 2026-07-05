#include "perm.h"
#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;
#define Pair pair <int,int> 

const int N = 3e4 + 10;
int res = 0;
vector <int> a;
set <int> s;
map <Pair,int> mp;

void init(int c,int t)
{ return ; }

//inline int query(int l,int r)
//{
//	cout << "query: " << l << ' ' << r << endl;
//	int ans;
//	cin >> ans;
//	return ans;
//}

inline int Query(int l,int r)
{
	Pair p = make_pair(l,r);
	if (mp[p]) return mp[p];
	int ans = query(l,r);
	mp[p] = ans;
	return ans;
}

inline int query_pos(int minp,int maxp,int n)
{
	int l = 0,r = 0,flag;
	if (minp == 0 && maxp == 0) l = 1,r = n,flag = 0;
	else if (minp == 1) l = maxp + 1,r = n,flag = 2;
	else if (maxp == n) l = 1,r = minp - 1,flag = 1;
	else
	{
		if (Query(1 - 1,maxp - 1) > res) l = 1,r = minp - 1,flag = 1;
		else l = maxp + 1,r = n,flag = 2;
	}
	if (flag != 0 && Query(minp - 1,maxp - 1) > res)
	{
		int pos = *s.lower_bound(minp + 1);
//		cout << pos << endl;
		return pos;
	}
	int ans = -1;
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (flag == 0)
		{
			if (Query(l - 1,mid - 1) > res) r = mid - 1,ans = mid;
			else l = mid + 1;
		}
		else if (flag == 1)
		{
			if (Query(mid - 1,maxp - 1) > res) l = mid + 1,ans = mid;
			else r = mid - 1;
		}
		else
		{
			if (Query(minp - 1,mid - 1) > res) r = mid - 1,ans = mid;
			else l = mid + 1;
		}
	}
//	cout << "ans: " << res << ' ' << ans - 1 << endl;
	return ans;
}

vector <int> perm(int n)
{
	a.clear();
	s.clear();
	mp.clear();
	for(int i = 1;i <= n;i ++) a.push_back(-1),s.insert(i);
	res = 0;
	int pos = query_pos(0,0,n);
	a[pos - 1] = 0;
	s.erase(pos);
	res ++;
	int minp = pos,maxp = pos;
	while (1)
	{
		int pot = query_pos(minp,maxp,n);
		a[pot - 1] = res;
//		for(int i = 0;i < n;i ++) cout << a[i] << ' ';
//		cout << endl;
//		if (a[n - 1] == 5)
//			pot ++,pot --;
		s.erase(pot);
		minp = min(minp,pot);
		maxp = max(maxp,pot);
		res ++;
		if (minp == 1 && maxp == n) break;
	}
	for(int i = 0;i < n;i ++)
		if (a[i] == -1)
			a[i] = res,res ++;
	return a;
}

//int main()
//{ //for test,delete
//	int n;
//	cin >> n;
//	vector <int> ans = perm(n);
//	cout << "answer: \n";
//	for(int i = 0;i < n;i ++) cout << ans[i] << ' ';
//	return 0;
//}
/*
0 1
15
12 1 9 2 0 11 7 3 4 6 8 5 14 13 10 

10
7 4 3 0 6 1 9 8 2 5 

*/








