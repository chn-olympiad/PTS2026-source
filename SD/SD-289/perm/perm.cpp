#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int c,T,f[300005],lst[300005];
int ask[105][105];
vector<int> v;
void init(int cc, int tt) {
   	c=cc,T=tt;
}
std::vector<int> perm(int n) {
	v.clear();
	memset(f,0,sizeof(f)),memset(lst,0,sizeof(lst));
	v.resize(n);
	if(c==9||c==10){
		int l=0,r=1;
		lst[0]=1,v[0]=0,f[0]=1;
		int p=1,x=2;
		while(r<n){
			int t=query(l,r);
			if(t!=lst[r-1]){
				v[r]=lst[r-1],f[lst[r-1]]=1;
				while(x<t){
					
					if(v[p]==0&&f[x]==0){
						v[p]=x;
						x++;
						p++;
					}else if(f[x]==1) x++;
					else p++;
				} 
			}
			lst[r]=t;
			r++;
		}
	}
	else{
		int cnt=0;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++) ask[i][j]=query(i,j),cnt++;
			if(!(c==1||c==2||c==3)&&cnt>1.5*n) break;
		}
		int p=1;
		for(int i=0;i<n;i++) 
			if(ask[i][i]==1) v[i]=0,p=i;
		int l=p,r=p;
		int x=2,posx=p+1,posy=p-1;
		while(1){
			int fl=0,fr=0; 
			int tr=r,tl=l;
			while(r<n-1){
				r++;
				if(ask[l][r]!=ask[l][r-1]){
					v[r]=ask[l][r-1],f[ask[l][r-1]]=1;
					fr=1;
					break;
				} 
			}
			if(fr==1){
				int t=ask[l][r];
				while(x<t){
					if(posx>=r) break;
					if(posx<r&&v[posx]==0&&f[x]==0){
						v[posx]=x;
						x++;
						posx++;
					}else if(f[x]==1) x++;
					else posx++;
				} 
			}else{
				r=tr;
			}
			while(l>0){
				l--;
				if(ask[l][r]!=ask[l+1][r]){
					v[l]=ask[l+1][r],f[ask[l+1][r]]=1;
					fl=1;
					break;
				} 
			}
			if(fl==1){
				int t=ask[l][r];
				while(x<t){
					if(posy<=l) break;
					if(posy>l && v[posy]==0 && f[x]==0){
						v[posy]=x;
						x++;
						posy--;
					}else if(f[x]==1) x++;
					else posy--;
				} 
			}else{
				l=tl;
			}
			if(l==0&&r==n-1) break;
		}
		for(int i=0;i<n;i++) 
			if(v[i]==0&&i!=p) v[i]=x++;
	}
	return v;
}
