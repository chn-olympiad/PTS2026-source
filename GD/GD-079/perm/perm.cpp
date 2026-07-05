#include<bits/stdc++.h>
#include "perm.h"
const int MAXN=30000;
int CASE,T,pre[MAXN+5],lst[MAXN+5],pos[MAXN+5],a[MAXN+5];
std::vector<int> perm(int n){
	for(int i=1;i<=n;i++) pre[i]=lst[i]=pos[i]=a[i]=0;
	for(int i=n-1;i>=1;i--){
		pre[i]=query(0,i-1);
		if(pre[i]==0){
			pos[0]=i+1;
			break;
		}
	}
	a[pos[0]]=0;
	for(int i=2;i<pos[0];i++) lst[i]=query(i-1,n-1);
	a[n]=pre[n-1];
	pos[a[n]]=n;
	for(int i=n-2;i>=pos[0];i--){
		if(pre[i]<pre[i+1]){
			a[i+1]=pre[i];
			pos[a[i+1]]=i+1;
		}
	}
	a[1]=lst[2];
	pos[a[1]]=1;
	for(int i=3;i<pos[0];i++){
		if(lst[i]<lst[i-1]){
			a[i-1]=lst[i];
			pos[a[i-1]]=i-1;
		}
	}
	std::stack<int> stb;
	int kn=n;
	for(int i=1;i<=n;i++){
		if(a[i]==0&&pos[0]!=i){
			a[i]=stb.top();
			stb.pop();
		}
		else{
			while(kn-1>a[i]){
				kn--;
				if(pos[kn]==0) stb.push(kn);
			}
		}
	}
	std::vector<int> ret;
	for(int i=1;i<=n;i++) ret.push_back(a[i]);
	return ret;
}
void init(int c,int t){
	CASE=c;T=t;
}
