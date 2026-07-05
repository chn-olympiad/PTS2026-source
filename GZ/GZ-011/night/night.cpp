//GZ-011 毕节七星关东辰实验学校 洪崇昊 
#include<bits/stdc++.h>
#include<iostream>
using namespace std;
const int N=3e2;
int c,T;
int main(){
	freopen("night.in","r","stdin");
	freopen("night.out","w","stdout");
	cin>>c>>T;
	while(T--){
		int n,m,a[N],b[N];
		cin>>n>>m;
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		bool flag=0;
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
			if(b[i]) flag=1;
		}
		if(!flag){
			cout<<"No"<<endl;
			continue;
		}
		cout<<"Yes"<<endl<<endl;
	}
	return 0;
}
