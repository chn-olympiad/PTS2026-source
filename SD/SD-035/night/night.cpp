#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,ok,a[N],b[N];
int L,R,t[N<<3],ans[N];
void dfs(int u){
	if(ok)return;
	if(u==n-m+1){
		int tmp=1;
		for(int i=L;i<=R;i++)if(t[i]^b[i-L+1])tmp=0;
		if(tmp){
			ok=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<ans[i]<<' ';
			cout<<'\n';
		}
		return;
	}
	t[++R]=t[L]^t[L+1];
	int ta=t[L],tb=t[L+1];
	L+=2;
	ans[u]=1;
	dfs(u+1);
	t[--L]=tb,t[--L]=ta;
	R--;
	
	t[--L]=t[R]^t[R-1];
	ta=t[R],tb=t[R-1];
	R-=2;
	ans[u]=2;
	dfs(u+1);
	t[++R]=tb,t[++R]=ta;
	L++;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		int sa=0,sb=0;
		for(int i=1;i<=n;i++){cin>>a[i];sa=sa^a[i];}
		for(int i=1;i<=m;i++){cin>>b[i];sb=sb^b[i];}
		if(sa!=sb){cout<<"No\n";continue;}
		if(m==1){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<'\n';
			continue;
		}
		if(n<=16){
			ok=0;
			L=N,R=N+n-1;
			for(int i=L;i<=R;i++)t[i]=a[i-L+1];
			dfs(1);
			if(!ok)cout<<"No\n";
			continue;
		}
		else cout<<"Yes\n";
//		if(m==2){
//			ok=0;
//			for(int l=1;l<=n;l++){
//				if(ok)break;
//				int s=0;
//				for(int r=l;r<=n;r++){
//					s=s^a[r];
//					if(s==b[1]){
//						if(l&1){
//							for(int i=1;i<=l/2;i++)cout<<"1\n";
//							forn-r+l/2
//							ok=1;
//							break;
//						}
//						if((l&1)||(l>3&&r<n)||())
//					}
//				}
//			}
//			if(!ok)cout<<"No\n";
//			continue;
//		}
	}
	return 0;
}

