//xiangaoxinsanchu xiaozizhuo SN-0047
#include<bits/stdc++.h>
#define N 2005
#define mod 998244353
#define ll long long
#define inf 0x3f3f3f3f
using namespace std;
namespace xzz{
	bool st;
	int c,T,n,k;
	string s;
	namespace bff1{
		bool check(int len,int t){
			int cnt=0,flag=0;
			for(int l=1;l<=len;l++){
				for(int r=l;r<=len;r++){
					int x=((t>>r-1)&1),y=s[r-l+1]-'0';
					if(x>y)	break;
					if(x<y){
						cnt+=(len-r+1);
						if(cnt>k)	return 0;
						break;
					}
					if(r-l+1==n){flag=1;break;}
					cnt++;
					if(cnt>k)	return 0;
				}
			}
			return cnt==k&&flag;
		}
		void main(){
			bool flag=0;
			for(int i=n;i<=15;i++){
				for(int j=0;j<(1<<i);j++){
					if(check(i,j)){
						for(int k=0;k<i;k++)	cout<<((j>>k)&1);
						cout<<'\n',flag=1;
						break;
					}
				}
				if(flag)	break;
			}
			if(!flag)	cout<<"Impossible\n";
		}
	}
	namespace bff2{
		int dp[N][2];
		array<int,3> p[N][2];
		void main(){
			dp[0][1]=inf;
			for(int i=1;i<=k;i++){
				dp[i][0]=dp[i][1]=inf;
				for(int j=1;;j++){
					int x;
					if(j<n)	x=(j+1)*j/2;
					else	x=(j+1)*(n-1)-n*(n-1)/2;
					if(x>i)	break;
					for(int k=0;k<2;k++){
						if(dp[i][k|(j>=n)]>dp[i-x][k]+j+1){
							dp[i][k|(j>=n)]=dp[i-x][k]+j+1;
							p[i][k|(j>=n)]={j,i-x,k};
						}
					}
				}
			}
			if(dp[k][1]==inf)	cout<<"Impossible\n";
			else{
				int nowk=k,nowf=1;
				while(1){
					int t=p[nowk][nowf][0];
					for(int i=1;i<=t;i++)	cout<<0;
					int nxtk=p[nowk][nowf][1],nxtf=p[nowk][nowf][2];
					nowk=nxtk,nowf=nxtf;
					if(nowk==0)	break;
					cout<<1;
				}
				cout<<'\n';
			}
		}
	}
	namespace bff3{
		void main(){
			int m=1;
			while(m*(m+1)/2<=k)	m++;
			if(m<n){
				cout<<"Impossible\n";
				return;
			}
			int t=m*(m+1)/2-k;
			for(int i=1;i<=m;i++){
				if(m-t-n+2<=i&&i<=m-t+1)	cout<<1;
				else	cout<<0;
			}
			cout<<'\n';
		}
	}
	bool ed;
	void IO(){ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);}
	void main(){
		freopen("string.in","r",stdin);
		freopen("string.out","w",stdout);
		IO(),cerr<<(&st-&ed)/1048576.0<<'\n';
		cin>>c>>T;
		while(T--){
			cin>>n>>k>>s,s=" "+s;
			if(n==1&&s[1]=='0'){cout<<"Impossible\n";continue;}
			if(c<=3)	bff1::main();
			else if(c<=6)	bff2::main();
			else if(c<=9)	bff3::main();
		}
	}
}
signed main(){xzz::main();return 0;}
