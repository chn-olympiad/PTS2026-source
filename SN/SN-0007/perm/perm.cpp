#include "perm.h"

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n){
	int f[30010],g[30010],p[30010],v[30010],h[30010];
	for(int i=0;i<=n;i++)f[i]=g[i]=p[i]=v[i]=h[i]=0;
	int x=1;
	for(int i=n-1;i>=1;i--){
		f[i]=query(0,i-1)+1;
		if(f[i]==1){
			x=i+1;
			break;
		}
	}
	f[n]=n,g[1]=n;
	for(int i=2;i<=x;i++)g[i]=query(i-1,n-1)+1;
	int la=x; 
	for(int i=x+1;i<=n;i++){
		if(f[i]!=f[i-1])p[i]=f[i-1],v[f[i-1]]=1;
	}
	la=x;
	for(int i=x-1;i>=1;i--){
		if(g[i]!=g[i+1])p[i]=g[i+1],v[g[i+1]]=1;
	}
	p[x]=1,v[1]=1;
	int num=0;
	for(int i=1;i<=n;i++)if(!v[i])h[++num]=i;
	int l=1,r=n,ml=n,mr=n;
	while(num){
		while(p[l])ml=p[l],l++;
		while(p[r])mr=p[r],r--;
		if(h[num]<mr)p[l]=h[num],l++;
		else if(h[num]<ml)p[r]=h[num],r--;
		else{
			if(ml>mr)p[l]=h[num],l++;
			else p[r]=h[num],r--;
		}
		num--;
	}
	std::vector<int>w;
	for(int i=1;i<=n;i++)w.push_back(p[i]-1);
    return w;
}
