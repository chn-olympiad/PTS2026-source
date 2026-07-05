#include<bits/stdc++.h>
using namespace std;
int c,t,ans,a[2010],b[2010],n,k,an[2010];
char ch;
bool check(int x,int y){
	for(int i=x;i<=y;i++){
		if(i-x+1>n)return 0;
		if(b[x]<a[i-x+1])return 1;
	}
	if(y-x+1<n)return 1;
	return 0;
}
void dfs(int x){
	if(x>1){
		int fl=0;
		for(int i=1;i<x;i++){
			if(i+n-1>=x)break;
			int fll=0;
			for(int j=i;j<=i+n-1;j++){
				if(b[j]!=a[j-i+1]){
					fll=1;
					break;
				}
			}
			if(!fll){
				fl=1;
				break;
			}
		}
		if(fl){
			int sum=0;
			for(int i=1;i<x;i++){
				for(int j=i;j<x;j++){
					if(check(i,j)){
						sum++;
					}
				}
			}
			if(sum==k){
				if(ans>x-1){
					ans=x-1;
					for(int i=1;i<=ans;i++){
						an[i]=b[i];
					}
				}
			}
		}
	}
	if(x==16){
		return ;
	}
	b[x]=0;
	dfs(x+1);
	b[x]=1;
	dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			cin>>ch;
			if(ch=='1'){
				a[i]=1;
			}
			else{
				a[i]=0;
			}
		}
		ans=1e9;
		dfs(1);
		if(ans==1e9){
			cout<<"Impossble"<<endl;
		}
		else{
			for(int i=1;i<=ans;i++){
				cout<<an[i];
			}
			cout<<endl;
		}
	}
}
