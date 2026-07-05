#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define bug cout<<"---\n";
const int mod=998244353,MAX=2.5e7;
int T,c,n;
struct node{
	int v,nxt;
}e[201000];
int tot,head[101000];
void add(int x,int y){
	e[++tot]={y,head[x]};
	head[x]=tot;
}
int val[5050][5050];
int qpow(int x,int y){
	
	int sum=1;
	while(y){
		if(y&1) sum=sum*x%mod;
		x=x*x%mod;
		y>>=1;
	}
//	printf("%d %d %d---\n",x,y,sum);
	return sum;
}
int inv[MAX+1010];
int ans[5050],sz[5050],mdep[5050];
int dp[5050],pre[5050];
void dfs(int x,int baba){
	sz[x]=mdep[x]=1;
	int som=0,flag=0; //Sum Of Maxdep
	for(int i=head[x];i;i=e[i].nxt){
		int y=e[i].v;
		if(y==baba) continue;
		flag=1;
		dfs(y,x);
		sz[x]+=sz[y];
		mdep[x]=max(mdep[x],mdep[y]+1);
		som=som+mdep[y];
	}
	if(flag==0){
		val[x][1]=1;
		return ;
	}
	for(int i=head[x];i;i=e[i].nxt){
		int y=e[i].v;
		if(y==baba) continue;
		for(int j=0;j<=som;j++) dp[j]=pre[j]=0;
		pre[0]=1;
		int nwsum=0;
		for(int j=head[x];j;j=e[j].nxt){
			int z=e[j].v;
			if(z==y||z==baba) continue;
			nwsum+=mdep[z];
			for(int jj=nwsum;jj>=0;jj--){
				for(int xx=1;xx<=mdep[z];xx++){
					if(jj<xx) break;
					dp[jj]=(dp[jj]+pre[jj-xx]*val[z][xx]%mod)%mod;
				}
				pre[jj]=dp[jj];
				dp[jj]=0;
			}
		}
		for(int jj=som;jj>=1;jj--){
//			printf("%d %d %d %d ---\n",x,y,jj,dp[jj]);
			for(int xx=1;xx<=mdep[y];xx++){
				if(jj<xx) break;
//				if(x==2&&y==5) cout<<ans[y]<<"---?????\n";
				ans[y]=(ans[y]+xx*inv[jj]%mod*pre[jj-xx]%mod*val[y][xx]%mod)%mod;
//				if(x==2&&y==5&&jj==2&&xx==1) printf("%d %d %d %lld %d -----\n",ans[y],xx,dp[jj-xx],inv[jj],val[y][xx]);
			}
		}
	}
	for(int i=head[x];i;i=e[i].nxt){
		int y=e[i].v;
		if(y==baba) continue;
		for(int j=1;j<=mdep[x];j++){
			val[x][j]=(val[x][j]+val[y][j-1]*ans[y]%mod)%mod; 
//			if(x==2&&j==2) cout<<val[x][j]<<" "<<y<<" "<<val[y][j-1]<<" "<<ans[y]<<"-?\n";
		}
	}
}
int rans;
void gtans(int x,int baba,int nw){
	nw%=mod;
	rans+=nw;
	rans%=mod;
	for(int i=head[x];i;i=e[i].nxt){
		int y=e[i].v;
		if(y==baba) continue;
		gtans(y,x,nw*ans[y]%mod+(nw+1)*(1+mod-ans[y])%mod);
	}
}
signed main(){
//	ios::sync_with_stdio(0);cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	system("fc recollector2.ans recollector.out");return 0;
	inv[0]=0;
	for(int i=1;i<=5000;i++) inv[i]=qpow(i,mod-2);
//	for(int i=1;i<=5000;i++) cout<<inv[i]<<"---\n";
//	cout<<inv[3]<<"?\n";
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		rans=0;
//		for(int i=2;i<=n;i++){
//			rans=(rans+(1-ans[i]+mod)*sz[i]%mod+mod)%mod;
//			for(int fz=1;fz<=1000;fz++){
//				for(int fm=1;fm<=1000;fm++){
//					if(__gcd(fz,fm)!=1) continue;
//					if(inv[fz]*ans[i]%mod*fm%mod!=1) continue;
//					cout<<i<<":"<<fz<<"/"<<fm<<" \n";
//					break;
//				}
//			}
//			cout<<i<<":"<<ans[i]<<" \n";
//		}cout<<rans<<"\n";
//		
//		for(int i=1;i<=n;i++){
//			for(int j=1;j<=mdep[i];j++) cout<<val[i][j]<<" ";
//			cout<<i<<" "<<mdep[i]<<"---\n";
//		}
//		break;
		gtans(1,0,0);cout<<rans<<"\n";
		for(int i=1;i<=n;i++){
			for(int j=1;j<=mdep[i];j++) val[i][j]=0;
			ans[i]=sz[i]=mdep[i]=head[i]=0;
		}tot=0;
		
//		break;
	}
//	int miao=(17*inv[72]%mod*3%mod*inv[4]%mod+17*inv[144]%mod*2%mod*inv[3]%mod+31*inv[96]%mod*6%mod*inv[7]%mod+31*inv[96]%mod*7%mod*inv[8]%mod)%mod;
//	cout<<"\n---\n"<<;
//	cout<<"\n---\n"<<173*inv[30]%mod;
	
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
3 6
3 7
4 8
*/
