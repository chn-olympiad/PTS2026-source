#include <bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,_a[N*3],*a=_a+N,b[N];
int sta[N];
bool ss(int l,int r){
//	printf("#%d %d\n",l,r);
	if(r-l+1==m){
		for(int i=l;i<=r;i++) if(a[i]!=b[i-l+1]) return 0;
		return 1;
	}
	int l1=a[l],l2=a[l+1],r1=a[r],r2=a[r-1],tl1=a[l-1],tl2=a[r+1];
	sta[++sta[0]]=0,a[r+1]=l1^l2;
	if(ss(l+2,r+1)) return 1;
	sta[sta[0]]=1,a[l-1]=r1^r2;
	if(ss(l-1,r-2)) return 1;
	
	a[l-1]=tl1,a[r+1]=tl2,sta[0]--;
	return 0;
}
void solve(){
	memset(_a,0,sizeof(_a));
	memset(b,0,sizeof(b));
	memset(sta,0,sizeof(sta));
	
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n>16){
		int flag=0;
		for(int i=1;i<=n;i++) flag^=a[i];
		for(int i=1;i<=m;i++) flag^=b[i];
		if(flag==0){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";cout<<"\n";
		}
		else cout<<"No\n";
		return;
	}
	if(ss(1,n)){
		cout<<"Yes\n";
		for(int i=1;i<=sta[0];i++) cout<<sta[i]+1<<" ";cout<<'\n';
	}
	else cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
/*

*/ 