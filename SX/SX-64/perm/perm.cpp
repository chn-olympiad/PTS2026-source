#include "perm.h"
#include<iostream>
const int N=30001;
int C,T;
void init(int c,int t){
	C=c;
	return;
}
int pre[N],sub[N];
int a[N],v[N],z;
//-fexec-charset=gb18030
std::vector<int> perm(int n){
	for(int i=1;i<=30000;i++)a[i]=-1,v[i]=0;
	memset(pre,-1,sizeof pre);
	memset(sub,-1,sizeof sub);
	for(int i=1;i<=n;i++){
		pre[i]=query(0,i-1);
	}
	int last=pre[1];
	for(int i=1;i<=n;i++){
		if(pre[i]!=last){
			a[i]=last;
			v[last]=1;
			last=pre[i];
			if(a[i]==0)z=i;
		}
	}
	if(C!=9&& C!=10){
		for(int i=n;i;i--){
			sub[i]=query(i-1,n-1);
		}
		last=sub[n];
		for(int i=n;i;i--){
			if(sub[i]!=last){
				a[i]=last;
				v[last]=1;
				last=sub[i];
			}
		}
	}
 	int cnt=0;
 	if(pre[z]>sub[z]){
		for(int i=1;i<=n;i++){
			if(a[i]==-1){
				while(v[cnt]){
					cnt++;
				}
				v[cnt]=1;
				a[i]=cnt;
			}
		}
	}
	else{
		for(int i=n;i>=1;i--){
			if(a[i]==-1){
				while(v[cnt]){
					cnt++;
				}
				v[cnt]=1;
				a[i]=cnt;
			}
		}
	}
	std::vector<int>ans;
	for(int i=1;i<=n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}