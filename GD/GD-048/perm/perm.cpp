#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
int C;
void init(int c,int T){
	C=c;
}
int solve0(int l,int r){
	if(l==r)return l;
	int mid=(l+r)>>1;
	if(query(l,mid))return solve0(l,mid);
	return solve0(mid+1,r);
}
int ans0[30005],x;
set<int> S;
vector<int> perm(int n){
	vector<int> ret(n);S.clear();
	if(C==11||C==12){
		int l=0,r=n-1;
		for(int i=n-1;i;--i)
		if(query(l,r-1)==i)ret[r]=i,--r;
		else ret[l]=i,++l;
		ret[l]=0;
		return ret;
	}
	if(C==9||C==10)x=0;
	else x=solve0(0,n-1);
	ret[x]=0,ans0[x]=1;
	for(int i=0;i<n;++i)
	if(i!=x)S.emplace(i);
	for(int l=x,r=x,y,i=1,now=1,tmp=0;i<n;++i){
		if(now>i){
			y=*S.lower_bound(l),S.erase(y),ret[y]=i;
			continue;
		}
		if(l>0&&tmp!=i&&(r==n-1||tmp>i||(tmp=query(0,r))>i)){
			int j=0;
			while((now=query(l-(1<<j),r))<=i){
				++j;
				if(l-(1<<j)<=0){now=-1;break;}
			}
			l-=(1<<j);
			for(int k=j-2,ne;k>=0;--k){
				if(l+(1<<k)<=0)l+=(1<<k);
				else{
					ne=query(l+(1<<k),r);
					if(ne>i)l+=(1<<k),now=ne;
				}
			}
			if(now==-1)now=tmp=query(0,r);
			ret[l]=i,S.erase(l);
		}
		else{
			while(now<=i)++r,now=query(l,r);
			ret[r]=i,S.erase(r);
		}
	}
	return ret;
}/*

*/
