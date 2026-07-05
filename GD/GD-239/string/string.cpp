#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=2005;
int p[N],dp[N][2],n,k,type,T;
char s[N],w[N];
void write(int k,int t){
	if(!k)return;
	for(int j=1;p[j]<=k;++j)
		for(int l=0;l<1;++l){
			if((l&&!t)||(!l&&t&&j<n))continue;
			if(dp[k][t]==dp[k-p[j]][l]+j){
				write(k-p[j],l);
				if(k-p[j]>0)putchar('1');
				for(int l=1;l<=j;++l)putchar('0');
				return;
			}
		}
}
void solveB(){
	for(int i=1;i<N;++i)
		p[i]=p[i-1]+min(n-1,i);
	dp[0][0]=0,dp[0][1]=1e9;
	for(int i=1;i<=k;++i){
		dp[i][0]=dp[i][1]=1e9;
		for(int j=1;p[j]<=i;++j){
			dp[i][0]=min(dp[i][0],dp[i-p[j]][0]+j);
			dp[i][1]=min(dp[i][1],dp[i-p[j]][1]+j);
		}
		for(int j=n;p[j]<=i;++j)
			dp[i][1]=min(dp[i][1],dp[i-p[j]][0]+j);
	}
	if(dp[k][1]>=1e8){
		puts("Impossible");
		return;
	}
	write(k,1);
	puts("");
}
bool check(int st,int len){
	for(int i=0;i<len;++i)
		if((st>>i)&1)w[i]='1';
		else w[i]='0';
	string T="";
	for(int i=1;i<=n;++i)
		T+=s[i];
	vector<string>res;
	for(int i=0;i<len;++i){
		string S="";
		for(int j=i;j<len;++j)
			S+=w[j],res.push_back(S);
	}
	bool flag(0);int tot(0);
	for(auto v : res)
		tot+=(v<T),flag|=(v==T);
	return flag&&tot==k;
}
void solve(){
	scanf("%d%d%s",&n,&k,s+1);bool flag(0);
	for(int i=1;i<=n;++i)
		if(s[i]=='1')flag=1;
	if(n==1&&s[1]=='0'){
		puts("Impossible");
		return;
	}
	if(k<n-1){
		puts("Impossible");
		return;
	}
	if(!flag){
		solveB();
		return;
	}
	for(int len=n;len<=15;++len)
		for(int s=0;s<(1<<len);++s){
			if(check(s,len)){
				for(int i=0;i<len;++i)
					printf("%c",w[i]);
				puts("");
				return;
			}
		}
	puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&type,&T);
	while(T--)
		solve();
	return 0;
}

