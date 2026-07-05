#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int testid;
void init(int c, int t) {
	testid=c;
    return;
}
vector<int>b,c;
int nn;
int checkb(int x){
	if(b[x]==-1)b[x]=query(0,x);
	return b[x];
}
int checkc(int x){
	if(c[x]==-1)c[x]=query(x,nn-1);
	return c[x];
}
std::vector<int> perm(int n) {
	nn=n;
	b.clear();
	c.clear();
	for(int i=1;i<=n;i++){
		b.push_back(-1);
		c.push_back(-1);
	}
	map<int,int>mp;
    vector<int>a(n,-1);
    //testid 9 or 10
if(testid==9||testid==10){
	a[0]=0;
	set<int>st;
	for(int i=0;i<n;i++)st.insert(i);
	st.erase(0);
	for(int i=0;i<n;i++){
		checkb(i);
	}
	int maxn=0;
	for(int i=1;i<n;i++){
		if(checkb(maxn)>i){
			auto it=st.lower_bound(0);
			a[*it]=i;
			st.erase(it);
			continue;
		}
		int l=maxn+1,r=n-1,pos;
		while(l<=r){
				int mid=(l+r)/2;
				if(checkb(mid)>i)pos=mid,r=mid-1;
				else l=mid+1;
		}
		a[pos]=i;
		st.erase(pos);
		maxn=max(maxn,pos);
	}
	return a;
}
//testid 11 or 12
if(testid==11||testid==12){
	int lz=0,rz=n-1,xz;
    //find 0 first
    while(lz<=rz){
    	int mid=(lz+rz)/2;
    	//cout<<mid<<" "<<b[mid]<<endl;
    	if(checkb(mid)==0)lz=mid+1;
    	else xz=mid,rz=mid-1;
	}
	a[xz]=0;
	mp[0]=1;
	set<int>st;
	for(int i=0;i<n;i++)st.insert(i);
	st.erase(xz);
	int maxn=xz,minn=xz;
	for(int i=1;i<n;i++){
		if(maxn!=n&&checkb(maxn)==i&&checkb(maxn+1)>i){
			a[maxn+1]=i;
			maxn++;
		}else{
			a[minn-1]=i;
			minn--;
		}
	}
	return a;
}
    int lz=0,rz=n-1,xz;
    //find 0 first
    while(lz<=rz){
    	int mid=(lz+rz)/2;
    	//cout<<mid<<" "<<b[mid]<<endl;
    	if(checkb(mid)==0)lz=mid+1;
    	else xz=mid,rz=mid-1;
	}
	a[xz]=0;
	mp[0]=1;
	set<int>st;
	for(int i=0;i<n;i++)st.insert(i);
	st.erase(xz);
    int maxn=xz,minn=xz;
    for(int i=1;i<n;i++){
    	int pos;
    	if(checkb(maxn)>i){
    		if(checkc(minn)>i){
    			//in intervals
    			auto it=st.lower_bound(minn);
    			a[*it]=i;
    			//cout<<"we guess "<<i<<" in pos"<<(*it)<<endl;
    			st.erase(it);
    			continue;
			}
			int l=0,r=minn-1;
			while(l<=r){
				int mid=(l+r)/2;
				if(checkc(mid)>i)pos=mid,l=mid+1;
				else r=mid-1;
			}
		}else{
		int l=maxn+1,r=n-1;
		while(l<=r){
			int mid=(l+r)/2;
			if(checkb(mid)>i)pos=mid,r=mid-1;
			else l=mid+1;
		}
		}
		a[pos]=i;
		//cout<<"we find "<<i<<" in pos "<<pos<<endl;
		mp[i]=1;
		st.erase(pos);
		minn=min(minn,pos);
		maxn=max(maxn,pos);
	}
	return a;
}
