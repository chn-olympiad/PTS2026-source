//wo shuo suan fa jing sai yi ding yao you suan fa
//you mei you dong de.
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+100;
bool is[N];
int plan=0;
void init(int c,int t){
	if(c>=9&&c<=10)plan=1;
	if(c>=11&&c<=12)plan=2;
	return ;
}
std::vector<int> Test1(int n){
	int l=0,r=0;
	memset(is,0,sizeof(is));
	vector<int> ans;
	for(int i=1;i<=n;i++)ans.push_back(-1);
	is[ans[0]=0]=1;
	int pos=1;
	for(int i=1,mex=1;i<n;i++){
		int now=query(0,i);
		if(now>mex){
			ans[i]=mex;
			is[mex]=1;
			int u=mex+1;
			for(;u<=now-1&&pos<i;pos++){
				if(ans[pos]!=-1)continue;
				is[ans[pos]=u++]=1;
			}
			mex=now;
		}
	}
	int now=0;
	for(int i=0;i<n;i++){
		if(ans[i]!=-1)continue;
		while(is[now])now++;
		ans[i]=now++;
	}
	return ans;
}
std::vector<int> Test2(int n){
	int l=0,r=n-1;
	vector<int> ans;
	for(int i=1;i<=n;i++)ans.push_back(-1);
	while(l<r){
		int mid=(l+r)>>1;
		if(query(l,mid)!=0)r=mid;
		else l=mid+1;
	}
	ans[l]=0;
	for(int i=1;i<n;i++){
		if(l>0&&query(l-1,r)==i+1)ans[--l]=i;
		else ans[++r]=i;
	}
	return ans;
}
std::vector<int> perm(int n){
	if(plan){
		if(plan==1)return Test1(n);
		else return Test2(n);
	}
	int l=0,r=n-1;
	memset(is,0,sizeof(is));
	vector<int> ans;
	for(int i=1;i<=n;i++)ans.push_back(-1);
	while(l<r){
		int mid=(l+r)>>1;
		if(query(l,mid)!=0)r=mid;
		else l=mid+1;
	}
	ans[l]=0;
	is[0]=1;
	for(int mex=1;mex<n;){
		is[mex]=1;
		//cout<<mex<<endl;
		if(query(0,r)!=mex){
			int L=0,R=l-1;
			while(L<R){
				int mid=(L+R)>>1;
				//cout<<mid+1<<" "<<r<<endl;
				if(query(mid+1,r)>mex)L=mid+1;
				else R=mid;
			}
			ans[L]=mex;
			int now=mex+1;
			mex=query(L,r);
			for(int i=L+1;now<mex&&i<=r-1;i++){
				if(ans[i]==-1){
					is[now]=1;
					ans[i]=now++;
				}
			}
			l=L;
			
		}else{
			int L=r+1,R=n-1;
			while(L<R){
				int mid=(L+R)>>1;
				//cout<<l<<" "<<mid<<endl;
				if(query(l,mid)>mex)R=mid;
				else L=mid+1;
			}
			ans[L]=mex;
			int now=mex+1;
			mex=query(l,L);
			for(int i=L-1;now<mex&&i>=l+1;i--){
				if(ans[i]==-1){
					is[now]=1;
					ans[i]=now++;
				}
			}
			r=L;
		}
		
	}
	int now=0;
	for(int i=0;i<n;i++){
		if(ans[i]!=-1)continue;
		while(is[now])now++;
		ans[i]=now++;
	}
	return ans;
}