#include<bits/stdc++.h>
#define int long long
using namespace std;

const int maxn=3055;
int _,T,n,k;
char s[maxn];
namespace s1{
	char a[20];
	void main(){
		for(int x=n;x<=15;x++){
			for(int S=0;S<1<<x;S++){
				memset(a,0,sizeof(a));
				for(int i=1;i<=x;i++) a[i]=(S>>(i-1)&1)+'0';
				bool flg=0;
				for(int i=1;i<=x-n+1;i++){
					bool ok=1;
					for(int j=1;j<=n;j++){
						if(a[i+j-1]!=s[j]){
							ok=0;
							break;
						}
					}
					if(ok){
						flg=1;
						break;
					}
				}
				if(!flg) continue;
				string st=s+1;
				int res=0;
				for(int i=1;i<=x;i++){
					string ss;
					for(int j=i;j<=x;j++){
						ss+=a[j];
						if(ss<st) ++res;
					}
				}
				if(res==k){
					cout<<(a+1)<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace s2{
	int sum[maxn],dp[maxn][maxn][2];
	char st[maxn];
	struct node{
		int x,y,o;
	}pre[maxn][maxn][2];
	inline void chk(int x,int y,int z,int i,int j,int o,int v){
		if(y>k) return;
		if(dp[i][j][o]+v<dp[x][y][z]){
			dp[x][y][z]=dp[i][j][o]+v;
			pre[x][y][z]={i,j,o};
		}
	}
	void main(){
		for(int i=1;i<=2000;i++){
			sum[i]=sum[i-1]+min(i,n-1);
		}
		memset(dp,0x3f,sizeof(dp));
		dp[0][0][0]=0;
		for(int i=0;i<=2000;i++){
			for(int j=0;j<=k;j++){
				for(int o:{0,1}){
//					if(i==1528&&j==1&&o==0){
//						cerr<<"";
//					}
					if(dp[i][j][o]>1e8) continue;
					int x=i,y=j+sum[i],z=o|(i>=n);
					if(i) chk(x,y,z,i,j,o,i+1);
					chk(i+1,j,o,i,j,o,0);
				}
			}
		}
		if(dp[2000][k][1]>1e8){
			cout<<"Impossible\n";
			return;
		}
		int x=2000,y=k,z=1,tp=0;
		while(x){
			int xx=pre[x][y][z].x;
			int yy=pre[x][y][z].y;
			int zz=pre[x][y][z].o;
			if(xx==x){
				for(int i=1;i<=x;i++) st[++tp]='0';
				st[++tp]='1';
			}
//			if(z==1&&zz==0){
//				cerr<<"F:"<<x<<' '<<y<<' '<<z<<' '<<xx<<' '<<yy<<' '<<zz<<'\n';
//			}
			x=xx,y=yy,z=zz;
		}
		st[tp]=0;
		cout<<(st+1)<<'\n';
//		cout<<dp[2000][k][1]-1<<'\n';
//		if(dp[2000][k][1]<1e8){
//			int x=2000,y=
//		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>_>>T;
	while(T--){
		cin>>n>>k>>(s+1);
		if(_<=3) s1::main();
		else s2::main();
	}
	return 0;
}
