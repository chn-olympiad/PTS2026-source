//西安市含光中学 魏千淏 SN-0028 
#include<bits/stdc++.h>
using namespace std;
int c,T,n,m,t,l,r;
int a[305],b[305],sol[305];
bool check(){
	for(int i=1;i<=n;i++){
		if(a[i]!=b[l+i-1]){
			return false;
		}
	}
	return true;
}
void dfs(int now,int tot){
	if(tot==t&&check()==true){
		
	}
}
void print(){
	for(int i=l;i<=r;i++){
		cout<<sol[i]<<" ";
	}
	cout<<endl;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		t=n-m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int j=1;j<=m;j++){
			cin>>b[j];
		}
		if(check()==true){
			cout<<"Yes"<<endl;
			print();
		}else{
			cout<<"No"<<endl;
		}
	}
	
	return 0;
}
