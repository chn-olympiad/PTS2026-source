#include "perm.h"
#include <queue>
#include <iostream>
using namespace std;
void init(int c,int t){return;}
vector<int> perm(int n){
	int evernight=n;
	int ll=0,rr=n-1;
	while(ll<rr){
		int mid=(ll+rr)>>1;
		if(query(ll,mid)>0) rr=mid;
		else ll=mid+1;
	}
	int l=rr,r=rr,now=0,nq=1;
	int lq=query(0,r),rq=query(l,n-1);
	deque<int> q;
	vector<int> ans(n);
	for(;l>0||r<n-1;){
		if(lq>rq){
			int tmp=lq;
			do{
				lq=query(--l,r);
				if(lq!=nq){
					nq=lq,ans[l]=++now;
					while(now<nq-1){
						ans[q.front()]=++now;
						q.pop_front();
					}
				}
				else q.push_back(l);
			}while(lq<tmp);
			rq=query(l,n-1);
		}
		else{
			int tmp=rq;
			do{
				rq=query(l,++r);
				if(rq!=nq){
					nq=rq,ans[r]=++now;
					while(now<nq-1){
						ans[q.front()]=++now;
						q.pop_front();
					}
				}
				else q.push_back(r);
			}while(rq<tmp);
			lq=query(0,r);
		}
	}
//	for(int i=0;i<n;i++) cout<<ans[i]<<' ';
//	cout<<'\n';
	return ans;
}
