#include "perm.h"
#include<vector>
#include<algorithm>
#include<iostream>
using namespace std;
int bianhao;
struct node{
	int num,su;
}h[50001];
bool cmp(node d,node e){
	return d.su>e.su;
}
void init(int c, int t) {
	bianhao=c;
    return;
}
vector<int> perm(int n) {
	vector<int> ans;
	int a[50001],b[50001];
	for(int i=1;i<=n;i++){
		a[i]=0;
		b[i]=0;
	}
	int p,l=0,r=n-1,x,mid,lst=0,lsti,tot=0,cnt=n-1;
	if(bianhao==9||bianhao==10){
		p=0;
	}else{
		while(l!=r){
			mid=(l+r)/2;
			x=query(0,mid);
			if(x==0){
				l=mid+1;
			}else{
				r=mid;
			}
		}
		p=l;
	}
	lsti=10000000;
	for(int i=p;i<n;i++){
		if(i==n-1)x=n;
		else{
            x=query(0,i);
		}
		if(x!=lst&&i!=p){
			a[i]=lst;
			b[lst]=1;
			for(int j=lsti+1;j<i;j++){
				h[++tot]={j,lst};
			}
            lsti=i;
			lst=x;
		}
		else if(x!=lst){
            lsti=i;
			lst=x;
		}
	}
	lst=0;
	lsti=-1;
	for(int i=p;i>=0;i--){
		if(i==0)x=n;
		else x=query(i,n-1);
		if(x!=lst&&i!=p){
			a[i]=lst;
			b[lst]=1;
			for(int j=lsti-1;j>i;j--){
				h[++tot]={j,lst};
			}
			lsti=i;
			lst=x;
		}
		else if(x!=lst){
            lsti=i;
			lst=x;
		}
	}
	sort(h+1,h+tot+1,cmp);
	for(int i=1;i<=tot;i++){
		while(b[cnt])cnt--;
		b[cnt]=1;
		a[h[i].num]=cnt;
	}
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}
