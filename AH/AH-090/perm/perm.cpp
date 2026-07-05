#include "perm.h"
#include<bits/stdc++.h>
int f[1005][1005];
int s[1005];
void init(int c, int t) {
//	std::cin>>c>>t;
    return;
}
int nowfind;
std::vector<int>ve;
void find(int x,int id1,int id2,int n){
//	cout<<x<<" "<<id1<<" "<<id2<<" "<<n<<endl;
//	for(int i=1;i<=n;i++){
//		cout<<s[i]<<" ";
//	}
//	cout<<endl;
	if(x==n){
		for(int i=1;i<=n;i++){
			ve.push_back(s[i]);
		}
		return;
	}
	if(f[id1][id2]>x){
		while(s[id1]!=0x3f3f3f3f)id1++;
		s[id1]=x;
		find(x+1,id1,id2,n);
		return;
	}
	for(int i=id1-1;i>=1;i--){
		if(f[i][id2]>=x+1){
			s[i]=x;
			find(x+1,i,id2,n);
			break;
		}
	}
	for(int i=id2+1;i<=n;i++){
		if(f[id1][i]>=x+1){
			s[i]=x;
			find(x+1,id1,i,n);
			break;
		}
	}
}
std::vector<int>perm(int n) {
	memset(s,0x3f,sizeof(s));
	while(ve.size())ve.pop_back();
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			f[i][j]=query(i-1,j-1);
		}
	}
	for(int i=1;i<=n;i++){
		if(f[i][i]==1)s[i]=0,find(1,i,i,n);
	}
	return ve;
}
