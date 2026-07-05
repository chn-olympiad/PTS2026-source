#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstdlib>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=300030;
string s,t,res;
ll c,T,n,k;
ll ans=1e5;
void check(int len){
	string x="";int sum=0;
	bool ok=0;
	for(int i=0;i<len;i++){
		x="";
		for(int j=i;j<len;j++){
			x.push_back(t[j]);
			if(x==s){
				ok=1;
			}
			//cout<<x<<'*'<<s<<endl;
			if(x<s){
				sum++;
			}
		}
	}
	if(!ok){return;}
	if(sum==k){
		//cout<<sum<<endl;
		if(ans>len){
			ans=len;
			res=t;
		}
	}
}
void dfs(int x){
	//cout<<x<<' '<<st<<' '<<t<<endl;
	if(x>15){
		return;
	}
	if(x>=n-1){
		check(x);
	}
	t[x]='1';dfs(x+1);
	t[x]='0';dfs(x+1);
}
ll dp[4026],lst[4026],pr[4026];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	for(int i=0;i<=20;i++){
		t.push_back('0');
	}
	if(c<=3){
	while(T--){
		cin>>n>>k;//cout<<k;
		cin>>s;ans=1e5;
		dfs(0);
		if(ans==100000){
			cout<<"Impossible"<<endl;
		}
		else{
			for(int i=0;i<ans;i++){
				cout<<res[i];
			}
			cout<<endl;
		}
	}
	return 0;
	}
	if(c>=4&&c<=6){
		while(T--){
			cin>>n>>k;cin>>s;
			memset(dp,0x3f,sizeof(dp));
			int mx=0;
			for(int i=n;;i++){
				ll ss=n*(n-1)/2+(i-n-1)*(n-1);
				if(ss>k){
					//cout<<'*'<<i<<endl;
					mx=i-1;break;
				}
				else{
					dp[ss]=min(dp[ss],ll(i));
					lst[ss]=0;pr[ss]=i;
				}
			}
			for(int i=1;i<=mx;i++){
				ll ss=0;
				if(i<n){ss=i*(i+1)/2;}
				else{ss=n*(n-1)/2+(i-n-1)*(n-1);}
				for(int j=0;j+ss<=k;j++){
					if(dp[j]<1e9){
						if(dp[j+ss]>dp[j]+i+1){
							lst[j+ss]=j;pr[j+ss]=i;
						}
						dp[j+ss]=min(dp[j+ss],dp[j]+i+1);
					}
				}
			}
			/*for(int j=0;j<=k;j++){
				if(dp[j]){cout<<j<<' ';}
			}cout<<endl;*/
			if(dp[k]<1e9){
				int x=k;
				string tot="";
				while(x){
					for(int i=1;i<=pr[x];i++){
						tot.push_back('0');
					}
					if(lst[x]){tot.push_back('1');}
					x=lst[x];
				}//reverse(tot.begin(),tot.end());
				cout<<tot<<endl;//cout<<"ok"<<endl;check(dp[k]);
			}
			else{
				cout<<"Impossible"<<endl;
			}
		}
		return 0;
	}
	return 0;
}
