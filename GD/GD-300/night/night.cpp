#include<bits/stdc++.h>
using namespace std;
int d[1100001],e[114514],a[114514],b[114514];
int n,m;
bool dfs(int x){
	if(x>n-m){
		int l=114514,r=0;
		for(int i=1;i<=n;i++){
			d[l+i]=a[i];
		}r=l+n;
		for(int i=1;i<=n-m;i++){
			if(e[i]==2){
				d[l]=d[r]^d[r-1];
				r-=2;
				l--;
			}else{
				d[r+1]=d[l+1]^d[l+2];
				r++;
				l+=2;
			}
		}for(int i=1;i<=m;i++){
			if(d[l+i]!=b[i]){
				return false;
			}
		}cout<<"Yes"<<"\n";
		for(int i=1;i<=n-m;i++){
			cout<<e[i]<<" ";
		}cout<<"\n";
		return true;
	}for(int i=1;i<=2;i++){
		e[x]=i;
		if(dfs(x+1))
			return true;
	}return false;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c<=2||(17<=c&&c<=19)){
			if(!dfs(0)){
				cout<<"No"<<"\n";
			}
		}else if(c==3||m==1){
			int ret=0;
			for(int i=1;i<=n;i++){
				ret^=a[i];
			}if(ret==b[1]){
				cout<<"Yes"<<"\n";
				for(int i=1;i<n;i++){
					cout<<1<<" ";
				}cout<<"\n";
			}else{
				cout<<"No"<<"\n";
			}
		}
	}
	return 0;
}
