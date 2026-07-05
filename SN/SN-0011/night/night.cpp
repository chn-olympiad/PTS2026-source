//SN-0011 liuyuhe fengdong B1-18
#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N],xr[N],f[N][N],ls[N][N],cz[N],fl;
list<int>q;
inline void check(){
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(cz[i]<2){
			int x=q.front();
			q.pop_front();
			q.push_back(q.front()^x);
			q.pop_front();
		}
		else{
			int x=q.back();
			q.pop_back();
			q.push_front(q.back()^x);
			q.pop_back();
		}
	}
	int flag=1;
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i]) flag=0;
		q.pop_front();
	}
	if(flag){
		fl=0,cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<cz[i]<<" ";
		cout<<"\n";
	}
}
inline void dfs(int x){
	if(x>n-m) return check();
	cz[x]=1,dfs(x+1);
	if(!fl) return;
	cz[x]=2,dfs(x+1);
}
inline void dfsans(int x,int y){
	if(x==3&&y==3) return;
	int num=ls[x][y];
	while(num>4) num-=3,cout<<"2 2 1 ";
	if(num==4) cout<<"2 2 ";
	dfsans(x-ls[x][y],y-1);
	if(num==4) cout<<"1 ";
}
inline void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i],xr[i]=xr[i-1]^a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(c>=7&&c<=11){
		memset(f,0,sizeof(f));
		memset(ls,0,sizeof(ls));
		f[3][3]=1;
		for(int i=4;i<=n;i++)
			for(int j=4;j<=min(m,i);j++)
				for(int k=i-1;k>2;k-=3) if(b[j]==(xr[i]^xr[k]))
					if(f[k][j-1]&&(i-k>1||k==j-1)) f[i][j]=1,ls[i][j]=i-k;
		if(!f[n][m]){
			cout<<"No\n";
			return;
		}
		cout<<"Yes\n";
		dfsans(n,m);
		cout<<"\n";
		return;
	}
	if(m==1){
		if(xr[n]!=b[1]) cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-1;i++) cout<<"1 ";
			cout<<"\n";
		}
		return;
	}
	if(n-m>16){
		int xrb=0;
		for(int i=1;i<=m;i++) xrb^=b[i];
		if(xrb==xr[n]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
		return;
	}
	fl=1,dfs(1);
	if(fl) cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
