#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C;
void init(int c, int t) {
	C=c;
    return;
}
int now[300005];
int t[300005];
int fwz[300005],lwz[300005],f,l,ling,jl;
vector<int>ans;
vector<int> perm(int n) {
	ans.clear();
	for(int i=0;i<n;i++)fwz[i]=lwz[i]=t[i]=now[i]=0;
	if(C==11||C==12){
		jl=0;
		for(int i=1;i<n;i++){
			int xw=query(i,n-1);
			if(i!=1)if(xw==now[i-2]){
				jl=i-1;
				break;
			}
			now[i-1]=xw;
			t[xw]=1;
			ans.push_back(xw);
		}
		for(int i=0;i<n;i++){
			if(t[i]==0)ans.push_back(i);
			t[i]=0;
		}
		return ans;
	}
    f=0,l=n-1,ling=0;
    while(f<=l){
		int mid=(f+l)/2;
		int cx=query(f,mid);
		if(cx==0)ling=mid+1,f=mid+1;
		else ling=mid,l=mid-1;
	}
	f=l=ling;
	fwz[0]=ling;
	lwz[0]=ling;
	for(int i=1;i<n;i++){
		int cx=query(f,l);
		if(cx==i+1){//[f,l]have"i"
			fwz[i]=f+1,lwz[i]=l-1;
			continue;
		}
		cx=query(f,n-1);
		int ff=0,ll=f-1,jl=0,tp=(cx==i);
		if(cx!=i)ff=l+1,ll=n-1,jl=f+1;//i belong to [l+1,n-1] or [0,f-1]
		while(ff<=ll){
			cout<<i<<" "<<f<<" "<<l<<'\n';
			int mid=(ff+ll)/2;
			if(tp==0)cx=query(f,mid);
			else cx=query(mid,l);
			if(tp==1){//[0,f-1]
				if(cx==i)ll=mid-1,jl=mid-1;
				else ff=mid+1,jl=mid;
				continue;
			}
			if(cx==i){//i belong to [ff,mid]
				jl=mid+1;
				ff=mid+1;
			}
			else jl=mid,ll=mid-1;
		}
		fwz[i]=jl,lwz[i]=jl;
		if(tp==0)l=jl;
		else f=jl;
	}
	for(int i=0;i<n;i++)now[i]=-1;
	for(int i=0;i<n;i++){
		if(fwz[i]!=lwz[i])continue;
		now[fwz[i]]=i;
	}
	for(int i=0;i<n;i++){
		if(fwz[i]==lwz[i])continue;
		for(int j=fwz[i];j<=lwz[i];j++){
			if(now[j]!=-1)continue;
			now[j]=i;
			break;
		}
	}
	for(int i=0;i<n;i++)ans.push_back(now[i]);
    return ans;
}
