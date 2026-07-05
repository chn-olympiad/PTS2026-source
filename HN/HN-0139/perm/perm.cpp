#include "perm.h"
void init(int c,int t){
	return ;
}
long long a[105][105],b[105],u[105],bot=0,nn;
bool bo[105],bo2[105];
void abc(long long a1){
	if(a1>=nn){
		for(int i=0;i<=nn;i++){
			bo2[i]=0;
		}
		for(int i=a1-1,j=0;i>=0;i--){
			bo2[b[i]]=1;
			while(bo2[j]==1){
				j++;
			}
			if(a[i][a1-1]!=j){
				return ;
			}
		}
		bot=1;
		for(int i=0;i<=a1-1;i++){
			u[i]=b[i];
		}
		return ;
	}
	for(int i=0;i<=nn;i++){
		bo2[i]=0;
	}
	for(int i=a1-1,j=0;i>=0;i--){
		bo2[b[i]]=1;
		while(bo2[j]==1){
			j++;
		}
		if(a[i][a1-1]!=j){
			return ;
		}
	}
	for(int i=0;i<=nn-1;i++){
		if(bo[i]==0){
			bo[i]=1;
			b[a1]=i;
			abc(a1+1);
			if(bot==1){
				return ;
			}
			bo[i]=0;
		}
	}
	return ;
}
std::vector<int> perm(int n){
	for(int l=0;l<=n-1;l++){
		for(int r=l;r<=n-1;r++){
			a[l][r]=query(l,r);
		}
	}
	for(int i=0;i<=n-1;i++){
		bo[i]=0;
	}
	bot=0;
	nn=n;
	abc(0);
	std::vector<int> pp;
	pp.clear();
	for(int i=0;i<=n-1;i++){
		pp.push_back(u[i]);
	}
	return pp;
}//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
