#include <bits/stdc++.h>
using namespace std;
const int MAXN=200+5,INF=1e9;
int ID,T,n,m,ans,cnt,len;
string s;
char q[MAXN];
void dfs(int u){
	if(u==len+1){
		int flag=0; 
		for(int i=1;i+n-1<=len;i++){
			for(int j=i;j<=i+n;j++){
				if(j==i+n)flag=1;
				else if(q[j]!=s[j-i+1])break;
			}
			if(flag)break;
		}
		if(!flag)return;
		int cnt2=0;
		for(int i=1;i<=len;i++){
			for(int j=i;j<=len;j++){
				if(q[j]>s[j-i+1])break;
				else if(q[j]<s[j-i+1]){
					cnt2+=len-j+1;
					break;
				}else if(j-i+1<n)cnt2++;
				else break;
			}
		}
		if(cnt2==m){
			ans=len;
			for(int i=1;i<=len;i++)cout<<q[i];
			cout<<'\n';
		}
		return;
	}
	q[u]='0';
	dfs(u+1);
	if(ans<INF)return;
	q[u]='1';
	dfs(u+1); 
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>ID>>T;
	while(T--){
		cnt=0;
		ans=INF;
		cin>>n>>m>>s;
		s=' '+s;
		for(int i=1;i<=n;i++){
			for(int j=1;i+j-1<=n;j++){
				if(s[i+j-1]>s[j])break;
				else if(s[i+j-1]<s[j]){
					cnt+=n-(i+j-1)+1;
					break;
				}else cnt++;
			}
		}
		cnt--;
		if(cnt>m){
			cout<<"Impossible\n";
			continue;
		}
		if(cnt==m){
			for(int i=1;i<=n;i++)cout<<s[i];
			cout<<'\n';
			continue;
		}
		for(int i=n+1;i<=15;i++){
			len=i;
			dfs(1);
			if(ans<INF)break;
		}
		if(ans==INF)cout<<"Impossible\n";
	}
	return 0;
}