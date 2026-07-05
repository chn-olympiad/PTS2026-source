#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> t;
	std::vector<int> p,minn(n+1);
	struct node{
		int pos,mnum;
	};
	std::vector<node> q;
	for(int i=0,lst=0x3f3f3f3f;i<n-1;i++){
		if(lst==0){
			t.push_back(-1);
			continue;
		}
		int res=query(i+1,n-1);
		if(res<lst)t.push_back(lst=res);
		else t.push_back(-1);
		minn[i]=lst;
	}
    t.push_back(-1);
	for(int i=n-1,lst=0x3f3f3f3f;i>0;i--){
		if(t[i]==0)lst=0;
		if(lst==0){
		    if(t[i]==-1)q.push_back({i,minn[i]});
		    else p.push_back(t[i]);
		    continue;			
		}
		int res=query(0,i-1);
		if(res<lst)t[i]=lst=res;
		minn[i]=std::max(minn[i],lst);
		if(t[i]==-1)q.push_back({i,minn[i]});
		else p.push_back(t[i]);
	}
	if(t[0]!=-1)p.push_back(t[0]);
	sort(p.begin(),p.end());
	sort(q.begin(),q.end(),[](node A,node B){
		return A.mnum < B.mnum;
	});
	for(int i=0,j=1;i<q.size();i++){
		while(j<p.size()&&p[j-1]+1==p[j])j++;
		t[q[i].pos]=p[j-1]+1;
		p[j-1]++;
	}
    return t;
}
