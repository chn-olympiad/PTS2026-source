#include "perm.h"
#include<bits/stdc++.h>
//#define int long long
#define c(x) cerr<<#x<<"="<<x<<endl;
#define ull unsigned long long
#define lowbit(x) (x&-x)
using namespace std;
const int N=3e4+10;

int op=0;
//int query(int l,int r)
//{
//	return 1;
//}
void init(int c, int t) {
	if(9<=c&&c<=10) op=1;
    return;
}
int dfs(int l,int r)
{
	if(l==r) return l;
	int mid=l+r>>1;
	int t=query(l,mid);
	cout<<endl;
	if(t>0) return dfs(l,mid);
	else return dfs(mid+1,r);
}
int qu[N];
vector<int> perm(int n) {
  	vector<int> ans(n,0);
   	
   	set<int> vis,pos;
   	for(int i=0;i<n;i++)	pos.insert(i);
   	for(int i=1;i<n;i++)	vis.insert(i);
   	int cur=1;

	int zer=0;
	if(!op) zer=dfs(0,n-1);
	pos.erase(zer);
	if(op!=1)
	{
		for(int i=zer;i>=0;i--)
		{
			qu[i]=query(i,n-1);
			cout<<endl;
			if(i!=zer&&qu[i]!=qu[i+1])
			{
				ans[i]=qu[i+1];
				pos.erase(i);
				vis.erase(qu[i+1]);	
			} 
		}
	}
	
	for(int i=zer;i<n;i++)
	{
		qu[i]=query(0,i);
		cout<<endl;
		if(i!=zer&&qu[i]!=qu[i-1])
		{
			ans[i]=qu[i-1];
			pos.erase(i);
			vis.erase(qu[i-1]);	
		} 
	}
	vector<int> er;
	if(pos.size())
	{
		int l=-1,r=0;
		
		while(r<n)
		{
			while(ans[r]==0&&r!=zer) r++;
			if(l<r-1)
			{
				int minn=max(ans[max(l,0)],ans[r]);
				auto st=vis.lower_bound(minn);
				
				for(int i=l+1;i<=r-1;i++)
				{
					ans[i]=(*st);
					er.push_back(*st);
					st=next(st);
				}
				for(auto to:er) vis.erase(to);
				er.clear();
			}
			l=r,r++;
		}
	}
    return ans;
}
//signed main()
//{
//	return 0;
// } 
//±ðÍüË¢ÐÂ»º³åÇø 
