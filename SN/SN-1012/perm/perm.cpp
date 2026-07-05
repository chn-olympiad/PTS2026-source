//SN-1012 刘昱辰 西安市铁一中学
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=30000;
int pos[MAXN+5];
int llim,rlim,gn,gc;
map<pair<int,int>,int>hq;
void init(int c, int t){
	gc=c;
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
	return;
}
//bool operator==(pair<int,int> a,pair<int,int> b){
//	return (a.first==b.first && a.second==b.second);
//}
int queryy(int l,int r){
	int tmp=hq[make_pair(l,r)];
	if(tmp!=0){
		if(tmp==gn+1) return 0;
		else return tmp;
	}else{
		hq[make_pair(l,r)]=query(l,r);
		return hq[make_pair(l,r)];
	}
}
int find0(int l,int r){
	if(l==r) return l;
	if(l>r) return -1;
	int mid=(l+r)/2;
	if(queryy(l,mid)>0) return find0(l,mid);
	else return find0(mid+1,r);
}
int finda(int x,int l,int r){
	if(l==r) return l;
	int mid=(l+r)/2;
	if(queryy(mid+1,rlim)>x) return finda(x,mid+1,r);
	else return finda(x,l,mid);
}
int findb(int x,int l,int r){
	if(l==r) return l;
	int mid=(l+r)/2;
	if(queryy(llim,mid)>x) return findb(x,l,mid);
	else return findb(x,mid+1,r);	
}
std::vector<int> perm(int n){
	gn=n;
	hq.clear();
	vector<int>ret(n);
	memset(pos,0,sizeof(pos));
	llim=0x3f3f3f3f,rlim=0xc0c0c0c0;
	if(gc==9 || gc==10) pos[0]=0;
	else pos[0]=find0(0,n-1);
	llim=min(llim,pos[0]);
	rlim=max(rlim,pos[0]);
	ret[pos[0]]=n+1;
	for(int i=1;i<n-1;i++){
		if(queryy(llim,rlim)>i){
			for(int j=llim+1;j<rlim;j++){
				if(ret[j]==0){
					pos[i]=j;
					break;
				}
			}
		}else{
			if(queryy(0,rlim)>i) pos[i]=finda(i,0,llim-1);
			else pos[i]=findb(i,rlim+1,n-1);
		}
		llim=min(llim,pos[i]);
		rlim=max(rlim,pos[i]);
		ret[pos[i]]=i;		
	}
	for(int i=0;i<n;i++){
		if(ret[i]==0){
			ret[i]=n-1;
			break;
		}
	}
	ret[pos[0]]=0;
	return ret;
}
