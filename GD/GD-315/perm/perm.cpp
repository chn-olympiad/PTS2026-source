#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int bh,a[2][30005];
void init(int c,int t){
	bh=c;
	return;
}vector<int>perm(int n){
	//freopen("k.txt","w",stdout);
	int lt,rt,kl,kr;
	vector<int>p(n,-1);
	if(bh==9||bh==10){
		memset(a,0,sizeof a);
		for(int i=0;i<n;i++)a[0][i]=query(0,i);
		a[1][0]=n;
	}else{
		memset(a,-1,sizeof a);
		for(int i=0;i<n;i++){
			if(a[0][i]<0){
				if(i<n-1)a[0][i+1]=query(0,i+1);
				if(i<n-1&&i>=0){
					if(a[0][i+1]==a[0][i-1]){
						a[0][i]=a[0][i+1];
					}
				}if(a[0][i]<0)a[0][i]=query(0,i);
			}//a[1][i]=query(i,n-1);
			if(a[1][i]<0){
				if(i<n-1)a[1][i+1]=query(i+1,n-1);
				if(i<n-1&&i>=0){
					if(a[1][i+1]==a[1][i-1]){
						a[1][i]=a[1][i+1];
					}
				}if(a[1][i]<0)a[1][i]=query(i,n-1);
			}
		}
	}for(int i=0;i<n;i++){
		int l=0,r=n-1,mi;
		while(l<r){
			mi=(l+r)>>1;
			if(a[0][mi]>i)r=mi;
			else l=mi+1;
		}rt=l;
		if(p[rt]<0){
			p[rt]=i;
			if(!i){
				kl=kr=rt;
			}continue;
		}
		l=0,r=n-1;
		while(l<r){
			mi=(l+r+1)>>1;
			if(a[1][mi]>i)l=mi;
			else r=mi-1;
		}lt=l;
		if(p[lt]<0){
			p[lt]=i;
			continue;
		}while(kl>=lt&&p[kl]>=0){
			kl--;
		}if(kl>=lt){
			p[kl]=i;
			continue;
		}while(kr<=rt&&p[kr]>=0){
			kr++;
		}p[kr]=i;
	}return p;
}
