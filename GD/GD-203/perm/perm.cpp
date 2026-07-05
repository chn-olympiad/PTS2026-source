#include<bits/stdc++.h>
#include "perm.h"
//ext/pb_ds/priority_queue.hpp ::point_iterator
using namespace std;
map<pair<int,int>,int>asks;
int cc,tt,test=0;
void init(int c, int t) {
	//do sth
	cc=c,tt=t;
    return;
}
int testq(int l,int r){
	if(asks.find({l,r})!=asks.end()){
		return asks[{l,r}];
	}
	return asks[{l,r}]=query(l,r);
}
vector<int> perm(int n) {
	//test++;//cout<<"test: "<<test<<endl;
	//0-index!!!!!
	vector<int>ans(n,-1);
	//vector<int>put(n,0);
	vector<int>nxt(n,0);
	vector<pair<int,int>>range(n,{0,n-1});
	int mex=0;
	asks.clear();
	int lm=n-1,rm=0;
	asks[{0,n-1}]=n;
	//find 0's pos
	int l=0,r=n-1;
	if(cc==9||cc==10)l=r=0;
	while(l<r){
		int mid=(l+r)>>1;
		int que=testq(l,mid);
		for(int i=que-1;i>mex;i--){
			if(l>range[i].first||mid<range[i].second){
				range[i].first=max(range[i].first,l);
				range[i].second=min(range[i].second,mid);
			}else break;
		}
		if(que>mex){
			//this num is in l-mid
			r=mid;
		}else{
			l=mid+1;
		}
	}
	//assert(l==r);
	lm=rm=l;
	mex=1;
	ans[l]=0;
	while(mex<n){
		//find mex's pos
		bool flag=0;
		if(rm<n-1 && (range[mex].first>=lm || ((flag=1)&&testq(lm,n-1)>mex))){
			if(flag)for(int i=testq(lm,n-1)-1;i>mex;i--){
				if(lm>range[i].first||n-1<range[i].second){
					range[i].first=max(range[i].first,lm);
					range[i].second=min(range[i].second,n-1);
				}else break;
			}
			l=max(rm+1,range[mex].first),r=min(n-1,range[mex].second);
			if(cc==11||cc==12)r=l;
			while(l<r){
				int mid=(l+r)>>1;
				int que=testq(lm,mid);
				for(int i=que-1;i>mex;i--){
					if(lm>range[i].first||mid<range[i].second){
						range[i].first=max(range[i].first,lm);
						range[i].second=min(range[i].second,mid);
					}else break;
				}
				if(que>mex){
					//this num is in l-mid
					r=mid;
				}else{
					l=mid+1;
				}
			}
			//assert(l==r);
			//mex is at l
			//put[mex]=1;
			ans[l]=mex;
			rm=l;
			mex=testq(lm,l);
//			cout<<"msg from perm.cpp[rm+1 - n-1]: ";
//			for(int x:ans)cout<<x<<" ";
//			cout<<"is the ans\n";
//			cout<<"l = "<<l<<" lm = "<<lm<<" rm = "<<rm<<" ans[l] = "<<ans[l]<<" mex = "<<mex<<endl;
			for(int i=ans[l]+1,p=lm;i<=mex-1;i++){
				while(ans[p]>=0)p=((nxt[p])?nxt[p]:p+1);
				ans[p]=i;
				nxt[lm]=p+1;
			}
		}else{
			if(flag)for(int i=testq(lm,n-1)-1;i>mex;i--){
				if(lm>range[i].first||n-1<range[i].second){
					range[i].first=max(range[i].first,lm);
					range[i].second=min(range[i].second,n-1);
				}else break;
			}
			l=max(0,range[mex].first),r=min(lm-1,range[mex].second);
			if(cc==11||cc==12)l=r;
			while(l<r){
				int mid=(l+r)>>1;
				int que=testq(mid+1,rm);
				for(int i=que-1;i>mex;i--){
					if(mid+1>range[i].first||rm<range[i].second){
						range[i].first=max(range[i].first,mid+1);
						range[i].second=min(range[i].second,rm);
					}else break;
				}
				if(que>mex){
					//this num is in mid+1-r
					l=mid+1;
				}else{
					r=mid;
				}
			}
			//assert(l==r);
			ans[l]=mex;
			lm=l;
			mex=testq(lm,rm);
//			cout<<"msg from perm.cpp[0 - lm-1]: ";
//			for(int x:ans)cout<<x<<" ";
//			cout<<"is the ans\n";
//			cout<<"l = "<<l<<" lm = "<<lm<<" rm = "<<rm<<" ans[l] = "<<ans[l]<<" mex = "<<mex<<endl;
			for(int i=ans[l]+1,p=lm;i<=mex-1;i++){
				while(ans[p]>=0)p=((nxt[p])?nxt[p]:p+1);
				ans[p]=i;
				nxt[lm]=p+1;
			}
		}
	}
//	cout<<"msg from perm.cpp: ";
//	for(int x:ans)cout<<x<<" ";
//	cout<<"is the ans\n";
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall -Wextra
//cd /d D:\GD-203\perm
//TeamA$2026SX_Day2*AC~
//09:47 goto t2
