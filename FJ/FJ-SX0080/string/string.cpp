#include <iostream>
#include <vector>
#include <string>
#include <cstring>
using namespace std;
using ll=long long;
const ll N=210,mod=998244353;
int calc(string s,string t){
	int ans=0;
	for(int l=0;l<s.length();++l){
		for(int r=l;r<s.length();++r){
			string str;
			for(int i=l;i<=r;++i)str.push_back(s[i]);
			if(str<t)++ans;
		}
	}
	return ans;
}
int n,k;
string s;
void work(){
	cin>>n>>k>>s;
	for(int i=s.length();i<=15;++i){
		for(int j=0;j<1<<i;++j){
			string str;
			for(int k=0;k<i;++k)str.push_back(((j>>k)&1)+'0');
			if(str.find(s)!=string::npos&&calc(str,s)==k){
				cout<<str<<"\n";
				return;
			}
		}
	}
	puts("Impossible");
}
int a[N],dp[N*N];
std::vector<int> S[N*N];
void work1(){
	cin>>n>>k>>s;
	if(k<(n-1)*(n+2)/2){
	puts("Impossible");
	return;
	}
	k-=(n-1)*(n+2)/2;
	while(k>=n-1){
		k-=n-1;
		s.push_back('0');
	}
	for(int i=1;i<=n-1;++i)a[i]=i*(i+1)/2;
	int ans=0x3f3f3f3f,tmp;
	vector<int> Ans;
	for(int t=0;t<n&&a[t]<n;++t,k+=n-1){
		memset(dp,0x3f3f3f3f,sizeof dp);
		for(int i=1;i<=k;++i)S[i].clear();
		dp[0]=0;
		for(int i=1;i<=k;++i){
			for(int j=i;j<=k;++j){
				for(int x=1;x<=n-1&&a[x]<=j;++x){
					if(dp[j-a[x]]+x+1<dp[j]){
						S[j]=S[j-a[x]];
						S[j].push_back(x);
						dp[j]=dp[j-a[x]]+x+1;
					}
				}
			}
		}
		if(dp[k]-t<ans){
			Ans=S[k];
			tmp=t;
			ans=dp[k]-t;
		}
	}
	for(int i=1;i<=tmp&&!s.empty();++i)s.pop_back();
	for(int i:Ans){
		s.push_back('1');
		for(int j=1;j<=i;++j)s.push_back('0');
	}
	puts(s.c_str());
	// for(int i=n;(i+1))
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	for(cin>>c>>t;t;--t){
		if(c<=3)work();
		else work1();
	}
}