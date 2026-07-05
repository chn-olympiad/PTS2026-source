#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using PII=pair<int,int>;
using VI=vector<int>;
#define PB emplace_back
#define PPB pop_back
#define ALL(x) x.begin(),x.end()
#define MP make_pair
#define fi first
#define se second
#define endl '\n'

#include "perm.h"


void init(int SUB,int _)
{

}

vector<int> perm(int n)
{
	VI ans(n,-1);
	for(int i=n-2,ls=n;;i--)
	{
		int cr=query(0,i);
		if(cr!=ls)ans[i+1]=cr,ls=cr;
		if(!cr)break;
		if(!i){ans[0]=0;break;}
	}
	for(int i=1,ls=n;ans[i-1]!=0;i++)
	{
		int cr=query(i,n-1);
		if(cr!=ls)ans[i-1]=cr,ls=cr;
	}
	//cerr<<"ans = ";
	//for(int i:ans)cerr<<i<<" ";
	//cerr<<endl;

	set<int> st;
	for(int i=0;i<n;i++)st.insert(i);
	for(int i=0;i<n;i++)if(~ans[i])st.erase(ans[i]);

	for(int i=0,mn=n;ans[i]!=0;i++)
		if(~ans[i])mn=min(mn,ans[i]);
		else
		{
			auto it=st.upper_bound(mn);
			assert(it!=st.end());
			ans[i]=*it,st.erase(it);
		}
	for(int i=n-1,mn=n;ans[i]!=0;i--)
		if(~ans[i])mn=min(mn,ans[i]);
		else
		{
			auto it=st.upper_bound(mn);
			assert(it!=st.end());
			ans[i]=*it,st.erase(it);
		}
	//cerr<<"ans = ";
	//for(int i:ans)cerr<<i<<" ";
	//cerr<<endl;
	return ans;
}