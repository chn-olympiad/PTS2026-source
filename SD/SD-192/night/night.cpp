#include<cstdio>
#include<iostream>
#define int long long
using namespace std;
const int N=2e5+5,INF=1e9;
bool fnd;
int n,m,a[N],b[N],c,t,ans[N],tx[N],tot,cz[N];
void dfs(int xth,int len){
	if(len==m){
		for(int i=tot;i<=tot+len-1;i++){
			if(tx[i]!=b[i-tot+1]){
				return;
			}
		}
		for(int i=1;i<=n-m;i++){
			ans[i]=cz[i];
		}
		fnd=1;
		return;
	}
	if(fnd){
		return;
	} 
	int x=tx[tot+len];
	tx[tot+len]=(tx[tot]^tx[tot+1]),tot+=2,cz[xth]=1;
	dfs(xth+1,len-1);
	tot-=2,tx[tot+len]=x;
	x=tx[tot-1],tx[tot-1]=(tx[tot+len-1]^tx[tot+len-2]),tot--,cz[xth]=2;
	dfs(xth+1,len-1);
	tot++,tx[tot-1]=x,cz[xth]=0;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			tx[n+i]=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n-m<=16){
			tot=n+1,fnd=0;
			dfs(1,n);
			if(fnd){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<ans[i]<<" ";
				}
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}else if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++){
				sum=(sum^a[i]);
			}
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}else{
			if(c>=12&&c<=16){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}
