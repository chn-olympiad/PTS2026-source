
#include <vector>
#include "perm.h"
int num[39999];
int C,T;
void init(int c, int t){
	C=c,T=t;
}
std::vector<int> perm(int n){
	std::vector<int> ls,usi;
	ls.resize(n);
	int m=1145141919;
	int pos;
	for(int i=0;i<n;i++){
		num[i]=-1;
	}
	for(pos=0;pos<n;pos++){
		if(pos==n-1){
			ls[pos]=0;
			continue;
		}
		ls[pos]=-1;
		int p=query(pos+1,n-1);
		if(p<m){
			ls[pos]=p;
			m=p;
			num[p]=pos;
		}
		if(p==0){
			break;
		}
	}
//	std::cout<<pos<<"\n";
//	for(int i:ls){
//		std::cout<<i<<' ';
//	}
//	std::cout<<std::endl;
	m=1145141919;
	for(int j=n-1;j>pos;j--){
		ls[j]=-1;
		int p=query(0,j-1);
		if(p<m){
			num[p]=j;
			ls[j]=p;
			m=p;
		}
	}
//	for(int i:ls){
//		std::cout<<i<<' ';
//	}
//	std::cout<<std::endl;
	for(int i=0;i<n;i++){
		if(num[i]==-1){
			usi.push_back(i);
		}
	}
	for(int i=n-1;i>0;i--){
		if(num[i]!=-1){
			int p=num[i],dt;
			if(p>pos){
				dt=-1;
			}
			else{
				dt=1;
			}
			while(ls[p+dt]==-1){
				p+=dt;
				ls[p]=usi.back();
				usi.pop_back();
			}
		}
	}
//	for(int i:ls){
//		std::cout<<i<<' ';
//	}
//	std::cout<<std::endl;
	return ls;
}
