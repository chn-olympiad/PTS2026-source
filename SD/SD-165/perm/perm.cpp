#include<bits/stdc++.h>
#include"perm.h"
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	std::vector<int>a(n),b(n);
	int l=0,r=n-1,ll=1,rr=n-2,mx=n-1;
	int x=query(1,n-1),y=query(0,n-2),d;
	a[0]=x;
	a[n-1]=y;
	b[x]=1;
	b[y]=1;
	while(b[mx]==1)mx--;
	while(rr>ll){
		if(x<y){
			d=query(l,--rr);
			if(d==y){
				a[rr+1]=mx;
				b[mx]=1;
				while(b[mx]==1)mx--;
			}else{
				y=d;
				a[rr+1]=d;
				b[d]=1;
				while(b[mx]==1)mx--;
				r=rr+1;
			}
		}else{
			d=query(++ll,r);
			if(d==x){
				a[ll-1]=mx;
				b[mx]=1;
				while(b[mx]==1)mx--;
			}else{
				x=d;
				a[ll-1]=d;
				b[d]=1;
				while(b[mx]==1)mx--;
				l=ll-1;
			}
		}
//		std::cout<<ll<<" "<<rr<<" "<<l<<" "<<r<<" "<<d<<"\n";
	}
	a[ll]=mx;
	return a;
}
