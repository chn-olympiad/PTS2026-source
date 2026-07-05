#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int c;
void init(int cc,int t)
{
	c=cc;
	return ;
}
vector<int> work1(int n)
{
	vector<int> ans(n,-1);deque<int> Q; 
	int l=0,r=0;ans[l]=0;
	for(int i=2;i<=n;i++){
		for(int j=r+1;j<n;j++){
			int x=query(l,j);Q.push_back(j);
			if(x>=i){
				int tmp=i-1;
				while(Q.size()&&tmp<=x-1) {
					ans[Q.back()]=tmp,tmp++;
					Q.pop_back();
				}
				r=j,i=x;break;
			}
		}
	}
	return ans;
}
vector<int> work2(int n)
{
	vector<int> ans(n,-1);
	int l=0,r=n-1;
	while(l!=r)
	{
		int mid=l+r>>1;
		int x=query(l,mid);
		if(x==0) l=mid+1;
		else r=mid;
	}
	ans[l]=0;
	for(int i=2;i<=n;i++){
		int x=0;
		if(l>0) x=query(l-1,r);
		if(x>=i) l--,ans[l]=i-1;
		else r++,ans[r]=i-1;
	}
	return ans;
}
vector<int> perm(int n)
{
	if(c==9||c==10) {return work1(n);}
	if(c==11||c==12) {return work2(n);}
	vector<int> ans(n,-1);deque<int> Q;
	int l=0,r=n-1;
	while(l!=r)
	{
		int mid=l+r>>1;
		int x=query(l,mid);
		if(x==0) l=mid+1;
		else r=mid;
	}
	ans[l]=0;
	for(int i=2;i<=n;i++){
		if(l>n-r-1){
			int x=0;
			if(l) x=query(0,r);
			if(x>=i){
				int L=0,R=l-1,tmp1=0,tmp2=0;
				while(L<=R)
				{
					int Mid=L+R>>1,xx=query(Mid,r);
					if(xx>=i) L=Mid+1,tmp1=Mid,tmp2=xx;
					else R=Mid-1;
				}
				for(int j=l-1;j>=tmp1;j--) Q.push_front(j);
				int tmp=i-1;
				while(Q.size()&&tmp<=tmp2-1) {
					ans[Q.front()]=tmp,tmp++;
					Q.pop_front();
				}
				l=tmp1,i=tmp2;
			}
			else {
				int L=r+1,R=n-1,tmp1=0,tmp2=0;
				while(L<=R)
				{
					int Mid=L+R>>1,xx=query(l,Mid);
					if(xx>=i) R=Mid-1,tmp1=Mid,tmp2=xx;
					else L=Mid+1;
				}
				for(int j=r+1;j<=tmp1;j++) Q.push_back(j);
				int tmp=i-1;
				while(Q.size()&&tmp<=tmp2-1) {
					ans[Q.back()]=tmp,tmp++;
					Q.pop_back();
				}
				r=tmp1,i=tmp2;
			}
		}
		else {
			int x=0;
			if(r<n-1) x=query(l,n-1);
			if(x>=i) {
				int L=r+1,R=n-1,tmp1=0,tmp2=0;
				while(L<=R)
				{
					int Mid=L+R>>1,xx=query(l,Mid);
					if(xx>=i) R=Mid-1,tmp1=Mid,tmp2=xx;
					else L=Mid+1;
				}
				for(int j=r+1;j<=tmp1;j++) Q.push_back(j);
				int tmp=i-1;
				while(Q.size()&&tmp<=tmp2-1) {
					ans[Q.back()]=tmp,tmp++;
					Q.pop_back();
				}
				r=tmp1,i=tmp2;
			}
			else {
				int L=0,R=l-1,tmp1=0,tmp2=0;
				while(L<=R)
				{
					int Mid=L+R>>1,xx=query(Mid,r);
					if(xx>=i) L=Mid+1,tmp1=Mid,tmp2=xx;
					else R=Mid-1;
				}
				for(int j=l-1;j>=tmp1;j--) Q.push_front(j);
				int tmp=i-1;
				while(Q.size()&&tmp<=tmp2-1) {
					ans[Q.front()]=tmp,tmp++;
					Q.pop_front();
				}
				l=tmp1,i=tmp2;
			}
		}
	}
	return ans;
}
