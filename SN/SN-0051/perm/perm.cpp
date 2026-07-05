#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int C;
map<pair<int,int>,int> Q;
set<int> st;

void init(int c,int t)
{
	C = c;
    return;
}

inline int Que(int l,int r)
{
	if(Q.find(make_pair(l,r))==Q.end())
	{
		return Q[make_pair(l,r)] = query(l,r);
	}
	return Q[make_pair(l,r)];
}

inline void inany(vector<int> &ans,vector<int> &tmp,int l,int r)
{
	for(int i = 0;i<tmp.size();i++)
	{
		int x = tmp[i];
		set<int>::iterator it = st.lower_bound(l);
		ans[*it] = x,st.erase(*it);
	}
}

vector<int> perm(int n)
{
	Q.clear(),st.clear();
	for(int i = 0;i<n;i++)
	{
		st.insert(i);
	}
	vector<bool> falg;
	vector<int> ans;
	falg.resize(n),ans.resize(n);
	int it = 1e9;
	if(C==11||C==12)
	{
		int l = 0,r = n - 1,vul;
		while(l<=r)
		{
			int mid = (l+r)>>1;
			if(Que(0,mid)>0)
			{
				it = min(it,mid);
				r = mid - 1;
			}
			else
			{
				l = mid + 1;
			}
		}
		ans[it] = 0;
		l = r = it,vul = 1;
		while(vul!=n)
		{
			if(l==0)
			{
				ans[++r] = vul++;
			}
			else if(r==n-1)
			{
				ans[--l] = vul++;
			}
			else
			{
				if(Que(l-1,r)==vul+1)
				{
					ans[--l] = vul++;
				}
				else
				{
					ans[++r] = vul++; 
				}
			}
		}
		return ans;
	}
	else
	{
		if(C==9||C==10)
		{
			it = 0;
		}
		else
		{
			int l = 0,r = n - 1;
			while(l<=r)
			{
				int mid = (l+r)>>1;
				if(Que(0,mid)>0)
				{
					it = min(it,mid);
					r = mid - 1;
				}
				else
				{
					l = mid + 1;
				}
			}
		}
		fill(ans.begin(),ans.end(),1e9);
		falg[0] = 1,ans[it] = 0,st.erase(it);
		int l = it,r = it,vul = 1;
		while(1)
		{
			if(l==0&&r==n-1)
			{
				return ans;
			}
			if(l==0)
			{
				int L = r + 1,R = n - 1,it = r;
				while(L<=R)
				{
					int mid = (L+R)>>1;
					if(Que(l,mid)>vul)
					{
						R = mid - 1;
					}
					else
					{
						it = max(it,mid),L = mid + 1;
					}
				}
				ans[it+1] = vul,st.erase(it+1);
				int x = Que(l,it+1);
				vector<int> tmp;
				for(int i = vul+1;i<x;i++)
				{
					tmp.push_back(i);
				}
				r = it + 1,vul = x;
				inany(ans,tmp,l,r);
			}
			else if(r==n-1)
			{
				int L = 0,R = l - 1,it = l;
				while(L<=R)
				{
					int mid = (L+R)>>1;
					if(Que(mid,r)>vul)
					{
						L = mid + 1;
					}
					else
					{
						it = min(it,mid),R = mid - 1;
					}
				}
				ans[it-1] = vul,st.erase(it-1);
				int x = Que(it-1,r);
				vector<int> tmp;
				for(int i = vul+1;i<x;i++)
				{
					tmp.push_back(i);
				}
				l = it - 1,vul = x;
				inany(ans,tmp,l,r);
			}
			else
			{
				if(Que(0,r)>vul)
				{
					int L = 0,R = l - 1,it = l;
					while(L<=R)
					{
						int mid = (L+R)>>1;
						if(Que(mid,r)>vul)
						{
							L = mid + 1;
						}
						else
						{
							it = min(it,mid),R = mid - 1;
						}
					}
					ans[it-1] = vul,st.erase(it-1);
					vector<int> tmp;
					int x = Que(it-1,r);
					for(int i = vul+1;i<x;i++)
					{
						tmp.push_back(i);
					}
					l = it - 1,vul = x;
					inany(ans,tmp,l,r);
				}
				else
				{
					int L = r + 1,R = n - 1,it = r;
					while(L<=R)
					{
						int mid = (L+R)>>1;
						if(Que(l,mid)>vul)
						{
							R = mid - 1;
						}
						else
						{
							it = max(it,mid),L = mid + 1;
						}
					}
					ans[it+1] = vul,st.erase(it+1);
					vector<int> tmp;
					int x = Que(l,it+1);
					for(int i = vul+1;i<x;i++)
					{
						tmp.push_back(i);
					}
					r = it + 1,vul = x;
					inany(ans,tmp,l,r);
				}
			}
		}
	}
}

