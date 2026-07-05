#include<bits/stdc++.h>
using namespace std;
bool MB1;
const int N=5010,INF=1e9; 
int n,k;
int a[N],b[N],c;
namespace solve1{
	bool com(int l,int r){
		for(int i=l,j=1;i<=r&&j<=n;i++,j++){
			if(b[i]!=a[j])return b[i]<a[j];
		}
		return (r-l+1<n);
	}
	bool ask(int len){
		int ans=0;
		
		for(int i=1;i<=len;i++){
			for(int j=i;j<=len;j++){
				if(com(i,j)){
					ans++;
				}
			}
		}
		return (ans==k);
	}
	bool check(int len){
		for(int S=0;S<(1<<len);S++){
			for(int i=0;i<=len;i++){
				int cnt=0;
				for(int l=0;l<i;l++){
					b[++cnt]=((S>>l)&1);
				}
				for(int i=1;i<=n;i++) b[++cnt]=a[i];
				for(int l=i;l<len;l++){
					b[++cnt]=((S>>l)&1);
				}
				/*if(cnt==6){
					for(int i=1;i<=cnt;i++) cout<<b[i];
					cout<<endl;
					cout<<ask(cnt)<<endl;
				}*/
				if(ask(cnt)){
					for(int i=1;i<=cnt;i++)cout<<b[i];
					cout<<endl;
					return true;
				}
			} 
		}
		return false;
	}
	void solve(){
		int f=0;
		for(int len=0;len<=15;len++){
			if(check(len)){
				f=1;break;
			}
		}
		if(f==0) cout<<"Impossible"<<endl;
	}
};
namespace solve2{
	int dp[N],pre[N],con[N];
	int get(int len){
		return (len+(len-n+1)+1)*(n-1)/2;
	}
	void solve(){
		if((n*(n+1))/2-1>k){
			cout<<"Impossible"<<endl;
		}
		else{
			memset(dp,0x3f,sizeof dp);
			dp[0]=0;
			for(int i=1;i<=k;i++){
				for(int j=1;j<=k;j++){
					if(j<n&&(j*(j+1)/2<=i)){
						if(dp[i]>dp[i-(j*(j+1)/2)]+1+j)
						dp[i]=dp[i-(j*(j+1)/2)]+1+j,pre[i]=j,con[i]=(j*(j+1)/2);
					}
					else if(j>=n&&get(j)<=i){
						if(dp[i]>dp[i-get(j)]+1+j){
							dp[i]=dp[i-get(j)]+1+j,pre[i]=j,con[i]=get(j);
						}
					}
				}
			}
			int las=0,tmp=INF;
			for(int len=n;len<=k;len++){
				int res=get(len);
				if(k>=res&&dp[k-res]+len<tmp) las=len,tmp=dp[k-res]+len; 
				//if(len==334) cout<<res<<" "<<dp[k-res]<<" "<<len<<endl;
			}
			//cout<<las<<" "<<tmp<<" "<<get(las)<<" "<<k<<endl;
			for(int i=1;i<=las;i++) cout<<0;		
			int d=k-get(las);
			if(d)cout<<1;
			while(d){
				//cout<<d<<" "<<pre[d]<<endl;
				for(int j=1;j<=pre[d];j++) cout<<0;
				if(d-con[d]) cout<<1;
				d=d-con[d];
			}
			cout<<endl;
			
		}
	}
};
namespace solve3{
	const int M=2010,dM=2010,dN=2;
	bool dp[M][dN][dM];
	struct node{
		int x,y,z;
	}pre[M][dN][dM];
	void solve(){
		int dm=M-10,dn=dN-10;
		memset(dp,0,sizeof dp);
		dp[0][0][k]=1;
		int f=0;
		for(int i=0;i<=dm;i++){
			for(int z=0;z<=k;z++){
				if(dp[i][0][z]){
					if(z-(i+1)>=0) dp[i+1][0][z-(i+1)]|=dp[i][0][z],pre[i+1][0][z-(i+1)]={i,0,z};
					int len=(i+n+i+1)*(n)/2;
					if(z-len+(i+1)>=0) dp[i+n][1][z-len+i+1]|=dp[i][0][z],pre[i+n][1][z-len+i+1]={i,0,z};					
				}
				if(dp[i][1][z]){
					if(z-(n-1)>=0) dp[i+1][1][z-(n-1)]|=dp[i][1][z],pre[i+1][1][z-(n-1)]={i,1,z};
					if(z-(i+1)>=0) dp[i+1][0][z-(i+1)]|=dp[i][1][z],pre[i+1][0][z-(i+1)]={i,1,z};
				}

			}
			if(dp[i][1][0]){
				f=1;
				int x=i,y=1,z=0;
				while(x){
					int nx=pre[x][y][z].x,ny=pre[x][y][z].y,nz=pre[x][y][z].z;
					if(y==1) for(int i=nx+1;i<=x;i++) cout<<1;
					else cout<<0;
					x=nx,y=ny,z=nz;
				}
				cout<<endl;
				break;
			}
			if(dp[i][0][0]){
				f=1;
				int x=i,y=0,z=0;
				while(x){
					int nx=pre[x][y][z].x,ny=pre[x][y][z].y,nz=pre[x][y][z].z;
					if(y==1) for(int i=nx+1;i<=x;i++) cout<<1;
					else cout<<0;
					x=nx,y=ny,z=nz;
				}
				cout<<endl;
				break;				
			}			
		}
		if(!f) cout<<"Impossible"<<endl;
	}
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		char x;cin>>x;
		a[i]=x-'0';
	}
	if(c>=1&&c<=3) solve1::solve();
	else if(c>=4&&c<=6) solve2::solve();
	else if(c>=7&&c<=9) solve3::solve();
	else cout<<"Impossible"<<endl;
}

bool MB2;
void start(){
	#ifdef GNF
	freopen("1.in","r",stdin);
	//freopen("1.out","w",stdout);
	#endif
}
void end(){
	cerr<<endl;
	cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
	cerr<<fixed<<setprecision(3)<<(double)abs(&MB2-&MB1)/1024.0/1024.0<<"MB"<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	start();
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int t;cin>>c>>t;
	while(t--) solve();


	end();
}

