#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#include <set>
#include "perm.h"
using namespace std; 

int query(int l,int r);
int getval(int l,int r){
	l--;
	r--;
	if(l>r){
		return 0;
	}else{
		//printf("[%d %d]\n",l,r);
		return query(l,r);
	}
}
void init(int c,int t){
	
}
int prf[30010],suf[30010],res[30010];
set<int> st;
vector<int> perm(int n){
	st=set<int>();
	for(int i=1;i<=n;i++){
		res[i]=-1;
		st.insert(i);
	}
	prf[0]=suf[n+1]=2e9;
	int pos0;
	for(int i=1;i<=n;i++){
		prf[i]=getval(i+1,n);
		if(prf[i]!=prf[i-1]){
			res[i]=prf[i];
			st.erase(prf[i]);
		}
		if(prf[i]==0){
			pos0=i;
			break;
		}
	}
	for(int i=n;i>pos0;i--){
		suf[i]=getval(1,i-1);
		if(suf[i]!=suf[i+1]){
			res[i]=suf[i];
			st.erase(suf[i]);
		}
	}
	vector<int> ret;
	for(int i=1;i<=n;i++){
		if(!~res[i]){
			res[i]=*st.lower_bound(i<=pos0?prf[i]:suf[i]);
			st.erase(res[i]);
		}
		ret.push_back(res[i]);
		//printf("[%lld]",res[i]);
	}
	return ret;
}
