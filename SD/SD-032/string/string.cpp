#include <bits/stdc++.h>
using namespace std;
int n,k,sum[100010],dp[100010],pre[100010];
string s;
bool check(string tmp){
	for(int i=0;i<min(tmp.size(),s.size());++i){
		if(s[i]<tmp[i]) return 0;
		if(s[i]>tmp[i]) return 1;
	}
	if(tmp.size()<s.size()) return 1;
	else return 0;
}
void solve1(){
	for(int i=n;i<=15;++i){
		for(int msk=0;msk<(1<<i);++msk){
			string t;
			for(int j=0;j<i;++j){
				if(msk&(1<<j)) t.push_back('1');
				else t.push_back('0'); 
			}
			if(t.find(s)==t.npos) continue;
			int cnt=0;
			for(int l=0;l<i;++l){
				string tmp;
				for(int r=l;r<i;++r){
					tmp.push_back(t[r]);
					if(tmp<s) cnt++;
				}
			} 
			if(cnt!=k) continue;
			cout<<t<<"\n";
			return ;
		}
	}
	cout<<"Impossible\n";
}
void solve2(){
	memset(sum,0,sizeof sum);
	for(int i=1;i<=10000;++i){
		for(int j=max(0,i-n+2);j<=i;++j)
			sum[i]+=j;
	}
	if(sum[n]>k){
		cout<<"Impossible\n";
		return ;
	}
	memset(dp,0x3f,sizeof dp);
	memset(pre,0,sizeof pre);
	dp[0]=1;
	for(int i=1;i<=2000;++i){
		for(int j=1;j<=k;++j){
			if(sum[i]<=j){
				if(dp[j]>dp[j-sum[i]]+(i+1)){
					pre[j]=i;
					dp[j]=dp[j-sum[i]]+(i+1);
				}
			}
		}
	}
	string ans="";
	while(k){
		int p=pre[k];
		for(int i=1;i<=p;++i) ans+='0';
		k-=sum[p];
		if(k==0) break;
		p=p-k;
		ans+='1';
	}
	cout<<ans<<"\n";
}
void solve3(){
	
}
int main(){
	freopen("string1.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		solve1();
	}
	if(c==1 || c==2 || c==3){
		while(T--){
			cin>>n>>k>>s;
			solve1();
		}
		return 0;
	}
	if(c==4 || c==5 || c==6){
		while(T--){
			cin>>n>>k>>s;
			solve2();
		}
		return 0;
	}
	
	return 0;
}

