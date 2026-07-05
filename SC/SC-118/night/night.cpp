#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[260],b[260],flag;
vector<int>v;
void dfs(int *x,int l){
	if(l==m){
		for(int i=1;i<=m;i++){
			if(x[i]!=b[i]){
				return;
			}
		}
		flag=1;
		return;
	}
	int f[20]={0};
	for(int i=3;i<=l;i++){
		f[i-2]=x[i];
	}
	f[l-1]=x[1]^x[2];
	dfs(f,l-1);
	if(flag){
		v.push_back(1);
		return;
	}
	f[1]=x[l-1]^x[l];
	for(int i=1;i<=l-2;i++){
		f[i+1]=x[i];
	}
	dfs(f,l-1);
	if(flag){
		v.push_back(2);
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(1<=c&&c<=2){
			flag=0;
			v.clear();
			dfs(a,n);
			if(!flag){
				cout<<"No\n";
			}
			else{
				cout<<"Yes\n";
				for(int i=n-m-1;i>=0;i--){
					cout<<v[i]<<" ";
				}
				cout<<"\n";
			}
		}
		if(c==3){
			int s=0;
			for(int i=1;i<=n;i++){
				s^=a[i];
			}
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}
			else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}