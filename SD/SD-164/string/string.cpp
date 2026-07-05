#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;
#define debug(x) cerr<<"#"<<__LINE__<<": "<<#x<<" = "<<(x)<<"\n"

int n,k;
string str,tmp;
void Solve1(){
	cin>>n>>k;
	cin>>str;
	for(int i=n;i<=15;i++){
		for(int t=0;t<(1<<i);t++){
			tmp="";
			for(int j=1;j<=i;j++){
				if(t&(1<<j-1))tmp.push_back('1');
				else tmp.push_back('0');
			}
			if(tmp.find(str)==string::npos)continue;
			int cnt=0;
			for(int j=0;j<tmp.size();j++)for(int l=1;j+l-1<tmp.size();l++){
				if(tmp.substr(j,l)<str)cnt++;
			}
			if(cnt==k){
				cout<<tmp<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}

int dp[2010];
int prv[2010];
int calc(int x){
	if(x<n)return x*(x+1)/2;
	return n*(n-1)/2+(x-n+1)*(n-1);
}
void Solve2(){
	memset(dp,0x3f,sizeof(dp));
	cin>>n>>k;
	cin>>str;
	if(k<calc(n)){
		cout<<"Impossible\n";
		return;
	}
	dp[0]=0;
	for(int i=1;i<=k;i++){
		for(int j=1;i-calc(j)>=0;j++){
//			dp[i]=min(dp[i],dp[i-calc(j)]+j+1);
			if(dp[i]>dp[i-calc(j)]+j+1){
				dp[i]=dp[i-calc(j)]+j+1;
				prv[i]=j;
			}
		}
	}
	str="";
	for(int i=k;i>0;){
		for(int j=1;j<=prv[i];j++)str+='0';
		i=i-calc(prv[i]);
		if(i==0)break;
		str+='1';
	}
	reverse(str.begin(),str.end());
	cout<<str<<'\n';
}

int caseid;
int T;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>caseid>>T;
	if(4<=caseid&&caseid<=6)while(T--)Solve2();
	else while(T--)Solve1();
	return 0;
}
