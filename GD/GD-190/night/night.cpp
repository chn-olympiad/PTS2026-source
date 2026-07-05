#include <bits/stdc++.h>
using namespace std;
const int N=1e5;
int type,t,n,m,a[N],b[N],p[N],w[N];
bool ok=0;
void dfs(int l,int r,int dep){
	if(ok)return;
	if(r-l+1==m){
		bool flag=1;
		for(int i=l,cnt=1;i<=r;i++)flag&=(p[i]==b[cnt]),cnt++;
		if(flag){
			ok=1;
			cout <<"Yes\n";
			for(int i=1;i<=n-m;i++)cout <<w[i]<<" ";
			cout <<"\n";
		}
		return;
	}
	int x,y;
	x=p[r],y=p[r-1];
	p[l-1]=p[r]^p[r-1],w[dep+1]=2;
	dfs(l-1,r-2,dep+1);
	p[r]=x,p[r-1]=y;
	
	x=p[l],y=p[l+1];
	p[r+1]=p[l]^p[l+1],w[dep+1]=1;
	dfs(l+2,r+1,dep+1);
	p[l]=x,p[l+1]=y;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >>type>>t;
	while(t--){
		cin >>n>>m;
		for(int i=1;i<=n;i++)cin >>a[i];
		for(int i=1;i<=m;i++)cin >>b[i];
		if(n==m){
			bool flag=1;
			for(int i=1;i<=n;i++)flag&=(a[i]==b[i]);
			if(flag){
				cout <<"Yes\n\n";
				continue;
			}
		}
		if(m==1){
			int ans=0;
			for(int i=1;i<=n;i++)ans^=a[i];
			if(ans==b[1]){
				cout <<"Yes\n";
				for(int i=1;i<n;i++)cout <<"1 ";
				cout <<"\n";
			}else cout <<"No\n";
			continue;
		}
		int l=2*n+1,r=l-1;
		for(int i=1;i<=n;i++)p[++r]=a[i];
		ok=0;
		dfs(l,r,0);
		if(!ok)cout <<"No\n";
	}
	return 0;
}

