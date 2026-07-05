#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
typedef pair<int,int> PII;
const int N=3e4+5;
vector<int> ans;
bool use[N];
priority_queue<PII,vector<PII>,greater<PII> > q;
vector<int> perm(int n) {
	ans.clear();
	ans.resize(n);
	while(!q.empty()) q.pop();
	for(int i=0;i<n;i++) ans[i]=-1,use[i]=false;
	int lst=n,pos0=0;
	for(int i=0;i<n;i++){
		int x=query(i+1,n-1);
		if(!x){
			ans[pos0=i]=0;
			break;
		}
		if(lst>x) ans[i]=x,use[x]=true,lst=x;
		else q.push(PII(lst,i));
	}
	lst=n;
	for(int i=n-1;i>pos0;i--){
		int x=query(0,i-1);
		if(lst>x) ans[i]=x,use[x]=true,lst=x;
		else q.push(PII(lst,i));
	}
	for(int i=1;i<n;i++){
		if(use[i]) continue;
		ans[q.top().second]=i;
		q.pop();
	}
	return ans;
}
