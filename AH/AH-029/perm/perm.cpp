#include "perm.h"
int h;
void init(int c,int t){
	h=c;
    return;
}
std::vector<int> perm(int n){
	std::vector<int> b(n,-1);
	int l,r,m,x,y,z,w;
	if(h==9||h==10){
		b[0]=0;
		w=1;
		x=1;
		for(int i=1;i<n;i++){
			m=query(0,i);
			if(m>=w+1){
				b[i]=w++;
				for(int j=x;w<m;j++)if(b[j]==-1){b[j]=w++;x=j+1;}
			}
		}
		for(int i=0;i<n;i++)if(b[i]==-1)b[i]=w++;
		return b;
	}
	l=0,r=n-1;x=1e7;
    while(l<=r){
		int m=(l+r)/2;
		if(query(0,m)>=1){x=std::min(x,m);r=m-1;}
		else l=m+1;
	}
	b[x]=0;
	l=0,r=x-1;y=-1;
	while(l<=r){
		m=(l+r)/2;
		if(query(m,x)>=2){y=std::max(y,m);l=m+1;}
		else r=m-1;
	}
	if(y==-1){
		l=x+1,r=n-1,y=1e7;
		while(l<=r){
			m=(l+r)/2;
			if(query(x,m)>=2){y=std::min(y,m);r=m-1;}
			else l=m+1;
		}
	}
	b[y]=1;
	w=2;
	if(x>y)std::swap(x,y);
	while(w<=n-1&&(x!=0||y!=n-1)){
		int k=query(x,y);
		if(k>=w+1){
			for(int i=x+1;w<k;i++)if(b[i]==-1)b[i]=w++;
			continue;
		}
		l=0,r=x-1;z=-1;
		while(l<=r){
			m=(l+r)/2;
			if(query(m,y)>=w+1){z=std::max(z,m);l=m+1;}
			else r=m-1;
		}
		if(z!=-1){
			b[z]=w;
			x=z;
			w++;
			continue;
		}
		l=y+1,r=n-1;z=1e7;
		while(l<=r){
			m=(l+r)/2;
			if(query(x,m)>=w+1){z=std::min(z,m);r=m-1;}
			else l=m+1;
		}
		b[z]=w;
		y=z;
		w++;
	}
	for(int i=0;i<n;i++)if(b[i]==-1)b[i]=w++;
	return b;
}
//    g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
