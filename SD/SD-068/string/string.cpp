#include<bits/stdc++.h>
using namespace std;
int c,t,cnt,num;
int n,k,len,ans;
int flag,vis;
string s,m;
char p[205];
void dfs(int x,int len){
	if(x==len+1){
		int flag;
		for(int i=1;i<=len-n+1;i++){
			flag=1;
			for(int j=i;j<=i+n-1;j++){
				if(p[j]!=s[j-i+1]){
					flag=0;
					break;
				}
			}
			if(flag){
				break;
			}
		}
		if(!flag){
			return ;
		}
		cnt=0;
		for(int i=1;i<=len;i++){
			flag=0;
			for(int j=1;i-1+j<=len&&j<=n;j++){
				if(p[i-1+j]>s[j]&&flag==0){
					continue;
				}
				if(p[i-1+j]<s[j]){
					flag=1;
				}
				if(flag==0&&j==n){
					continue;
				}
				cnt++;
			}
			if(flag){
				if(i+n-1<len){
					cnt=cnt+(len-(i+n-1));
				}
			}
		}
		if(cnt==k){
			for(int i=1;i<=len;i++){
				cout<<p[i];
			}
			vis=1;
		}
		return ;
	}
	p[x]='0';
	dfs(x+1,len);
	if(vis){
		return ;
	}
	p[x]='1';
	dfs(x+1,len);
	if(vis){
		return ;
	}
}
void solve(){
	vis=0;
	for(int i=n;i<=15;i++){
		dfs(1,i);
		if(vis){
			return ;
		}
	}
	cout<<"Impossible";
	return ;
} 
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		s=" "+s;
		if(n<=15&&c>=1&&c<=3){
			solve();
			cout<<"\n";
			continue;
		}
		cnt=0,num=0;
		for(int i=1;i<=n;i++){
			if(s[i]=='0'){
				cnt++;
			}
			else{
				if(s[i-1]=='0'){
					num++;
				} 
			}
		}
		if(cnt==n){
			cnt=n-1+n*(n-1)/2;
			if(cnt>k){
				cout<<"Impossible"<<"\n";
			} 
			else{
				k=k-cnt;
				if(k%(n-1)==0){
					for(int i=1;i<=k/(n-1);i++){
						cout<<0;
					}
					for(int i=1;i<=n;i++){
						cout<<s[i];
					}
					cout<<"\n";
				}
				else{
					for(int i=1;i<=k/(n-1);i++){
						cout<<0;
					}
					for(int i=1;i<=n;i++){
						cout<<s[i];
					}
					for(int i=1;i<=k%(n-1);i++){
						cout<<10;
					}
					cout<<"\n";
				}
			}
			continue;
		}
		cout<<"Impossible"<<"\n";
	}
	return 0;
}
