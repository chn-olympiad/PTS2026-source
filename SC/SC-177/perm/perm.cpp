#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int cnum;
void init(int c, int t) {
	cnum=c;
    return;
}
int tmp[N];
std::vector<int> perm(int n) {
    std::vector<int> ans;
    map<pair<int,int>,int> qry;
    int l,r;l=r=0;
    memset(tmp,-1,sizeof tmp);
	if(cnum==9||cnum==10)l=r=1;
    else{
    	l=1;r=n;
		while(l<r){
			int mid=(l+r)/2;
			int q;
			if(qry[{0,mid-1}]==0)qry[{0,mid-1}]=query(0,mid-1)+1;
			q=qry[{0,mid-1}]-1;
			if(q>=1)r=mid;
			else l=mid+1;
		}
	}
	int cnt=1;tmp[l]=0;
	while(l>1||r<n){
		bool flag=0;
		if(qry[{0,r-1}]==0)qry[{0,r-1}]=query(0,r-1)+1;
		int comp=qry[{0,r-1}]-1;
		if(comp>cnt)flag=1;
		if(flag){
			int ll=1,rr=l-1;
			int ntmp=0;
			while(ll<rr){
				int mid=(ll+rr+1)/2;
				if(qry[{mid-1,r-1}]==0)qry[{mid-1,r-1}]=query(mid-1,r-1)+1;
				ntmp=qry[{mid-1,r-1}]-1;
				if(ntmp-1>=cnt)ll=mid;
				else rr=mid-1;
			}
			if(qry[{ll-1,r-1}]==0)qry[{ll-1,r-1}]=query(ll-1,r-1)+1;
			int tgt=qry[{ll-1,r-1}]-1;
			for(int i=ll;cnt<=tgt-1;cnt++){
				while(i<=r&&tmp[i]!=-1)i++;
				tmp[i]=cnt;
			}
			l=ll;
		}else{
			int ll=r+1,rr=n,ntmp=0;
			while(ll<rr){
				int mid=(ll+rr)/2;
				if(qry[{l-1,mid-1}]==0)qry[{l-1,mid-1}]=query(l-1,mid-1)+1;
				ntmp=qry[{l-1,mid-1}]-1;
				if(ntmp-1>=cnt)rr=mid;
				else ll=mid+1;
			}
			if(qry[{l-1,rr-1}]==0)qry[{l-1,rr-1}]=query(l-1,rr-1)+1;
			int tgt=qry[{l-1,rr-1}]-1;
			for(int i=rr;cnt<=tgt-1;cnt++){
				while(i>=l&&tmp[i]!=-1)i--;
				tmp[i]=cnt;
			}
			r=rr;
		}
	}
	for(int i=1;i<=n;i++){
		ans.push_back(tmp[i]);
	}
    return ans;
}