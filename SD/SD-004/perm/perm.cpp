#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int u,v,mid;
int c,t,n;
int l,r,x;
vector<int> p;
short int q[30004][30004];
int ans=0;
void init(int c,int t){
	return;
}
int max(int a,int b){
	if(a>b){
		return a;
	}
	return b;
}
int min(int a,int b){
	if(a<b){
		return a;
	}
	return b;
}
int qq(int a,int b){
	int re;
	if(q[a][b]==-1){
		re=query(a,b);
		q[a][b]=re;
	}
	else{
		re=q[a][b];
	}
	return re;
}
std::vector<int> perm(int n) {
	memset(q,0xff,sizeof(q));
	for(int i=1;i<=30004;i++){
		p[i]=-1;
	}
	cin>>n;
	u=0,v=n-1;
	mid=(u+v)/2;
	while(u<v){
		
		if(qq(u,mid)>0){
			v=mid;
		}
		else{
			u=mid+1;
		}
		mid=(u+v)/2;
	}
	p[mid]=0;
	x=mid;
	bool flag1=false;
	if(qq(0,x)>1){
		u=0,v=x-1;
		mid=(u+v)/2;
		while(u<v){
			if(qq(mid,x)>1){
				v=mid;
			}
			else{
				u=mid+1;
			}
			mid=(u+v)/2;
		}
	}
	else{
		u=x+1,v=n-1;
		mid=(u+v)/2;
		while(u<v){
			if(qq(x,mid)>1){
				v=mid;
			}
			else{
				u=mid+1;
			}
			mid=(u+v)/2;
		}
	}

	p[mid]=1;
	l=min(mid,x);
	r=max(mid,x);
    x=2;
    while(x<=n-1){
    	int k=qq(l,r);
    	if(k>x){
    		for(int i=l+1;i<=r-1;i++){
    			if(p[i]==-1){
    				p[i]=x;
    				break;
				}
			}
			x++;
			continue;
		}
		if(k<=x){
			if(qq(0,r)>x){
				u=0,v=l-1;
				mid=(u+v+1)/2;
				while(u<v){
					if(qq(mid,r)>x){
						u=mid;
					}
					else{
						v=mid-1;
					}
					mid=(u+v+1)/2;
				}
			}
			else{
				u=r+1,v=n-1;
				mid=(u+v)/2;
				while(u<v){
					if(qq(l,mid)>x){
						v=mid;
					}
					else{
						u=mid+1;
					}
					mid=(u+v)/2;
				}
			}
			p[mid]=x;
			l=min(mid,l);
			r=max(mid,r);
			x++;
		}
	}
    return std::vector<int> p;
}
