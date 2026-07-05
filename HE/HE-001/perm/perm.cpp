#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int ID;
void init(int Id,int T){ID=Id;}
int ans[N],n,cl[N],cr[N];
void slove(int l,int r){
	if(l==r){ans[l]=0;return ;}
	int mid=(l+r)>>1;
	int val=query(0,mid-1);cl[mid]=val;
	if(val){
		for(int i=mid+1;i<=r;i++){
			int x;
			if(cl[i]!=-1)x=cl[i];
			else x=query(0,i-1);
			if(x!=val)ans[i]=val,val=x;
		}
		slove(l,mid);
	}
	else {
		val=query(mid,n-1);cr[mid+1]=val;
		for(int i=mid;i>=l;i--){
			int x;
			if(cr[i]!=-1)x=cr[i];
			else x=query(i-1,n-1);
			if(x!=val)ans[i]=val,val=x;
		}
		slove(mid+1,r);
	}
}
vector<int> perm(int nn){
	n=nn;
	for(int i=0;i<=n+1;i++)ans[i]=cl[i]=cr[i]=-1;
	slove(1,n);
	int I=0;
	for(int i=1;i<=n;i++){
		if(ans[i]==0)I=i;
	}
	vector<int>z;
	vector<int>L,R;
	int tot=1,l=I-1,r=I+1,sum=0;
	while(l>=1||r<=n){
		while(l>1&&ans[l]==-1)L.push_back(l),l--;
		while(r<n&&ans[r]==-1)R.push_back(r),r++;
		if(ans[l]!=-1&&(ans[r]==-1||ans[l]<ans[r])){
			while(tot<ans[l])ans[z.back()]=tot++,z.pop_back();
			while(!L.empty())z.push_back(L.back()),L.pop_back();
			tot++;l--;
		}
		else{
			sum+=R.size(); 
			while(tot<ans[r])ans[z.back()]=tot++,z.pop_back();
			while(!R.empty())z.push_back(R.back()),R.pop_back();
			tot++;r++;
		}
	}
	while(!z.empty())ans[z.back()]=tot++,z.pop_back();
	vector<int>Ans;
	for(int i=1;i<=n;i++)Ans.push_back(ans[i]);
	return Ans;
}
