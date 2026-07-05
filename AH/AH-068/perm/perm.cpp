#include<bits/stdc++.h>
#include "perm.h"
#define N 30005
using namespace std;
int c,t,shu[N];
void init(int x, int y){
	c=x;t=y;
    return;
}
std::vector<int> perm(int n) {
	memset(shu,-1,sizeof(shu));
	map<int,int> m;
	vector<int> v;
	if(c==9||c==10){
		shu[0]=0;
		int now_find=1;
		for(int i=1;i<n;i++){
			int co=query(0,i);
			if(co!=now_find){
				shu[i]=now_find;
				int num=now_find+1;
				for(int j=1;j<=i&&num<co;j++)
				if(shu[j]==-1){
					shu[j]=num;
					num++;
				}
				now_find=co;
			}
		}
		for(int i=0;i<n;i++)
		v.push_back(shu[i]);
		return v;
	}
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)/2;
		int co=query(l,mid);
		m[l*N+mid]=co;
		if(co==0) l=mid+1;
		else r=mid;
	}
	shu[l]=0;
	if(c==11||c==12){
		int now=1;
		while(r!=n-1&&l!=0){
			if(query(l,r+1)==now){shu[l-1]=now;now++;l--;}
			else {shu[r+1]=now;now++;r++;}
		}
		if(l!=0){
			for(int i=l-1;i>=0;i--)
			shu[i]=now,now++,l--;
		}
		if(r!=n-1){
			for(int i=r+1;i<n;i++)
			shu[i]=now,now++,r++;
		}
		for(int i=0;i<n;i++)
		v.push_back(shu[i]);
		return v;
	}
	int now_find=1,bl,br;
	while(now_find<=n-1){
		if(l==0||query(0,r)==now_find){
			bl=r+1;br=n-1;
			while(bl<br){
				int mid=(bl+br)/2;
				int co=query(l,mid);
				m[l*N+mid]=co;
				if(co==now_find) bl=mid+1;
				else br=mid;
			}
			if(m[l*N+bl]==0) m[l*N+bl]=query(l,bl);
			shu[bl]=now_find;
			r=bl;
			if(m[l*N+bl]!=now_find+1){
				int num=now_find+1;
				for(int i=l;i<=r&&num<m[l*N+bl];i++)
				if(shu[i]==-1){
					shu[i]=num;
					num++;
				}
			}
			now_find=m[l*N+bl];
		}
		else{ 
			bl=0;br=l-1;
			while(bl<br){
				int mid=(bl+br)/2+1;
				int co=query(mid,r);
				m[mid*N+r]=co;
				if(co!=now_find) bl=mid;
				else br=mid-1;
			}
			if(m[bl*N+r]==0) m[bl*N+r]=query(bl,r);
			shu[bl]=now_find;
			l=bl;
			if(m[bl*N+r]!=now_find+1){
				int num=now_find+1;
				for(int i=l;i<=r&&num<m[bl*N+r];i++)
				if(shu[i]==-1){
					shu[i]=num;
					num++;
				}
			}
			now_find=m[bl*N+r];
		}
	}
    for(int i=0;i<n;i++)
    v.push_back(shu[i]);
    return v;
}
