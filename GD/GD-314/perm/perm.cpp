#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

bool subC,subA;
void init(int c, int t) {
	if (c==9 || c==10) subA=true;
	else subA=false;
	if (c==13 || c==14) subC=true;
	else subC=false;
    return;
}
const int N=30010;
int n;

namespace SubtaskC
{
	int getid(int x,int y) { return (x-1)*n+y; }
	unordered_map<int,int> mp;
	int ask(int l,int r)
	{
		//cout << "ask " << l << " " << r << "\n";
	  	int id=getid(l,r);
		if (mp.count(id)) return mp[id];
		return mp[id]=query(l,r);
	}
	
	int getposL(int p,int R,int x)
	{
		if (ask(0,R)<=x) return -1;
		int l=0,r=p,res; 
		while (l<=r)
		{
			int mid=(l+r)>>1;
			if (ask(mid,R)>x) res=mid,l=mid+1;
			else r=mid-1;
		}
		return res;
	}
	int getposR(int L,int p,int x)
	{
		if (ask(L,n-1)<=x) return -1;
		int l=p,r=n-1,res;
		while (l<=r)
		{
			int mid=(l+r)>>1;
			if (ask(L,mid)>x) res=mid,r=mid-1;
			else l=mid+1;
		}
		return res;
	}
	set<int> st;
	vector<int> work() {
		vector<int> ans; ans.resize(n); mp.clear();
		int p0=getposR(0,0,0); int l=p0,r=p0,mex=1; ans[p0]=0;
		for (;;)
		{
			//cout << l << " " << r << " " << mex << "\n";
			int lp=getposL(l,r,mex);
			int rp=getposR(l,r,mex);
			if (lp!=-1)  
			{
				int lst=mex+1,cur=ask(lp,r);
				for (int i=lp+1;i<l;i++) st.insert(i);
				for (int i=lst;i<cur;i++) 
				{
					auto it=st.begin(); int o=*it;
					ans[o]=i,st.erase(it);
				} 
				l=lp,ans[lp]=mex,mex=cur;
			}
			else if (rp!=-1) 
			{
				int lst=mex+1,cur=ask(l,rp);
				for (int i=r+1;i<rp;i++) st.insert(i);
				for (int i=lst;i<cur;i++)
				{
					auto it=st.begin(); int o=*it;
					ans[o]=i,st.erase(it);
				}
				r=rp,ans[rp]=mex,mex=ask(l,rp);
			}
			else break;
		}
	//	for (int x : ans) cout << x << " ";
	//	cout << "\n";
		return ans;
	}
}

namespace Mine
{
	int getid(int x,int y) { return (x-1)*n+y; }
	unordered_map<int,int> mp;
	int ask(int l,int r)
	{
		//cout << "ask " << l << " " << r << "\n";
	  	int id=getid(l,r);
		if (mp.count(id)) return mp[id];
		return mp[id]=query(l,r);
	}
	
	int get0()
	{
		int l=0,r=n-1,res;
		while (l<=r) 
		{
			int mid=(l+r)>>1;
			if (ask(0,mid)>0) res=mid,r=mid-1;
			else l=mid+1;
		}
		return res;
	}
	
	int mx[N]; bool flag;
	bool judge(int l,int r,int x)
	{
		if (!flag) 
		{
			if (mx[l]>x) return 1;
			else return 0;
		}
		else
		{
			if (mx[r]>x) return 0;
			else return 1;
		}
	}
	
	int getposL(int p,int R,int x)
	{
		for (int i=p-1;~i;i--) 
			if (ask(i,R)>x) return i;
		return -1;
	}
	int getposR(int L,int p,int x)
	{
		for (int i=p+1;i<n;i++) 
			if (ask(L,i)>x) return i;
		return -1;
	}
	set<int> st; 
	vector<int> work() {
		vector<int> ans; ans.resize(n); mp.clear();
		int p0=(subA ? 0 : get0()); int l=p0,r=p0,mex=1; ans[p0]=0;
		//cout << "---\n";
		
		int ll=p0+1, rr=n-p0;
		if (ll<rr) { flag=0; for (int i=0;i<=p0;i++) mx[i]=ask(i,n-1); }
		else { flag=1; for (int i=p0;i<n;i++) mx[i]=ask(0,i); }
		for (;;)
		{
			//cout << l << " " << r << " " << mex << "\n";
			bool ret=judge(l,r,mex);
			if (l>0 && ret==0)  
			{
				int lp=getposL(l,r,mex);
				int lst=mex+1,cur=ask(lp,r);
				for (int i=lp+1;i<l;i++) st.insert(i);
				for (int i=lst;i<cur;i++) 
				{
					auto it=st.begin(); int o=*it;
					ans[o]=i,st.erase(it);
				} 
				l=lp,ans[lp]=mex,mex=cur;
			}
			else if (r<n-1 && ret==1)
			{
				int rp=getposR(l,r,mex);
				int lst=mex+1,cur=ask(l,rp);
				for (int i=r+1;i<rp;i++) st.insert(i);
				for (int i=lst;i<cur;i++)
				{
					auto it=st.begin(); int o=*it;
					ans[o]=i,st.erase(it);
				}
				r=rp,ans[rp]=mex,mex=ask(l,rp);
			}
			else break;
		}
	//	for (int x : ans) cout << x << " ";
	//	cout << "\n";
		return ans;
	}
}

vector<int> perm(int nn) {
	n=nn; 
	
	if (subC) return SubtaskC::work();
	else return Mine::work();
}

/*

0 1
6
4 2 3 5 0 1

*/
