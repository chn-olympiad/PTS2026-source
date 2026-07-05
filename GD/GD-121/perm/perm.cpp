#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30005;
int a[N],que[N],bz[N];
void init(int c,int t){return ;}
int Query(int l,int r){return query(l-1,r-1);}
vector<int>perm(int n){
	int l=0,r=0;
	int ll=1,rr=n,mid;
	while(ll<=rr){
		mid=(ll+rr)>>1;
		if(Query(1,mid)!=0){
			l=r=mid;
			rr=mid-1;
		}
		else ll=mid+1;
	}
	for(int i=1;i<=n;i++)
	a[i]=-1;
	for(int i=0;i<=n-1;i++)
	bz[i]=0;
	a[l]=0,bz[0]=1;
	int ls=1;
	int head=1,tail=0,fl=0;
	while(l!=1||r!=n){
		if(l==1){
			int R=n,t=-1;
			for(int i=r+1;i<n;i++)
			if((t=Query(l,i))!=ls){
				R=i;
				break;
			}
			if(t==ls||t==-1)t=Query(l,n);
			for(int i=r+1;i<=R-1;i++)
			que[++tail]=i;
			a[R]=ls,bz[ls]=1;
			for(int i=ls+1;i<=t-1;i++)
			if(head<=tail)
			a[que[head++]]=i,bz[i]=1;
			ls=t;
			r=R;
			continue;
		}
		if(r==n){
			int L=1,t=-1;
			for(int i=l-1;i>1;i--)
			if((t=Query(i,r))!=ls){
				L=i;
				break;
			}
			if(t==ls||t==-1)t=Query(1,r);
			for(int i=L+1;i<=l-1;i++)
			que[++tail]=i;
			a[L]=ls,bz[ls]=1;
			for(int i=ls+1;i<=t-1;i++)
			if(head<=tail)
			a[que[head++]]=i,bz[i]=1;
			ls=t;
			l=L;
			continue;
		}
		int q;
		if(!fl)q=Query(1,r);
		fl=1;
		if(q!=ls){
			int L=1,t=-1;
			for(int i=l-1;i>1;i--)
			if((t=Query(i,r))!=ls){
				L=i;
				break;
			}
			if(t==ls||t==-1)t=q;
			for(int i=L+1;i<=l-1;i++)
			que[++tail]=i;
			a[L]=ls,bz[ls]=1;
			for(int i=ls+1;i<=t-1;i++)
			if(head<=tail)
			a[que[head++]]=i,bz[i]=1;
			ls=t;
			l=L;
		}
		else{
			fl=0;
			int R=n,t=-1;
			for(int i=r+1;i<n;i++)
			if((t=Query(l,i))!=ls){
				R=i;
				break;
			}
			if(t==ls||t==-1)t=Query(l,n);
			for(int i=r+1;i<=R-1;i++)
			que[++tail]=i;
			a[R]=ls,bz[ls]=1;
			for(int i=ls+1;i<=t-1;i++)
			if(head<=tail)
			a[que[head++]]=i,bz[i]=1;
			ls=t;
			r=R;
		}
//		printf("ls:%d\n",ls);
	}
	vector<int>ati;
	for(int i=0;i<=n-1;i++)
	if(!bz[i])ati.push_back(i);
	int pos=0;
	for(int i=1;i<=n;i++)
	if(a[i]==-1)
	a[i]=ati[pos++];
	vector<int>ans;
	for(int i=1;i<=n;i++){
		ans.push_back(a[i]);
//		if(ii==i)printf("Here");
//		printf("%d ",a[i]);
	}
	return ans;
}
//grader.cpp -o perm -std=gnu++14 -O2 -static
