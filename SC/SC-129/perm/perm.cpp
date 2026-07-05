#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 3e4 + 10;
int C,T;
//int p[N];
//bool s[N];
//int query(int x,int y)
//{
//	memset(s,0,sizeof s);
//	for(int i=x;i<=y;i++) s[p[i]] = 1;
//	for(int i=0;i<=N-10;i++)
//		if(!s[i]) return i;
//	return N - 9;
//}
void init(int c, int t) {
	C = c;T = t;
	return;
}
vector<int> perm(int n) {
	vector<int> ans,ix;
	for(int i=0;i<n;i++) ans.push_back(0);
	int le=0,ri=n-1;
	while(le+1<ri)
	{
		int mid = (le + ri) / 2;
		if(query(mid,ri)) le = mid;
		else ri = mid;
	}
	//此时，le所在位置为0
	int pre = 1;
	for(int i=le+1;i<n;i++)
	{
		int tmp = query(le,i);
		if(tmp != pre) 
		{
			ans[i] = pre;
			for(int a=pre+1;a<tmp;a++)
				ans[ix.back()] = a,ix.pop_back();
		}
		else ix.push_back(i);
		pre = tmp;
	}
	for(int i=le-1;i>=0;i--)
	{
		int tmp;
		tmp = query(i,n-1);
		if(tmp != pre) 
		{
			ans[i] = pre;
			for(int a=pre+1;a<tmp;a++)
				ans[ix.back()] = a,ix.pop_back();
		}
		else ix.push_back(i);
		pre = tmp;
	}
	return ans;
}
//int main()
//{
//	freopen("perm2.in","r",stdin);
//	freopen("perm.out","w",stdout);
//	int c,t;
//	cin>>c>>t;
//	init(c,t);
//	while(t--)
//	{
//		int n;
//		cin>>n;
//		for(int i=0;i<n;i++) cin>>p[i];
//		vector<int> x = perm(n);
//		for(int i:x) cout<<i<<" ";
//	}
//	return 0;
//}