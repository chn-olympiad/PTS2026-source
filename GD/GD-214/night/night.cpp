#include<bits/stdc++.h>
using namespace std;
int _,t,n,m,a[1000],b[255];
stack<int>c[1000];
int ans[255],cur,win;
void dfs(int l,int r){
	if(win)return; 
//	for(int i=l;i<=r;i++)cerr<<a[i]<<' ';cerr<<'\n';
	if(r-l==m-1){
		int fl=1;
		for(int i=1,j=l;i<=m&&fl;i++,j++)fl&=(a[j]==b[i]);
		if(fl){
			win=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<ans[i]<<' ';
			cout<<'\n';
		}
		return;
	}
	c[r+1].push(a[r+1]),a[r+1]=a[l]^a[l+1],ans[++cur]=1;
	dfs(l+2,r+1),--cur,a[r+1]=c[r+1].top(),c[r+1].pop();
	c[l-1].push(a[l-1]),a[l-1]=a[r]^a[r-1],ans[++cur]=2;
	dfs(l-1,r-2),--cur,a[l-1]=c[l-1].top(),c[l-1].pop();
}
int ll[255][255],rr[255][255],to1[255][255],to2[255][255],pre[255],suf[255];
void print1(int x,int y){
	int z=n-m;
	while(x+y>1){
		if(to1[x][y]==1)cout<<1<<' ',x-=2,y++;
		else cout<<2<<' ',x++,y-=2;
		z--;
	}
	while(z--)cout<<2<<' ';
	cout<<'\n';
}
void print2(int x,int y){
	int z=n-m;
	while(x+y>1){
		if(to2[x][y]==1)cout<<1<<' ',x-=2,y++;
		else cout<<2<<' ',x++,y-=2;
		z--;
	}
	while(z--)cout<<1<<' ';
	cout<<'\n';
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(_==3){
		for(int i=2;i<=n;i++)a[1]^=a[i];
		if(a[1]==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<1<<' ';
			cout<<'\n';
		}else cout<<"No\n";
	}else if(_>=4&&_<=6){
		memset(ll,0,sizeof(ll)),memset(rr,0,sizeof(rr));
		ll[1][0]=rr[0][1]=1;
		for(int i=2;i<=n;i++){
			for(int j=0;j<=i;j++){
				int k=i-j;
				if(j>=2){
					if(ll[j-2][k+1])ll[j][k]=1,to1[j][k]=1;
					if(rr[j-2][k+1])rr[j][k]=1,to2[j][k]=1;
				}
				if(k>=2){
					if(ll[j+1][k-2])ll[j][k]=1,to1[j][k]=2;
					if(rr[j+1][k-2])rr[j][k]=1,to2[j][k]=2;
				}
			}
		}
//		cerr<<"OK\n";
		for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
		suf[n+1]=0;for(int i=n;i>=1;i--)suf[i]=suf[i+1]^a[i];
		for(int i=0;i<=n;i++)for(int j=i+2;j<=n+1;j++){
//			cerr<<i<<' '<<n+1-j<<' '<<ll[i][n+1-j]<<' '<<rr[i][n+1-j]<<'\n';
			if(ll[i][n+1-j]){
				int x=pre[i]^suf[j],y=pre[n]^x;
				if(b[1]==x&&b[2]==y)return cout<<"Yes\n",print1(i,n+1-j),void();
			}
			if(rr[i][n+1-j]){
				int y=pre[i]^suf[j],x=pre[n]^y;
				if(b[1]==x&&b[2]==y)return cout<<"Yes\n",print2(i,n+1-j),void();
			}
		}
		cout<<"No\n";
	}else{
		for(int i=1;i<=n;i++)a[300+i]=a[i];
		win=0,dfs(301,300+n);
		if(!win)cout<<"No\n";
	}
}
int main(){
//	system("checker night2.in night.out");return 0;
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>_>>t;
	while(t--)solve();
}
