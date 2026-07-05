#include<iostream>
using namespace std;
int c1,T,n,m,a[251],b[251],g[251],h,t,op,c[251],ans1;
void dfs(int u){
	if(op)return;
	if(u==n-m+1){
		for(int i=101;i<=101+n;i++)c[i]=a[i-100];
		h=101;
		t=100+n;
		for(int i=1;i<u;i++){
			if(g[i]==1){
				h+=2;
				t+=1;
				c[t]=(c[h-1]^c[h-2]);
			}else{
				h-=1;
				t-=2;
				c[h]=(c[t+1]^c[t+2]);
			}
		}
		for(int i=1;i<=m;i++){
			if(c[h-1+i]!=b[i])return;
		}
		op=1;
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)cout<<g[i]<<" ";
		cout<<endl;
		return;
	}
	g[u]=1;
	dfs(u+1);
	g[u]=2;
	dfs(u+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int ans=0;
	cin>>c1>>T;
	while(T--){
		ans1=0;
		op=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			ans^=a[i];
		}
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c1==3){
			if(ans==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)cout<<1<<" ";
				cout<<endl;
			}else cout<<"No"<<endl;
		}
		else{
			dfs(1);
			if(!op)cout<<"No"<<endl;
		}
	}
	return 0;
}
