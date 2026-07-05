#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,a[20],b[20],p[20],ans;
bool f;
string s;
void dfs(int x){
	if(x>=ans)return;
	int t=0,f=0;
	for(int i=1;i<=x;i++){
		for(int j=1;j<=n&&i+j-1<=x;j++){
			if(a[j]<b[i+j-1])break;
			if(a[j]>b[i+j-1]){
				t+=x-i-j+2;
				break;
			}
			if(j==n)f=1;
			else t++;
		}
	}
	if(t==k&&f){
		ans=x;
		for(int i=1;i<=x;i++)p[i]=b[i];
		return;
	}
	if(x+1>=ans)return;
	b[x+1]=0;
	dfs(x+1);
	if(x+1>=ans)return;
	b[x+1]=1;
	dfs(x+1);
}
int gt(int x){
	return x*(x+1)/2;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c<4){
			for(int i=1;i<=n;i++)a[i]=s[i-1]-'0';
			ans=16;
			dfs(0);
			if(ans>15)cout<<"Impossible\n";
			else{
				for(int i=1;i<=ans;i++)cout<<p[i];
				cout<<'\n';
			}
			continue;
		}
		if(c<7){
			if(n==1){
				if(!k)cout<<"0\n";
				else cout<<"Impossible\n";
				continue;
			}
			if(k<gt(n)-1)cout<<"Impossible\n";
			else{
				string nw="",ans="";
				for(int i=0;i<n;i++)nw+='0';
				for(k-=gt(n)-1;k>=0;k-=n-1,nw+='0'){
					string t=nw;
					int tk=k;
					for(int i=n-1;i;i--){
						while(tk>=gt(i)){
							t+='1',tk-=gt(i);
							for(int j=0;j<i;j++)t+='0';
						}
					}
					if(ans==""||t.length()<ans.length())ans=t;
				}
				cout<<ans<<'\n';
			}
			continue;
		}
	}
}