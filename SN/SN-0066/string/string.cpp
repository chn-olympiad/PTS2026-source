//T1 1.5h 斩获 28pts，如果是正常省选选手现在已经慌了
//我既不正常，也不省选选手，负负得正导致挺慌的（？） 
//空间 2G，gxyz 你看看人家。 
//45pts，吃饱饱 ^p^ 
#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace kong{bool st;}
namespace zhu{
int Rhowsen,T,n,k;
char s[200200];
namespace A{
void solve(){
	int out=0;
	for(int m=n;m<=15;m++){//长度 
		for(int t=0;t<(1<<m);t++){
			int in=0;
			for(int i=1;i+n-1<=m;i++){
				int fl=1;
				for(int j=i;j<=i+n-1;j++){
					if(((t>>(j-1))&1)!=s[j-i+1]-'0'){
						fl=0;
						break;
					}
				}
				in|=fl;
			}
			if(!in) continue;
			int sum=0;
			for(int i=1;i<=m;i++){
				int fl=0;
				for(int j=i;j<=m;j++){
					if(!fl){
						if(((t>>(j-1))&1)<s[j-i+1]-'0'){
							fl=1;
						}
						else if(j-i+1>=n||((t>>(j-1))&1)>s[j-i+1]-'0'){
							break;
						}
					}
					sum++;
				}
			}
			if(sum==k){
				for(int i=1;i<=m;i++){
					cout<<((t>>(i-1))&1);
				}
				cout<<'\n';
				out=1;
				break;
			}
		}
		if(out) break;
	}
	if(!out){
		cout<<"Impossible\n";
	}
}
}
namespace B{
struct Rs{
	int i,j,fl;
};
Rs dp[4040][2020][2];
int f(int x){
	if(x<n) return (1+x)*x/2;
	return (x-n+2+x)*(n-1)/2;
}
void out(int i,int j,int fl,int F){
	if(!i) return;
//	assert(dp[i][j][fl-1].j==j-f(i-dp[i][j][fl-1].i-1));
	out(dp[i][j][fl-1].i,dp[i][j][fl-1].j,dp[i][j][fl-1].fl,1);
	for(int t=1;t<=i-dp[i][j][fl-1].i-1;t++) cout<<0;
	if(F) cout<<1;
}
void solve(){
	if(k<(n*(n-1)/2)-1){
		cout<<"Impossible\n";
		return;
	}
	dp[0][0][0]={1,1,1};
	for(int i=1;;i++){
//		if(i<=3)cout<<"Turn "<<i<<'\n';
		for(int j=1;j<=k;j++){
			dp[i][j][0]=dp[i][j][1]={0,0,0};
			for(int l=1;f(l)<=j&&l+1<=i;l++){
				if(f(l)>j) break;
//				if(i==342&&j==2000) 
				if(dp[i-l-1][j-f(l)][0].fl) dp[i][j][l>=n]={i-l-1,j-f(i-(i-l-1)-1),1};
				if(dp[i-l-1][j-f(l)][1].fl) dp[i][j][1]   ={i-l-1,j-f(i-(i-l-1)-1),2};
			}
//			if(i<=3&&j<=10)cout<<j<<" "<<dp[i][j][0].fl<<" "<<dp[i][j][1].fl<<"\n";
		}
		if(dp[i][k][1].fl){
//			exit(0);
			out(i,k,2,0);
			cout<<'\n';
			return;
		}
	}
}
}
namespace C{
struct Rs{
	int i,j,fl;
};
Rs dp[110][3030];
int vis[220];
void out(int i,int j){
	if(!i) return;
//	cout<<i<<" "<<j<<"\n";
	out(dp[i][j].i,dp[i][j].j);
	for(int t=i;t<=i+n-1;t++){
		vis[t]=1;
	}
}
void solve(){
	int len=0;
	while((1+len)*len/2<k)   len++;
	int ned=(len+1)*len/2-k;
	for(int i=0;i<=90;i++){
		vis[i]=0;
		for(int j=0;j<=ned;j++){
			dp[i][j]={0,0,0};
		}
	}
	dp[0][0]={0,0,1};
//	cout<<len<<" "<<ned<<'\n';
	for(int i=1;i<=len-n+1;i++){
		int val=(len-i+1)-(n-1);
		dp[i][val]={0,0,1};
		for(int j=0;j+val<=ned;j++){
			if(dp[i-1][j].fl) dp[i][j+val]={i-1,j,1};
			for(int l=1;l<=i-n;l++){
//				cout<<"我看看 "<<l<<' '<<j<<'\n';
				if(dp[l][j].fl) dp[i][j+val]={l,j,1};
			}
		}
//		cout<<i<<" "<<val<<'\n';
//		for(int j=1;j<=ned;j++){
//			cout<<dp[i][j].fl;
//		}
//		cout<<'\n';
		if(dp[i][ned].fl){
			out(i,ned);
			for(int j=1;j<=len;j++){
				cout<<vis[j];
			}
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
}
string main(){
	/*cin>>(s+1);
	n=7;
	int cnt=0,sum=0;
	for(int i=1;i<=strlen(s+1);i++){
		if(s[i]=='0') cnt++;
		else{
			sum+=f(cnt);
			cnt=0;
		}
	}
	cout<<sum+f(cnt)<<'\n';
	exit(0);*/
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>Rhowsen>>T;
	while(T--){
		cin>>n>>k>>(s+1);
		if(Rhowsen<=3){
			A::solve();
		}
		else if(Rhowsen<=6){
			B::solve();
		}
		else if(Rhowsen<=9){
			C::solve();
		}
	}
	return "老年选手大战 3 题场";
}
}
namespace kong{bool ed;double MB(){return (&st-&ed)/1048576.0;}}
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(0);
	cerr<<zhu::main()<<'\n'<<kong::MB();
	return 0;
}
/*
8 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111

000000000000000000000000000000000000000000000000000000000111101
000000000000000000000000000000000000000000001000000000000000000
*/
