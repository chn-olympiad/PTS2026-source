#include<bits/stdc++.h>
#define FILE "string"
using namespace std;
string s,t;
int n,k;
void solve1(){
	for(int N=1<<n,l=n;N<=32768;N<<=1,l++){
		for(int i=0;i<N;i++){
			t.clear();
			for(int j=0;j<l;j++){
				if(i>>j&1){
					t+='1';
				} else{
					t+='0';
				}
			}
			if(t.find(s)==string::npos)	continue;
			int cntt=0;
			for(int j=0;j<l;j++){
				for(int m=j;m<l;m++){
					if(string(t.begin()+j,t.begin()+m+1)<s){
						++cntt;
					}
				}
			}
			if(cntt==k){
				cout << t << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}
long long _f0(int n,int m){
	return (m<=n?m*(m+1ll)/2-(m==n):(2*m-n+2ll)*(n-1)/2);
}
int dp[5001],nxt[5001];
void solve2(){
	dp[0]=0,nxt[0]=-1;
	for(int i=1;i<k;i++){
		dp[i]=2147483647;
		nxt[i]=-1;
		for(int j=1;j<=i;j++){
			auto tmp=_f0(n,j);
			if(tmp>i)	break;
			if(dp[i]>=dp[i-tmp]+j+1){
				nxt[i]=j;
				dp[i]=dp[i-tmp]+j+1;
			}
		}
	}
	nxt[k]=-1;
	dp[k]=2147483647;
	for(int i=n;;i++){
		auto tmp=_f0(n,i);
		if(tmp>k)	break;
		if(dp[k]>dp[k-tmp]+i+1){
			nxt[k]=i;
			dp[k]=dp[k-tmp]+i+1;
		}
	}
	if(nxt[k]==-1){
		cout << "Impossible\n";
	} else{
		t.clear();
		while(k>0){
			auto tmp=_f0(n,nxt[k]);
			t+=string(nxt[k],'0')+'1';
			k-=tmp;
		}
		if(t.size() && t.back()=='1'){
			t.pop_back();
		}
		cout << t << '\n';
	}
}
int main(){
	freopen(FILE".in","r",stdin);
	freopen(FILE".out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--){
		cin >> n >> k >> s;
		t.clear();
		if(c<=3){
			solve1();
			continue;
		} else if(c<=6){
			solve2();
			continue;
		}
	}
	return 0;
}

