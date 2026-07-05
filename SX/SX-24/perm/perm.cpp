#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> a(n),p(n),sta(n);
	for(int i=0;i<n;i++)a[i]=-1,p[i]=-1,sta[i]=0;
	for(int i=0,la=100000;i<n-1;i++){
		int d=query(i+1,n-1);
		if(d<la)a[i]=d,p[d]=i;
		if(d==0)break;
		la=d;
	}
	for(int i=n-1,la=100000;i>0&&a[i]!=0;i--){
		int d=query(0,i-1);
		if(d<la)a[i]=d,p[d]=i;
		la=d;
	}
	for(int i=1,pl=p[0],pr=p[0],tot=0;i<n;i++){
		if(p[i]!=-1){
			if(p[i]<pl){
				for(int j=p[i]+1;j<pl;j++)sta[++tot]=j;
				pl=p[i];
			}
			else{
				for(int j=pr+1;j<p[i];j++)sta[++tot]=j;
				pr=p[i];
			}
		}
		else a[p[i]=sta[tot--]]=i;
	}
	return a;
}
