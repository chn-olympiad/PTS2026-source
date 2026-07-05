#include<bits/stdc++.h>
#define LL long long
using namespace std;
inline LL read(){
	LL x=0;
	bool t=0;
	char ch=getchar();
	while(ch<'0'||ch>'9')t|=(ch=='-'),ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return t?-x:x;
}
//duoce qingkong!!!
const int N=205;
int cs,T;
int n,m;
string s;
int a[N],b[N];
bool check(int t){
	for(int i=0;i+n<=t;i++){
		bool flg=1;
		for(int j=0;j<n;j++){
			if(a[j]!=b[i+j]){
				flg=0;
				break;
			}
		}
		if(flg)return 1;
	}
	return 0;
}
int f(int t){
	int cnt=0;
	for(int j=0;j<t;j++){
		for(int k=0;k+j<t;k++){
			if(a[k]>b[j+k]){
				cnt+=(t-j);
				break;
			}
			if(a[k]<b[j+k]){
				cnt+=k;
				break;
			}
			if(k==n-1){
				cnt+=n-1;
				break;
			}
			if(k+j==t-1){
				cnt+=k+1;
			}
		}
		//cout<<"cnt: "<<cnt<<endl;
	}
	return cnt;
}
void solveA(){
/*
		int i=14;
		for(int j=0;j<6;j++){
			b[j]=((i>>j)&1);
			cout<<b[j];
		}
		cout<<endl;
		cout<<check(6)<<'\n';
		cout<<f(6)<<endl;
		*/	
	int l=0;	
	for(int t=n;t<=15;t++){
		for(int i=0;i<(1<<t);i++){
			for(int j=0;j<t;j++){
				b[j]=((i>>j)&1);
			}
			if(!check(t))continue;
			if(t==2){
				//	cout<<f(t)<<endl;
			}
			if(f(t)==m){
				l=t;
				break;
			}
		}
		if(l)break;
	}
	if(l){
		for(int j=0;j<l;j++){
			putchar('0'+b[j]);
		}
		putchar('\n');
	}else {
		cout<<"Impossible\n";
	}	
}
int dp[2005],pre[2005];
string ans;
int calc(int i){
	int p;
	if(i<n)p=i*(i+1)/2;
	else p=(n-1)*(2*i+2-n)/2;
	return p;
}
void print(int x){
	//cout<<"x: "<<x<<endl;
	for(int i=1;i<=pre[x];i++)putchar('0');
	if(x!=calc(pre[x]))putchar('1');
	else{
		return ;
	} 
	print(x-calc(pre[x]));
}
void solveB(){
	if(n==1){
		cout<<"Impossible\n";
		return ;
	}
	dp[0]=0;
	int mx=0;
	for(int j=1;j<=m;j++)dp[j]=1e7;
	for(int i=2000;i>=1;i--){
		int p=calc(i);
		if(p>m)continue;
		for(int j=1;j<=m;j++){
			if(j>=p){
				int res=dp[j-p]+i+1;
				if(res<dp[j]){
					dp[j]=res;
					pre[j]=i;
					mx=max(mx,i);
				}
			}
		}
	}
	if(mx<n){
		cout<<"Impossible\n";
		return ;
	}
	//cout<<"dp: "<<dp[m]<<'\n';
	print(m);
	putchar('\n');
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cs=read();
	T=read();
	while(T--){
		n=read();
		m=read();
		cin>>s;
		for(int i=0;i<n;i++){
			a[i]=s[i]-'0';
		}
		if(cs<=3){
			solveA();
		}else {
			solveB();
		}
	}
	return 0;
}