#include<bits/stdc++.h>
#include "perm.h" 
using namespace std;
const int N=30010;
int l,r,p,q,dl,dr,k;
vector<int> ans;
unordered_set<int> ps;
void init(int c,int t){
	return ;
}
vector<int> perm(int n){
	ans.clear();
	ans.resize(n);
	for(int i=0;i<n;i++) ans[i]=-1;
	dl=0,dr=n-1;
	while(dl<dr){
		int mid=(dl+dr)>>1;
		if(query(0,mid)>0) dr=mid;
		else dl=mid+1;
	}
	p=dl;
	dl=-1,dr=p-1;
	while(dl<dr){
		int mid=(dl+dr+1)>>1;
		if(query(mid,p)>1) dl=mid;
		else dr=mid-1;
	}
	if(dl!=-1) q=dl;
	else{
		dl=p+1,dr=n-1;
		while(dl<dr){
			int mid=(dl+dr)>>1;
			if(query(p,mid)>1) dr=mid;
			else dl=mid+1;
		}
		q=dl;
	}
	l=min(p,q),r=max(p,q),k=query(l,r);
//	printf("%d\n",k);
	ans[p]=0,ans[q]=1;
	for(int i=l+1,j=2;j<k;i++){
		ans[i]=j,j++;
	}
	ps.clear();
	for(int i=l;i<=r;i++){
		if(ans[i]==-1) ps.insert(i);
	}
	while(l!=0||r!=n-1){//ур k
		int nk;
		if(query(0,r)>k){
			dl=l-1;
			while((nk=query(dl,r))<=k) dl--;
			for(int i=dl+1;i<l;i++) ps.insert(i);
			ans[dl]=k,l=dl;
		}else{
			dr=r+1;
			while((nk=query(l,dr))<=k) dr++;
			for(int i=r+1;i<dr;i++) ps.insert(i);
			ans[dr]=k,r=dr;
		}
//		if(k%10000==0) printf("[%d,%d]->%d\n",l,r,k);
		for(int j=k+1;j<nk;j++){
			ans[*ps.begin()]=j;
			ps.erase(ps.begin());
		}
		k=nk;
//		printf("***%d\n",k);
	}
//	printf("***\n");
//	for(auto i:ans) printf("%d ",i);
//	printf("\n");
	return ans;
}
