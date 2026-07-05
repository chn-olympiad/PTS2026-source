//two interactions!
//at least 68.4447?
//maybe 70~75
#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
using vi=vector<int>;
using pii=pair<int,int>;
map<pii,int> mp;
set<int> st;
vi ans;
int id,T,n;
void init(int c,int t){
	id=c,T=t;
	return ;
}
int ask(int l,int r){
	return mp[{l,r}] ? mp[{l,r}] : mp[{l,r}]=query(l,r);
}
void calc(int l,int r,int x){
	if (x==n) return ;
	if (ask(l,r)>x){
		int p=*st.lower_bound(l);
		ans[p]=x,st.erase(p),calc(l,r,x+1);
		return ;
	}
	if (ask(l,n-1)>x){
		int lo=r+1,hi=n-1,p;
		while (lo<=hi){
			int mid=lo+hi>>1;
			if (ask(l,mid)>x) p=mid,hi=mid-1;
			else lo=mid+1;
		}
		ans[p]=x,st.erase(p),calc(l,p,x+1);
	}
	else{
		int lo=0,hi=l-1,p;
		while (lo<=hi){
			int mid=lo+hi>>1;
			if (ask(mid,r)>x) p=mid,lo=mid+1;
			else hi=mid-1;
		}
		ans[p]=x,st.erase(p),calc(p,r,x+1);
	}
}
vi perm(int nn){
	n=nn,mp.clear(),st.clear(),ans.resize(n,0);
	for (int i=0;i<n;++i)
		st.insert(i);
	int l=0,r=n-1;
	while (l<r){
		int mid=l+r>>1;
		if (ask(l,mid)) r=mid;
		else l=mid+1;
	}
	if (id==11 || id==12){
		for (int i=1;i<n;++i){
			if (ask(l,r+1)>i) ans[++r]=i;
			else ans[--l]=i;
		}
		return ans;
	}
	st.erase(l),ans[l]=0,calc(l,l,1);
	return ans;
}