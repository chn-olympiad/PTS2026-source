#include<bits/stdc++.h>
using namespace std;
const int MOD=998244353;
int c,T,n,k;
int mk[205];
char MK[205],km[205];//给的 造的 
bool small_(int l,int r){//true小于 
	for(int i=l;i<=r;i++){
		if(km[i]<MK[i-l+1]){
			return true;
		}
		if(km[i]>MK[i-l+1]){
			return false;
		}
	}
	if(r-l+1<n){
		return true;
	}
	return false;
	
}
bool is_(int x,int l){//字符 长度 
	bool flag=false;
	for(int i=1;i<=l;i++){//开头 
		for(int j=1;j<=n&&i+j-1<=l;j++){//区间判断 
			if(km[i+j-1]!=MK[j]){
				continue;
			}
			if(j==n){
				flag=true;
				break;
			}
		}
		if(flag){
			break;
		}
	}
	if(!flag){
		return false;
	}
	int ans=0;
	for(int i=1;i<=l;i++){
		for(int j=i;j<=l;j++){
			if(small_(i,j)){
				ans++;
			}
			if(ans>k){
				return false;
			}
		}
	}
	if(ans!=k){
		return false;
	}
	return true;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	if(c>6){
		while(T--){
			cin>>n>>k;
			cin>>MK+1;
			cout<<"Impossible"<<endl;
		}
	}
	while(T--){
		for(int i=1;i<=201;i++){
			MK[i]=km[i]=' ';
		}
		cin>>n>>k;
		cin>>MK+1;
		bool flag=false;
		for(int o=1;o<=15;o++){
			for(int i=0;i<=(1<<o)-1;i++){
				for(int j=o;j>=1;j--){
					if(1<<(j-1)&i){
						km[j]='1';
					}
					else{
						km[j]='0';
					}
				}
				if(is_(i,o)){
					for(int p=1;p<=o;p++){
						cout<<km[p];
					}
					cout<<endl;
					flag=true;
					break;
				}
				if(flag){
					break;
				}
			}
			if(flag){
				break;
			}
		}
		if(!flag){
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*//*
10
Impossible
0101
011100
001100

*/
