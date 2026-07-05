#include<bits/stdc++.h>
using namespace std;
const int N=2005;
int c,T,n,k;
string s;
int S[N];
int dp[10000][2005],lst[10000][2005];
int v[100005];
int work(int x){
	if(x<n){
		return x*(x+1)/2;
	}
	return (n-1)*n/2+(x-n+1)*(n-1);
}
int oo=1e9;
bool check(int l,int st){
	for(int i=0;i<l;i++){
		S[l-i]=((st&(1<<i))>>i);
	}
	/*for(int i=1;i<=l;i++){
		cout<<S[i];
	}
	cout<<endl;*/
	int op=0,cnt=0;
	for(int i=1;i<=l;i++){
		int fl=1;
		for(int j=i;j<=l;j++){
			if(fl==0){
				cnt++;
				//cout<<i<<' '<<j<<' '<<fl<<endl;
			}
			if(fl==1){
				if(j-i+1>n){
					fl=2;
					break;
				}
				if(S[j]==s[j-i]-'0'){
					fl=1;
					if(j-i+1==n){
						op=1;
					}else{
						cnt++;
					}
				}
				//cout<<"BBB "<<i<<' '<<j<<' '<<S[j]<<' '<<s[j-i]<<endl;
				if(S[j]<s[j-i]-'0'){
					fl=0;
					cnt++;
					//cout<<i<<' '<<j<<' '<<S[j]<<' '<<s[j-i]<<endl;
				}
				if(S[j]>s[j-i]-'0'){
					fl=2;
					break;
				}
			}
		}
	}
	//cout<<cnt<<endl;
	if(cnt==k&&op){
		return 1;
	}
	return 0;
}
void Ot(int st,int l){
	for(int i=0;i<l;i++){
		S[l-i]=((st&(1<<i))>>i);
	}
	for(int i=1;i<=l;i++){
		cout<<S[i];
	}
	cout<<'\n';
}
void Ott(int i,int j){
	if(i==0){
		return ;
	}
	if(lst[i][j]&&v[i]){
		cout<<1;
		for(int l=1;l<=i;l++){
			cout<<0;
		}
		Ott(i,j-v[i]);
	}else{
		Ott(i-1,j);
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(c<=3){
			int ans=1e9;
			int ot;
			//cout<<"AAA "<<check(4,5)<<endl;
			//return 0;
			for(int len=1;len<=15;len++){
				for(int sta=0;sta<(1<<len);sta++){
					if(check(len,sta)){
						ans=len;
						ot=sta;
						break;
					}
				}
				if(ans<1e9){
					break;
				}
			}
			if(ans>15){
				cout<<"Impossible\n";
			}else{
				//cout<<"\nCCC "<<ans<<endl;
				Ot(ot,ans);
			}
			continue;
		}
		if(4<=c&&c<=6){
			int mxv=0;
			for(int i=1;work(i)<=k;i++){
				v[i]=work(i);
				mxv=i;
				//cout<<i<<' '<<v[i]<<endl;
			}
			dp[0][0]=0;
			for(int i=0;i<=k;i++){
				dp[0][i]=oo;
			}
			//cout<<mxv<<endl;
			//cout<<v[1]+v[4]+v[334]<<endl;
			for(int i=1;i<=mxv;i++){
				dp[i][0]=0;
				for(int j=1;j<=k;j++){
					dp[i][j]=oo;
					if(j>=v[i]){
						dp[i][j]=min(dp[i][j],dp[i][j-v[i]]+i+1);
						lst[i][j]=1;
					}
					//if(i==1&&j==1){
					//	cout<<v[i]<<' '<<dp[i][j-v[i]]<<endl;
					//}
					if(dp[i-1][j]<dp[i][j]){
					dp[i][j]=min(dp[i][j],dp[i-1][j]);
						lst[i][j]=0;
					}
				}
			}
			//cout<<dp[1][1]<<endl;
			int ans=oo,Lst;
			for(int i=n;i<=mxv&&v[i]<=k;i++){
				if(dp[i][k-v[i]]+i+1<ans){
					ans=min(ans,dp[i][k-v[i]]+i+1);
					Lst=i;
				}
			}
			if(ans==oo){
				cout<<"Impossible\n";
			}else{
				for(int i=1;i<=Lst;i++){
					cout<<0;
				}
				Ott(Lst,k-v[Lst]);
				cout<<'\n';
			}
		}
	}
	return 0;
}
