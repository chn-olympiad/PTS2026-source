#include<bits/stdc++.h>
using namespace std;
const int N=52,M=2010,inf=1e9+7;
int n,k,a[N],dp[M];
bool ok0(int l,int r){
	for(int i=1;i<=n;i++)
	if(a[i])return false;
	return true;
}
int calc0(int len){
	if(len<n)return len*(len+1)/2;
	return (n-1)*n/2+(len-n+1)*(n-1);
}
int b[M],tot=0;
void work0(){
	if(n==1){
		if(k==0)cout<<0<<"\n";
		else cout<<"Impossible\n";
		return ;
	}
	for(int i=0;i<=k;i++)dp[i]=inf;
	dp[0]=0;
	for(int i=510;i>=1;i--){
		for(int j=0;j<=k;j++){
			if(j+calc0(i)>k)break;
			if(j>0)dp[j+calc0(i)]=min(dp[j+calc0(i)],dp[j]+1+i);
			else dp[j+calc0(i)]=min(dp[j+calc0(i)],dp[j]+i);
		}
		if(i==n)dp[0]=inf;
	}
	if(dp[k]==inf)cout<<"Impossible\n";
	else {
		int now=k;tot=0;
		while(now>0){
			int pos=0;
			for(int i=510;i>=1;i--)
			if(now>=calc0(i)&&(now-calc0(i)==0||dp[now-calc0(i)]+1+i==dp[now]))pos=i;
			b[++tot]=pos;
			now-=calc0(pos);
		}
		for(int i=tot;i>=1;i--){
			if(i<tot)cout<<1;
			for(int j=1;j<=b[i];j++)cout<<0;
		}
		cout<<"\n";
	}
	return ;
}

int c[N];
bool check(int s,int m){
	for(int i=1;i<=m;i++)c[i]=(s&1),s/=2;
	int cnt=0,ok=0;
	for(int i=1;i<=m;i++)
	for(int j=i;j<=m;j++){
		int t=i,np=1;
		while(t<=j&&np<=n&&c[t]==a[np])++t,++np;
		if(t==j+1){
			if(np==n+1)ok=1;
			else ++cnt;
		}
		else{
			if(np==n+1)continue;
			else if(c[t]<a[np])++cnt;
		}
	}
	if(ok&&cnt==k)return 1;
	return 0;
}
void work(){
	int ans=-1,len=-1;
	for(int i=1;i<=15;i++){
		for(int s=0;s<(1<<i);s++)
		if(check(s,i))ans=s,len=i;
		if(ans!=-1)break;
	}
	if(ans==-1)cout<<"Impossible\n";
	else {
		for(int i=1;i<=len;i++){
			cout<<(ans&1);
			ans/=2;
		}
		cout<<"\n";
	}
	return ;
}
const int M1=110;
int n0;
struct node{short i,j,p;bool w;};
bool f[M1][M][N][2],g[M1][M][N][2];
node pre[M1][M][N][2];
void work1(){
	n0=0;
	memset(f,0,sizeof(f));
	f[0][0][0][0]=1;
	for(short i=0;i<=min(k,M1-6);i++)
	for(short j=0;j<=k;j++)
	for(short p=0;p<=n;p++){
		if(f[i][j][p][0]){
			short ni=i,nj=j,np=p;bool nw=0;
			++ni;nj+=i+1;
			np=0;nw=0;
			if(nj<=k){
				f[ni][nj][np][nw]=1;g[ni][nj][np][nw]=0;
				pre[ni][nj][np][nw]=(node){i,j,p,false};
			}
			ni=i,nj=j,np=p,nw=0;
			++ni;np=min(np+1,n);
			if(np<n)nj+=i+1;
			else nj+=n-1,nw=1;
			if(nj<=k){
				f[ni][nj][np][nw]=1;g[ni][nj][np][nw]=1;
				pre[ni][nj][np][nw]=(node){i,j,p,false};
			}
		}
		if(f[i][j][p][1]){
			short ni=i,nj=j,np=p;bool nw=1;
			++ni;nj+=i+1;
			np=0;nw=1;
			if(nj<=k){
				f[ni][nj][np][nw]=1;g[ni][nj][np][nw]=0;
				pre[ni][nj][np][nw]=(node){i,j,p,true};
			}
			ni=i,nj=j,np=p,nw=1;
			++ni;np=min(np+1,n);
			if(np<n)nj+=i+1;
			else nj+=n-1,nw=1;
			if(nj<=k){
				f[ni][nj][np][nw]=1;g[ni][nj][np][nw]=1;
				pre[ni][nj][np][nw]=(node){i,j,p,true};
			}
		}
	}
	int ni=-1,nj=-1,np=-1,nw=-1;
	for(int i=1;i<=min(k,M1-6);i++){
		for(int p=0;p<=n;p++)
		if(f[i][k][p][1]){
			ni=i,nj=k,np=p,nw=1;break;
		}
		if(ni!=-1)break;
	}
	tot=0;
	if(ni==-1)cout<<"Impossible\n";
	else{
		while(ni>0){
			b[++tot]=g[ni][nj][np][nw];
			node t=pre[ni][nj][np][nw];
			if(t.i!=ni-1){
				cout<<"wegweg"<<endl;
			}
			ni=t.i,nj=t.j,np=t.p,nw=t.w;
		}
		for(int i=tot;i>=1;i--)cout<<b[i];
		cout<<"\n";
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cid,T;cin>>cid>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char c;cin>>c;
			a[i]=c-'0';
		}
		if(cid>=1&&cid<=3)work();
		else if(ok0(1,n))work0();
		else work1();
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 1
7 1997
1111111
*/
