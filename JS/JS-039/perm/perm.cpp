#include"perm.h"
#include<vector>
#include<algorithm>

void init(int c,int t){return;}

int p[30005];

std::vector<int> perm(int n){
	int i,j,l,x;
	std::vector<int> a,b;
	a.resize(n);

	for(i=0;i<n;i++) a[i]=p[i]=-1;

	for(i=1,l=n+1;i<n&&l;i++){
		x=query(i,n-1);

		if(l!=x){
			a[i-1]=x;
			p[x]=i-1;
			l=x;
		}
	}

	if(l){
		a[n-1]=0;
		p[0]=n-1;
	}

	for(i=n-2,l=n+1;i>=p[0];i--){
		x=query(0,i);

		if(l!=x){
			a[i+1]=x;
			p[x]=i+1;
			l=x;
		}
	}

	for(i=1;i<n;i++)
		if(p[i]>=0){
			if(p[i]<p[0]){
				for(j=p[i]+1;a[j]<0;j++)
					b.push_back(j);
			}else{
				for(j=p[i]-1;a[j]<0;j--)
					b.push_back(j);
			}
		}

	for(i=1,j=0;i<n;i++)
		if(p[i]<0)
			a[b[j++]]=i;
	
	return a;
}