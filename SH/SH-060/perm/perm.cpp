#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[30005],loc[30005];
void init(int c,int t){}
std::vector<int> perm(int n){
	memset(loc,-1,sizeof(loc));
	memset(a,-1,sizeof(a));
	int l=0,r=n-1;
	while(l<=r){
		int mid=(l+r>>1);
		if(query(0,mid)>=1)loc[0]=mid,r=mid-1;
		else l=mid+1;
	}
	if(query(0,loc[0])>=2){
		l=0,r=loc[0];
		while(l<=r){
			int mid=(l+r>>1);
			if(query(mid,loc[0])>=2)loc[1]=mid,l=mid+1;
			else r=mid-1;
		}
	}else{
		l=loc[0],r=n-1;
		while(l<=r){
			int mid=(l+r>>1);
			if(query(loc[0],mid)>=2)loc[1]=mid,r=mid-1;
			else l=mid+1;
		}
	}
	int le=min(loc[0],loc[1]),ri=max(loc[0],loc[1]);
	a[loc[0]]=0;a[loc[1]]=1;
	// printf("%d %d\n",loc[0],loc[1]);
	int x=query(le,ri),u=le;
	for(int i=2;i<x;i++){
		while(a[u]!=-1)u++;
		a[u]=i;loc[i]=u;u++;
	}
	for(int i=2;i<n;i++){
		if(loc[i]!=-1)continue;
		if(query(0,ri)>=i+1){
			l=0,r=le-1;
			while(l<=r){
				int mid=(l+r>>1);
				if(query(mid,ri)>=i+1)loc[i]=mid,l=mid+1;
				else r=mid-1;
			}
		}else{
			l=ri+1,r=n-1;
			while(l<=r){
				int mid=(l+r>>1);
				if(query(le,mid)>=i+1)loc[i]=mid,r=mid-1;
				else l=mid+1;
			}
		}
		a[loc[i]]=i;
		le=min(le,loc[i]);
		ri=max(ri,loc[i]);
		x=query(le,ri),u=le;
		for(int j=i+1;j<x;j++){
			while(a[u]!=-1)u++;
			a[u]=j;loc[j]=u;u++;
		}
	}
	// for(int i=0;i<n;i++)printf("%d ",a[i]);
	vector<int> g;
	for(int i=0;i<n;i++)g.push_back(a[i]);
	return g;
}