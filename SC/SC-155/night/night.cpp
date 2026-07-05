#include<bits/stdc++.h>
using namespace std;
int c,t,m,n,yy,a[260],b[260],cc[1260],cmd[260],ccc[260];
void solve(int l,int r,int k){
	if(yy) return;
	if(r-l+1==m){ bool f=1;
		for(int i=l;i<=r;i++) if(b[i-l+1]!=cc[i]) f=0;
		if(f){for(int i=1;i<=n-m;i++)ccc[i]=cmd[i];yy=1;} 
		return;
	}
	cmd[k]=1; int x=cc[l],y=cc[l+1]; cc[r+1]=x^y; solve(l+2,r+1,k+1); cc[l]=x,cc[l+1]=y;
	cmd[k]=2; x=cc[r],y=cc[r-1]; cc[l-1]=x^y; solve(l-1,r-2,k+1); cc[r]=x,cc[r-1]=y;
}
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	cin>>c>>t; while(t--){
		cin>>n>>m; for(int i=1;i<=n;i++) cin>>a[i],cc[i+259]=a[i]; yy=0;
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n<=16){
			solve(260,259+n,1); if(!yy) cout<<"No\n";
			else{cout<<"Yes\n";for(int i=1;i<=n-m;i++)cout<<ccc[i]<<' ';cout<<endl;}
		}else if(c==3){
			int r=0; for(int i=1;i<=n;i++) r^=a[i];
			if(r!=b[1]) cout<<"No\n";
			else{cout<<"Yes\n";for(int i=1;i<=n-1;i++) cout<<"1 ";cout<<endl;}
		}else{
			for(int i=1;i<=n;i++) a[i]^=a[i-1];
			int s=0; for(int i=1;i<=m;i++) s^=b[i];
			int r=0; for(int i=1;i+m-1<=n;i++) if(a[n]==s&&(a[i+m-1]^a[i-1]==b[1]||a[i+m-1]^a[i-1]==b[2])) r=1;
			if(r){cout<<"Yes\n";for(int i=1;i<=n-2;i++) cout<<"1 "; cout<<endl;}
			else cout<<"No\n";
		} 
	}
}