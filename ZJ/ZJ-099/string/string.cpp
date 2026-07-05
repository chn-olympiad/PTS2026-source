#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k;
int kmp[260];
bool tag=false;
char ch[260];
string s,st;
void dfs(int x,int m){
	//cout<<x<<' '<<m<<' '<<st<<'\n';
	if(tag)return;
	if(x>m){
		bool flag=false;
		for(int i=1,j=0;i<=m;i++){
			while(ch[i]!=s[j+1]&&j)j=kmp[j];
			j+=(s[j+1]==ch[i]);
			if(j==n){
				flag=true;
				break;
			}
		}
		if(!flag)return;
		//cout<<m<<'\n';
		//for(int i=1;i<=m;i++){
		//	cout<<ch[i];
		//}
		//cout<<'\n';
		int cnt=0;
		for(int l=1;l<=m;l++){
			for(int len=1;len<=n;len++){
				int r=l+len-1;
				if(ch[r]<s[len]){
					cnt+=m-r+1;
					break;
				}
				else if(ch[r]==s[len]&&len!=n){
					cnt++;
				}
				else if(ch[r]>s[len]){
					break;
				}
			}
		}
		//cout<<cnt<<'\n';
		//puts("--------------");
		if(cnt==k){
			tag=true;
			return;
		}
		return;
	}
	ch[x]='0';
	//cout<<ch[x]<<' '<<x<<' '<<m<<'\n';
	dfs(x+1,m);
	if(tag)return;
	ch[x]='1';
	//cout<<ch[x]<<' '<<x<<' '<<m<<'\n';
	dfs(x+1,m);
	if(tag)return;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T,c;
    cin>>c>>T;
    if(c==1||c==2||c==3){
		st[0]=' ';
		while(T--){
			tag=false;
			cin>>n>>k>>s;
			s=" "+s;
			//cout<<s<<'\n';
			for(int i=1;i<=n;i++){
				kmp[i]=0;
			}
			for(int i=1,j=0;i<=n;i++){
				//cout<<i<<' '<<j<<'\n';
				while(s[j+1]!=s[i]&&j){
					j=kmp[j];
					//cout<<i<<' '<<j<<'\n';
				}
				if(i!=1+j){
					j+=(s[j+1]==s[i]);
					kmp[i]=j;
				}
			}
			//for(int i=1;i<=n;i++){
			//	cout<<kmp[i]<<' ';
			//}
			//cout<<'\n';
			for(int len=n;len<=15;len++){
				dfs(1,len);
				if(tag){
					for(int i=1;i<=len;i++){
						cout<<ch[i];
					}
					puts("");
					break;
				}
			}
			if(!tag){
				puts("Impossible");
			}
		}
	}
    else if(c>=4&&c<=6){
		while(T--){
			cin>>n>>k>>s;
			if(n==1){
				puts("Impossible");
				continue;
			}
			int m=k/(n-1)+(n-2)/2;
			if(m<n){
				puts("Impossible");
				continue;
			}
			//cout<<m<<'\n';
			if((2*m-n+2)*(n-1)==2*k){
				for(int i=1;i<=m;i++){
					putchar(48);
				}
				puts("");
			}
			else{
				int x=k-(2*m-n+2)*(n-1)/2;
				//cout<<x<<'\n';
				vector<int>ans;
				while(x){
					ans.push_back(++m);
					int X=(sqrt(1+8.0*x)-1)/2;
					if(!X)break;
					m+=X;
					x-=(X+1)*X/2;
				}
				if(x)puts("Impossible");
				else{
					for(int i=1,j=0;i<=m;i++){
						if(i==ans[j]){
							j++;
							putchar(49);
						}
						else putchar(48);
					}
					puts("");
				}
				continue;
			}
		}
	}
	else{
		while(T--){
			cin>>n>>k>>s;
			puts("Impossible");
		}
	}
    return 0;
}
