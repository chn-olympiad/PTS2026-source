#include<bits/stdc++.h>
using namespace std;
int C,T,n,k;
string s;
void sp1(){
	int cnt=0;
	for(int l=0;l<n;l++)
		for(int r=0;r<n;r++){
			if(s.substr(l,r-l+1)<s)cnt++;
		}
	if(cnt==k)cout<<s<<endl;
	else cout<<"Impossible\n";
}
int dp[2005],lst[2005];
void sp2(){
	if(n==1||k<(n-1)*(n+2)/2){
		cout<<"Impossible\n";
		return;
	}
	k-=(n-1)*(n+2)/2;
	memset(dp,0x3f,sizeof(dp));
	dp[0]=0;
	for(int i=1;i<n;i++){
		int w=i*(i+1)/2;
		for(int j=w;j<=2000;j++){
			if(dp[j-w]+i+1<dp[j]){
				dp[j]=dp[j-w]+i+1;
				lst[j]=i;
			}
		}
	}
	int siz=0,mns=0,mnk=k,mnv=dp[k];
	while(k>=n-1){
		k-=n-1;
		siz++;
		if(siz+dp[k]<mnv){
			mns=siz;
			mnk=k;
			mnv=siz+dp[k];
		}
	}
	cout<<s;
	for(int i=0;i<mns;i++)cout<<'0';
	int now=mnk;
	while(now){
		cout<<'1';
		for(int i=0;i<lst[now];i++)cout<<'0';
		now-=lst[now]*(lst[now]+1)/2; 
	}
	cout<<endl;
}
void run(){
	cin>>n>>k>>s;
	if(C==1||C==2||C==3){
		sp1();
		return;
	}
	if(C==4||C==5||C==6){
		sp2();
		return;
	}
	puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--)run();
	return 0;
}
