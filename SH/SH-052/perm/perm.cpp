#include "perm.h"

void init(int c, int t) {
    return;
}

int g[30010],a[60010],k=0,s[30010],ed=0;
std::vector<int> perm(int n) {
	
	for(int i=0;i<n;i++) g[i]=-1;
	std::vector<int> ans;
		k=0;
		for(int i=0;i<n;i++) s[i]=1;
		ed=n-1;
		int lst=30010;
		int p=n-1;
		for(int i=0;i<n-1;i++){
			int q=query(i+1,n-1);
			if(q<lst) g[i]=q,a[++k]=i;
			if(q==0){
				p=i;
				break;
			}
			lst=q;
		};
		if(p==n-1) g[n-1]=0,a[++k]=n-1;
		lst=30010;
		for(int i=n-1;i>p;i--){
			int q=query(0,i-1);
			if(q<lst) g[i]=q,a[++k]=i;
			lst=q;
		}
		std::sort(a+1,a+1+k);
		k=std::unique(a+1,a+1+k)-(a+1);
		for(int i=1;i<=k;i++) s[g[a[i]]]=0;
		int l=1,r=k;
		while(l<r){
			if(g[a[l]]>g[a[r]]){
				for(int i=a[l]+1;i<a[l+1];i++){
					while(s[ed]==0) ed--;
					g[i]=ed;
					ed--;
				}
				++l;
			}
			else{
				for(int i=a[r-1]+1;i<a[r];i++){
					while(s[ed]==0) ed--;
					g[i]=ed;
					ed--;
				}
				--r;
			}
		}
		for(int i=0;i<n;i++) ans.push_back(g[i]);
		return ans;
}
