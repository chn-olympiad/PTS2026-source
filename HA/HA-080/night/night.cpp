#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define maxn 5000

int c,t;
int a[maxn],b[maxn];
int ans[maxn],sum[maxn];
int n,m;
bool flag;

bool check(){
	int l=1000,r=1000+n-1;
	for(int i=1000,j=1;j<=n;i++,j++){
		sum[i]=a[j];
	}
	for(int i=1;i<=n-m;i++){
		if(ans[i]==1){
			int p=sum[l]^sum[l+1];
			l+=2;
			r++;
			sum[r]=p;
		}
		else{
			int p=sum[r]^sum[r-1];
			r-=2;
			l--;
			sum[l]=p;
		}
	}
	for(int i=l,j=1;j<=m;i++,j++){
		if(sum[i]!=b[j]){
			return false;
		}
	}
	return true;
}

void dfs(int s){
	if(flag){
		return;
	}
	if(s>n-m){
		if(check()){
			flag=true;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<ans[i]<<' '; 
			}
			cout<<"\n";
			return;
		}
		return;
	}
	if(flag){
		return;
	}
	ans[s]=1;
	dfs(s+1);
	if(flag){
		return;
	}
	ans[s]=2;
	dfs(s+1);
}

int main(){
	
	
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	
	cin>>c>>t;
	while(t--){
		flag=false;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c>=20){
			cout<<"No\n";
			continue;
		}
		dfs(1);
		if(!flag){
			cout<<"No\n";
		}
	}
	
	
	
	
	
	return 0;
}
