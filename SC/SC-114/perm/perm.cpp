#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

const int N=3e4+10;

int sid;
struct Node{
	int x,id;
}b[N];
int c[N];

void init(int c, int t) {
	sid=c;
    return;
}
std::vector<int> perm(int n) {
	vector<int> a(n,-1),usd(n);
	a[0]=query(1,n-1),a[n-1]=query(0,n-2);
	usd[a[0]]=usd[a[n-1]]=1;
	int cnt=0;
	for(int i=0,j=n-1,l=0,r=n-1;i+1<j;){
		if(a[l]>a[r]){
			a[i+1]=query(i+2,r);
			if(a[i+1]<a[l]) l=i+1,usd[a[i+1]]=1;
			else b[++cnt]={a[l],i+1};
			++i;
		}
		else{
			a[j-1]=query(l,j-2);
			if(a[j-1]<a[r]) r=j-1,usd[a[j-1]]=1;
			else b[++cnt]={a[r],j-1};
			--j;
		}
	}
	sort(b+1,b+cnt+1,[](Node &a,Node &b){return a.x>b.x;});
	cnt=0;
	for(int i=n-1;~i;--i)if(!usd[i])c[++cnt]=i;
	for(int i=1;i<=cnt;++i)
		if(b[i].x<c[i])
			a[b[i].id]=c[i];
    return a;
}