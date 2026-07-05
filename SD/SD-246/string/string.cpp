#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
char s[100005],a[100005];
bool flag=0;
void dfs(int x,int f){
	if(x==f+1){
		bool flag2=0;
		int ans=0;
		for(int i=1;i<=f;i++){
			for(int j=i;j<=f;j++){
				int flag=0,flag3=1;
				for(int k=i;k<=j;k++){
					if(a[k]>s[k-i]){
						flag=-1;
						break;
					}
					if(a[k]<s[k-i]){
						flag=1;
						break;
					}
				}
				for(int k=i;k<=j;k++){
					if(a[k]!=s[k-i]){
						flag3=0;
						break;
					}
				}
				if(flag3&&j-i+1==n)flag2=1;
				if(flag==1||(flag==0&&j-i+1<n))ans++;
			}
		}
		if(ans==k&&flag2==1){
			flag=1;
			return;
		}
		return;
	}
	if(flag)return;
	a[x]='0';
	if(flag)return;
	dfs(x+1,f);
	if(flag)return;
	a[x]='1';
	if(flag)return;
	dfs(x+1,f);
	if(flag)return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		flag=0;
		cin>>n>>k>>s;
//		if(c>=4&&c<=6){
//			
//			continue;
//		}
//		if(c>=7&&c<=9){
//			
//			continue;
//		}
//		if(c>=10&&c<=12){
//			
//			continue;
//		}
		for(int i=1;i<=15;i++){
			dfs(1,i);
			if(flag){
				for(int j=1;j<=i;j++)cout<<a[j];
				cout<<'\n';
				break;
			}
		}
		if(!flag)cout<<"Impossible\n";
	}
}
/*
0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/
