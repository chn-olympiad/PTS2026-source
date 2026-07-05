#include<bits/stdc++.h>
using namespace std;
const int maxn=2e2+5,maxk=3e3+5;
int n,k;
string x;
int len,pd;
bool a[maxn],ans[maxn];
void dfs(int xf){
	if(pd){return;}
	if(xf>len){
		bool www=0;
		for(int i=1;i<=len;i++){
			for(int j=1;j<=n;j++){
				if(x[j]-'0'!=a[i+j-1]){break;}
				www|=(j==n);
			}
			if(www){break;}
		}
		if(www==0){return;}
		int sumk=0;
		for(int i=1;i<=len;i++){
			for(int j=i;j<=len;j++){
				if(j-i+1<=n){
					if(x[j-i+1]-'0'==a[j]){
						if(j-i+1==n){break;}
						sumk++;
					}
					else if(x[j-i+1]-'0'<a[j]){break;}
					else{
						sumk+=len-j+1;
						break;
					}
				}
				else{break;}
			}
		}
		if(sumk==k){
			pd=1;
			for(int i=1;i<=len;i++){ans[i]=a[i];}
		}
		return;
	}
	a[xf]=0;
	dfs(xf+1);
	a[xf]=1;
	dfs(xf+1);
}
void d1(){
	pd=0;
	for(len=n;len<=15;len++){
		dfs(1);
		if(pd){
			for(int i=1;i<=len;i++){cout<<ans[i];}
			cout<<"\n";
			return;
		}
	}
	cout<<"Impossible\n";
}
int dp[maxk<<1],b[maxk<<1];
void sc(int x){
	if(x==0){return;}
	cout<<"1";
	for(int i=1;i<=b[x];i++){cout<<"0";}
	sc(x-b[x]*(b[x]+1)/2);
}
void d2(){
	k-=n*(n+1)/2;
	k++;
	if(k<0||n==1){
		cout<<"Impossible\n";
		return;
	}
	for(int i=1;i<=n;i++){cout<<x[i];}
	memset(dp,0x3f,sizeof(dp));
	dp[0]=0;
	int mini,miniw=1e9;
	for(int i=0;i<=k;i++){
		for(int j=1;j<n-1;j++){
			int l=j*(j+1)/2;
			if(dp[i]+j+1<dp[i+l]){
				dp[i+l]=dp[i]+j+1;
				b[i+l]=j;
			}
		}
	}
	for(int i=0;i<=k;i++){
		if((k-i)%(n-1)==0){
			if(miniw>(k-i)/(n-1)+dp[i]){
				mini=i;
				miniw=(k-i)/(n-1)+dp[i];
			}
		}
	}
	for(int i=1;i<=(k-mini)/(n-1);i++){cout<<"0";}
	sc(mini);
	cout<<"\n";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>x;
		x="#"+x;
		if(c<=3){d1();}
		else if(c>=4&&c<=6){d2();}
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
*/
