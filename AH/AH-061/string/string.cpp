#include<bits/stdc++.h>
using namespace std;
char s[1005];
char t[1005];
int w[1005];
int c[1005];
struct node{
	int lst,ans,tmp;
}dp[3005];
bool f;
int n,k;
bool check(int len){
	bool match=0;
	for(int i=1;i+n-1<=len;i++){
		bool ff=1;
		for(int j=1;j<=n;j++){
			if(t[i+j-1]!=s[j]){
				ff=0;
				break;
			}
		}
		if(ff){
			match=1;
			break;
		}
	}
	if(!match)return false;
	string S="";
	for(int i=1;i<=n;i++){
		S+=s[i];
	}
	int cnt=0;
	for(int i=1;i<=len;i++){
		string str="";
		for(int j=i;j<=len;j++){
			str+=t[j];
			if(str<S)cnt++;
		}
	}
	return cnt==k;
}
void dfs(int step,int len){
	if(f==1)return;
	if(step==len+1){
		if(check(len)){
			f=1;
			for(int j=1;j<=len;j++)cout<<t[j];
			cout<<"\n";
		}
		return;
	}
	t[step]='0';
	dfs(step+1,len);
	t[step]='1';
	dfs(step+1,len);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++)cin>>s[i];
		if(1<=C&&C<=3){
			f=0;
			for(int i=n;i<=15;i++){
				dfs(1,i);
				if(f){
					break;
				}
			}
			if(!f)cout<<"Impossible\n";
		}
		else if(4<=C&&C<=6){
			k-=(2+n)*(n-1)/2;
			if(k<0)cout<<"Impossible\n";
			else{
				memset(dp,-1,sizeof(dp));
				for(int i=1;i<=n-1;i++){
					c[i]=(1+i)*i/2;
					w[i]=i+1;
				}
				dp[0].ans=-1;
				dp[0].lst=-1;
				dp[0].tmp=0;
				for(int i=1;i<=n;i++){
					for(int j=c[i];j<=k;j++){
						if(dp[j-c[i]].tmp==-1)continue;
						if(dp[j-c[i]].tmp+w[i]<dp[j].tmp||dp[j].tmp==-1){
							dp[j].tmp=dp[j-c[i]].tmp+w[i];
							dp[j].lst=j-c[i];
							dp[j].ans=i;
						}
					}
				}
				int minn=INT_MAX,ans;
				for(int i=0;i<=k;i++){
					if(dp[i].tmp==-1||(k-i)%(n-1)!=0)continue;
					if(minn>dp[i].tmp+(k-i)/(n-1)){
						minn=dp[i].tmp+(k-i)/(n-1);
						ans=i;
					}
				}
				for(int i=1;i<=n;i++)cout<<'0';
				for(int i=1;i<=(k-ans)/(n-1);i++)cout<<'0';
				while(ans>0){
					cout<<'1';
					for(int i=1;i<=dp[ans].ans;i++)cout<<'0';
					ans=dp[ans].lst;
				}
				cout<<"\n";
			}
		}
		else if(7<=C&&C<=9){
			
		}
	}
	return 0;
}
