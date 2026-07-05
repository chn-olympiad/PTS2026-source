#include<bits/stdc++.h>
using namespace std;
const int N=3e3+5;
long long c,t,cnt,n,k,lst[N],dp[N],w[N],d[N];
string s;
void dfs(int x){
	if(lst[x]){
		dfs(lst[x]);
		cout<<"1";
	}
	for(int i=1;i<=w[x];i++) cout<<"0";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(n==1&&s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		if(c<=3){
			int ta=0;
			for(int m=n;m<=15;m++){
				for(int i=0;i<(1<<m);i++){
					int fl=0;
					for(int j=0;j<m-n+1;j++){
						int cnt=0;
						for(int l=0;l<n;l++){
							if(((i>>(j+l))&1)==s[l]-'0') cnt++;
						}
						if(cnt==n){
							fl=1;
							break;
						}
					}
					if(!fl){
						continue;
					}
					int sum=0;
					for(int l=0;l<m;l++){
						fl=0;
						for(int r=l;r<m;r++){
							if(r-l+1>n&&fl==0) break;
							else if(r-l+1==n&&fl==0){
								if(n>1) break;
								else if(n==1){
									if(((i>>r)&1)<s[r-l]-'0') fl=1;
									else break;
								}
							}
							if(((i>>r)&1)>s[r-l]-'0'&&fl==0) break;
							else if(((i>>r)&1)<s[r-l]-'0') fl=1;
							sum++;
						}
					}
					if(sum==k){
						for(int j=0;j<m;j++){
							cout<<((i>>j)&1);
						}
						cout<<"\n";
						ta=1;
						break;
					}
				}
				if(ta) break;
			}
			if(ta) continue;
			else{
				cout<<"Impossible\n";
			}
		}
		else if(c>=4&&c<=6){
			cnt=n*(n-1)/2+n-1;
			if(k<cnt){
				cout<<"Impossible\n";
				continue;
			}
			if(cnt==k){
				for(int i=1;i<=n;i++) cout<<"0";
				cout<<"\n";
				continue;
			}
			for(int i=1;i<n;i++){
				d[i]=i*(i-1)/2+i;
			}
			for(int i=n;;i++){
				d[i]=d[i-1]+n-1;
				cnt=i;
				if(d[i]>=k) break;
			}
			if(d[cnt]>k) cnt--;
			else if(d[cnt]==k){
				for(int i=1;i<=cnt;i++){
					cout<<"0";
				}
				cout<<"\n";
				continue;
			}
			for(int i=1;i<=k;i++){
				dp[i]=1e18;
			}
			for(int i=1;i<=k;i++){
				for(int j=1;j<=cnt;j++){
					if(i>d[j]){
						if(dp[i]>dp[i-d[j]]+j+1){
							dp[i]=dp[i-d[j]]+j+1;
							lst[i]=i-d[j];
							w[i]=j;
						}
					}
					else if(i==d[j]){
						if(dp[i]>j){
							dp[i]=j;
							lst[i]=0;
							w[i]=j;
						}
					}
				}
			}
			if(dp[k]==1e18){
				cout<<"Impossible\n";
			}
			else{
				dfs(k);
				cout<<"\n";
			}
			continue;
		}
		cout<<"Impossible\n";
	}
	return 0;
}

