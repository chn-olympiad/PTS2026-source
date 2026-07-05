#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
}
struct node{
	int val,l,r;
};
bool bj[30005];
set<pair<int,int>> s;
map<pair<int,int>,int> mp;
bool cmp(node x,node y){
	return x.l<y.l;
}
int Query(int l,int r){
	if(mp.find({l,r})!=mp.end()) return mp[{l,r}];
	else return mp[{l,r}]=query(l,r);
}
std::vector<int> perm(int n){
	vector<int> ans;
	s.clear(),mp.clear();
	vector<node> whe;
	ans.resize(n);
	for(int i=0;i<n;i++) bj[i]=0;
	int l=0,r=n-1,mid,rt=0;
	mp[{0,n-1}]=n;
	for(int i=n-1;i>=0;i--){
		if(Query(0,i)) rt=i;
		else break;
	}
	ans[rt]=0,bj[rt]=1;
	for(int i=0;i<rt;i++) mp[{0,i}]=0;
	for(int i=rt+1;i<n;i++) mp[{i,n-1}]=0;
	int L=rt,R=rt;
	for(int i=1;i<n;i++){
		if(Query(0,R)!=i&&Query(L,n-1)!=i){
			whe.push_back({i,L+1,R-1});
			continue;
		}
		if(Query(0,R)!=i){
			l=0,r=L-1,rt=0;
			while(l<=r){
				mid=(l+r)>>1;
				if(Query(mid,n-1)==i) r=mid-1;
				else rt=mid,l=mid+1;
			}
			L=rt,ans[rt]=i,bj[rt]=1;
		}else{
			l=R+1,r=n-1,rt=0;
			while(l<=r){
				mid=(l+r)>>1;
				if(Query(0,mid)==i) l=mid+1;
				else r=mid-1,rt=mid;
			}
			R=rt,ans[rt]=i,bj[rt]=1;
		}
	}
	sort(whe.begin(),whe.end(),cmp);
	int tot=0,len=whe.size()-1;
	for(int i=0;i<n;i++){
		while(tot<=len&&whe[tot].l<=i) s.insert({whe[tot].r,whe[tot].val}),tot++;
		if(bj[i]) continue;
		pair<int,int> x=*s.upper_bound({0,0});
		ans[i]=x.second,s.erase(x);
	}
	return ans;
}
