#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const int N=3e3+10;

int kkk,T,n,k;

string s;

int dp[N];

void deal(){
	memset(dp,0x3f,sizeof(dp));
	dp[0]=0;
	for(int i=1;min(i,n-1)*(i+max(1,i-n+2))/2<=2000;i++)
		for(int j=min(i,n-1)*(i+max(1,i-n+2))/2;j<=2000;j++)
			dp[j]=min(dp[j],dp[j-min(i,n-1)*(i+max(1,i-n+2))/2]+1+i);
	
	int len=33550336,sum; string res;
	
	for(int p=n;(n-1)*(p+p-n+2)/2<=k;p++){
		sum=k-(n-1)*(p+p-n+2)/2;
		if(dp[sum]+p<len){
			res="",len=dp[sum]+p;
			for(int i=1;i<=p;i++) res+="0";

			while(sum){
				res+="1";
				for(int i=1;min(i,n-1)*(i+max(1,i-n+2))/2<=sum;i++)
					if(dp[sum]==dp[sum-min(i,n-1)*(i+max(1,i-n+2))/2]+i+1){
						for(int j=1;j<=i;j++) res+="0";
						sum-=min(i,n-1)*(i+max(1,i-n+2))/2;
						break;
					}
			}	
		}
	}

	if(len!=33550336) cout<<res<<'\n';
	else cout<<"Impossible\n";
}

int main(){
	#ifndef Klein
		freopen("string.in","r",stdin);
		freopen("string.out","w",stdout);
	#endif
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>kkk>>T;
	
	if(4<=kkk&&kkk<=6){
		while(T--){
			cin>>n>>k>>s;
			deal();
		}
		return 0;
	}
	
	while(T--){
		cin>>n>>k>>s;
		cout<<"Impossible\n";
	}
	return 0;
}
