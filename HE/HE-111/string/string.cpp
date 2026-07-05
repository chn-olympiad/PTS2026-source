#include<bits/stdc++.h>
using namespace std;
const int N=3010;
int c,t,n,k,g[N],pre[N];
string s;
int a[N],ans,way[N];

void output0(int x){
	if(pre[x]==0){
		for(int i=1;i<=g[x];i++) cout<<0;
		return;
	}
	output0(pre[x]);
	cout<<1;
	output0(x-pre[x]);
}

void dfs(int x,int turn,int l,int r){
	if(x>15) return;
	if(r-l+1>ans) return;
	int sum=0;
	for(int s=l;s<=r;s++){
		int flag=0;
		for(int i=s,j=15;j<15+n&&i<=r;i++,j++){
			if(a[i]<a[j]){
				flag=1,sum+=r-i+1;
				break;
			}else if(a[i]>a[j]) break;
			else if(j!=14+n) sum++;
		}
	}
	if(sum==k){
		if(r-l+1<ans){
			for(int i=l,j=1;i<=r;i++,j++) way[j]=a[i];
			ans=r-l+1;
		}
		return;
	}
	if(!turn){
		a[l-1]=0;
		dfs(x+1,turn,l-1,r);
		a[l-1]=1;
		dfs(x+1,turn,l-1,r);
		dfs(x,1,l,r);
	}else{
		a[r+1]=0;
		dfs(x+1,turn,l,r+1);
		a[r+1]=1;
		dfs(x+1,turn,l,r+1);
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(4<=c&&c<=6){
		while(t--){
			cin>>n>>k;
			cin>>s;
			if(n*(n-1)/2>k){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=k;i++) g[i]=1e9,pre[i]=0;
			int sum=1,i;
			for(i=1;i<n;sum+=(++i)) g[sum]=i;sum--;
			for(;sum<=k;sum+=n-1,i++) g[sum]=i;
			for(int i=1;i<=k;i++){
				for(int j=1;j<=i/2;j++){
					if(g[i]>g[i-j]+1+g[j]){
						g[i]=g[i-j]+1+g[j];
						pre[i]=i-j;
					}
				}
			}
			if(g[k]==1e9){
				cout<<"Impossible\n";
				continue;
			}
			output0(k);
			cout<<"\n";
		}
		return 0;
	}
//	if(1<=c&&c<=3){
		while(t--){
			ans=1e9;
			cin>>n>>k;
			for(int i=15;i<15+n;i++){
				char tmp;
				cin>>tmp;
				a[i]=tmp-'0';
			}
			dfs(n+1,0,15,14+n);
			if(ans==1e9) cout<<"Impossible\n";
			else{
				for(int i=1;i<=ans;i++) cout<<way[i];
				cout<<"\n";
			}
		}
		return 0;
//	}
//	return 0;
}

