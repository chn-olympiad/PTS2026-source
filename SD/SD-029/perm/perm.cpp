#include "perm.h"

void init(int c,int t){
	return ;
}
std::vector<int> perm(int n){
	vector<int> a(n);
	int p=0,p2=0;
	for(int i=0;i<n;i++){
		if(query(i,i)==1){
			a[i]=0;
			p=i;
		}
	}
	for(int i=0;i<n;i++){
		for(int j=i+1;j<n;j++){
			if(query(i,j)!=1){
				a[j]=1;
				else{
					int num=query(i,j)-1;
					for(int k=1;k<j;k++){
						a[k]=num;
						num--;
					}
				}
				num=query(i,j);
				p2=j;
				break;
			}
		}
	}
	int nume=n-1;
	for(int i=j+1;i<=n;i++){
		if(query(p2,j)!=num){
			a[i]=num;
			num++;
		}
		else {
			a[i]=nume;
			nume--;
		}
	}
	return std::a;
}
