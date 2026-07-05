#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<cstdlib>
#include<vector>
#include "perm.h"
using namespace std;
typedef long long ll;
const int maxn=50050;
int mex[110][110],ex[maxn],a[maxn],vis[maxn],cc;
int vi[maxn],n;
bool check(int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			if(i==0&&j==n-1)continue;
			for(int k=0;k<n;k++)vis[k]=0;
			for(int k=i;k<=j;k++)vis[a[k]]=1;
			for(int k=0;k<n;k++){
				if(vis[k]==0){
					if(k!=mex[i][j]){
						//cout<<i<<' '<<j<<' '<<k<<' '<<mex[i][j]<<' '<<vis[0]<<endl;
						return 0;
					}
					break;
				}
			}
		}
	}
	return 1;
}
std::vector<int> perm(int n){
	//cout<<cc<<endl;
	std::vector<int> v;
	v.clear();
	if(cc==9||cc==10){
		for(int i=0;i<n;i++){
			vi[i]=0;a[i]=0;
		}
		for(int i=0;i<n-1;i++){
			ex[i]=query(0,i);
		}
		int k=0;vi[0]=1;
		while(k<n){
			int s=ex[k];
			int r=upper_bound(ex+k,ex+n,s)-ex;
			if(r<n){
				a[r]=ex[k];
				vi[ex[k]]=1;
				k=r;
			}
			else{a[n-1]=ex[k],vi[ex[k]]=1;break;}
		}
		int i=1,j=1;
		while(i<n&&j<n){
			if(a[i]){i++;continue;}
			if(vi[j]){j++;continue;}
			a[i]=j;vi[j]=1;
			i++,j++;
		}
		for(int i=0;i<n;i++){
			v.push_back(a[i]);
			//cout<<a[i]<<' ';
		}return v;
	}
	if(cc==11||cc==12){
		//cout<<"ok"<<endl;
		for(int i=0;i<n;i++){
			vi[i]=0;a[i]=0;
		}
		int l=0,r=n-1,ans=0;
		while(l<=r){
			//cout<<l<<' '<<r<<endl;
			int mid=(l+r)/2;
			int s=1000010;
			if(mid!=n-1)s=query(0,mid);
			if(s!=0){
				a[mid+1]=s;
				ans=mid;r=mid-1;
			}
			else{l=mid+1;}
		}
		//cout<<"ok"<<endl;
		for(int i=ans+1;i<n;i++){
			if(!a[i]){a[i]=query(0,i-1);}
		}
		for(int i=ans-1;i>=0;i--){
			if(!a[i]){a[i]=query(i+1,n-1);}
		}
		for(int i=0;i<n;i++){
			v.push_back(a[i]);
			//cout<<a[i]<<' ';
		}return v;
	}
	memset(mex,0,sizeof(mex));
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			if(i==0&&j==n-1)continue;
			//cout<<i<<' '<<j<<endl;
			mex[i][j]=query(i,j);
			//cout<<"ok"<<endl;
		}
	}
	for(int i=0;i<n;i++){
		a[i]=i;
	}
	do{
		if(check(n)){
			for(int i=0;i<n;i++){
				v.push_back(a[i]);
			}return v;
		}
	}while(next_permutation(a,a+n));
	/*a[0]=4,a[1]=2,a[2]=3,a[3]=5,a[4]=0,a[5]=1;
	check(n);*/
	return std::vector<int>{1, 2, 3, 5, 0, 1};
}
void init(int c,int t){
	cc=c;
	
}
