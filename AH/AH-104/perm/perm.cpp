#include "perm.h"
#include<bits/stdc++.h>
int C,T;
void init(int c, int t) {
	C=c;
	T=t;
    return;
}
int a[80000];
std::vector<int> aaa[20];
int sf[100000],TT=0,nx[100000];
int fa(int x){
	if(nx[x]!=x){
		nx[x]=fa(nx[x]);
		return nx[x];
	}
	return x;
}
std::vector<int> perm(int n){
	if(C==9||C==10){
		memset(sf,0,sizeof(sf));
		for(int i=1;i<=n;i++){
			nx[i]=i;
		}
		a[1]=0;
		for(int i=n-1;i>=1;i--){
			//std::cout<<i-1<<" ";
			a[i+1]=query(0,i-1);
		}
		for(int i=n;i>=2;i--){
			a[i]=fa(a[i]);
			nx[a[i]]=fa(a[i]+1);
		}
	}else if(C==11||C==12){
		int mid;
		for(int i=n-1;i>=1;i--){
			a[i+1]=query(0,i-1);
			//std::cout<<a[i]<<" "<<i<<" ";
			if(a[i+1]==0){
				mid=i+1;
				break;
			}
		}
		for(int i=2;i<=mid;i++){
			a[i-1]=query(i-1,n-1);
			//std::cout<<a[i]<<" "<<i<<" ";
		}
	}else{
		for(int i=0;i<=n;i++){
			nx[i]=i;
		}
		int l,r;
		a[n]=query(0,n-2);
		a[1]=query(1,n-1);
		l=1;r=n;
		a[l]=fa(a[l]);
		nx[a[l]]=fa(a[l]+1);
		a[r]=fa(a[r]);
		nx[a[r]]=fa(a[r]+1);
		while(l+1<r){
			if(a[l]>a[r]){
				l++;
				a[l]=query(l,n-1);
				//std::cout<<l<<" "<<a[l]<<std::endl;
				a[l]=fa(a[l]);
				nx[a[l]]=fa(a[l]+1);
			}else{
				r--;
				//std::cout<<r-2<<" ";
				a[r]=query(0,r-2);
				a[r]=fa(a[r]);
				nx[a[r]]=fa(a[r]+1);
			}
			/*
			for(int i=0;i<=n;i++){
				std::cout<<nx[a[i]]<<" ";
			}
			std::cout<<std::endl;
			*/
		}
		
	}
	TT++;
    for(int i=1;i<=n;i++){
		aaa[TT].push_back(a[i]);
		//std::cout<<a[i]<<" ";
	}
	
    return aaa[TT];
}
/*
9 5
8
0 1 2 4 6 3 7 5
8
0 7 2 4 3 1 6 5
8
0 1 2 3 4 5 6 7
8
0 7 6 5 4 3 2 1
8
0 7 1 2 6 3 4 5

11 5
8
7 3 2 0 1 4 5 6
8
0 1 2 3 4 5 6 7
8
7 6 5 4 3 2 1 0
8
4 0 1 2 3 5 6 7
8
7 6 3 2 1 0 4 5

0 5
6
4 2 3 5 0 1
*/
