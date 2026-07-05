#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
int c,t;
void init(int cc, int tt) {
	c=cc,t=tt;
    return;
}

vector<int> perm(int n) {
    vector<int> vec;
    vec.clear();
    if(c>=9&&c<=10){
		int re[30005]={0},x,su[30005],poo=-1,now,i,vis[30005]={0},idx=2;
		re[0]=1;
		memset(su,-1,sizeof su);
		su[0]=0;
		vis[0]=vis[1]=1;
		for(i=1;i<n;i++){
			x=query(0,i);
			re[i]=x;
			if(x>=2){
				su[i]=1;
				poo=i;
				break;
			}
		}
		i++;
		now=re[poo];
		for(;i<n;i++){
			x=query(0,i);
			re[i]=x;
			if(x>re[i-1]){
				su[i]=now;
				vis[now]=1;
				now=re[i];
			}
		}
		for(int i=0;i<n;i++){
			if(su[i]!=-1)
				vec.push_back(su[i]);
			else{
				while(vis[idx])
					idx++;
				vec.push_back(idx);
				vis[idx]=1;
			}
		}
	}else if(c>=11&&c<=12){
		int x,poo,l,r,su[30005],now=2;
		for(int i=0;i<n;i++){
			x=query(0,i);
			if(x>0){
				poo=i;
				su[i]=0;
				break;
			}
		}
		if(poo==0){
			for(int i=0;i<n;i++)
				vec.push_back(i);
		}else{
			l=poo-1,r=poo+1;
			if(x>1){
				su[poo-1]=1;
				l--;
			}
			else{
				su[poo+1]=1;
				r++;
			}
			while(now<n){
				x=query(l,r-1);
				if(x>now){
					su[l]=now;
					l--;
				}else{
					su[r]=now;
					r++;
				}
				now++;
				if(l<0||r>=n)
					break;
			}
			if(l<0){
				for(int i=r;i<n;i++){
					su[i]=now;
					now++;
				}
			}else if(r>=n){
				for(int i=l;i>=0;i--){
					su[i]=now;
					now++;
				}
			}
			for(int i=0;i<n;i++){
				vec.push_back(su[i]);
			}
		}
	}else{
		int su[30005],po[30005],now=1,l=0,r=n-1,x,findl,findr;
		memset(su,-1,sizeof su);
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid)>0)
				r=mid;
			else
				l=mid+1;
		}
		po[0]=l;
		su[l]=0;
		findl=findr=po[0];
		for(int iii=1;iii<n&&now<n;iii++){
			if(findl==0&&findr==n-1){
				for(int i=0;i<n;i++)
					if(su[i]==-1){
						su[i]=now;
						po[now]=i;
						now++;
					}
				break;
			}
			if(iii!=1){
				x=query(findl,findr);
				if(x>now){
					for(int i=findl+1;i<findr&&now<x;i++)
						if(su[i]==-1){
							su[i]=now;
							po[now]=i;
							now++;
						}
				}
			}
			if(now>=n)
				break;
			x=query(0,findr);
			if(x>now){
				l=0,r=findl-1;
				while(l<r){
					int mid=(l+r+1)>>1;
					if(query(mid,findr)>now)
						l=mid;
					else
						r=mid-1;
				}
				su[l]=now;
				findl=l;
			}else{
				l=findr+1,r=n-1;
				while(l<r){
					int mid=(l+r)>>1;
					if(query(findl,mid)>now)
						r=mid;
					else
						l=mid+1;
				}
				su[l]=now;
				findr=l;
			}
			po[now]=l;
			now++;
			if(now>=n)
				break;
		}
		for(int i=0;i<n;i++){
			vec.push_back(su[i]);
//			cout<<su[i];
		}
	}
   return vec;
}
