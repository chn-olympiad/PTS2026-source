#include <bits/stdc++.h>
using namespace std;

void work1(){
	int n,k;
	cin>>n>>k;
	string s;
	cin>>s;
	bool f=0;
	for(int len=n;len<=15;len++){
		if (f) break;
		for(int i=0;i<(1<<len);i++){
			if (f) break;
			string t="";
			int cnt=0;
			for(int j=0;j<len;j++) if ((1<<j)&i) t+='1'; else t+='0';
			for(int l=0;l<len;l++){
				for(int r=l;r<len;r++){
					string rt=t.substr(l,r-l+1);
					if (rt<s) cnt++;
				}
			}
			bool rf=0;
			for(int j=0;j<=len-n;j++){
				string bt=t.substr(j,n);
				if (bt==s) rf=1;
			}
			if(cnt==k&&rf){
				f=1;
				cout<<t<<endl;
				break;
			}
		}
	}
	if (f==0) cout<<"Impossible"<<endl;
}
int val[2005],wt[2005];
int dp[2005];
vector<int>p[2005];
void work2(){
	int n,k;
	string s;
	cin>>n>>k;
	cin>>s;
	int rn=0;
	for(int i=1;;i++){
		int cnt=0;
		for(int l=1;l<=i;l++){
			for(int r=l;r<=i;r++){
				if (r-l+1<n) cnt++;
			}
		} 
		val[i]=i+1;
		wt[i]=cnt;
//		cout<<i<<" "<<val[i]<<" "<<wt[i]<<endl;
		if (cnt>k){
			rn=i-1;
			break;
		}
	}
	dp[0]=0;
	for(int i=1;i<=k;i++) dp[i]=1e9,p[i].clear();
	for(int i=rn;i>=n;i--){
		for(int j=k;j>=wt[i];j--){
			if(dp[j]>dp[j-wt[i]]+val[i]){
				dp[j]=dp[j-wt[i]]+val[i];
				p[j]=p[j-wt[i]];
				p[j].push_back(i);
			}
		}
	}
	for(int i=0;i<=k;i++) if (p[i].size()==0) dp[i]=1e9;
	for(int i=n-1;i>=1;i--){
		for(int j=k;j>=wt[i];j--){
			if(dp[j]>dp[j-wt[i]]+val[i]){
				dp[j]=dp[j-wt[i]]+val[i];
				p[j]=p[j-wt[i]];
				p[j].push_back(i);
			}
		}
	}
	if (p[k].size()!=0){
		for(int i=0;i<p[k].size();i++){
			if (i!=0) cout<<"1";
			for(int j=0;j<p[k][i];j++) cout<<"0";
		}
		cout<<endl;
	}
	else cout<<"Impossible"<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	if((c>=1&&c<=3)||c==0) while(t--) work1();
	else if (c>=4&&c<=6) while(t--) work2();
	return 0;
}
