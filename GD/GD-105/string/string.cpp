#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,T,n,k,num[4003],f[4003],fr[4003],len;
int a[20];
bool ok=0;
string s,t;
void dfs(int u){
	if(ok)return ;
	if(u==len+1){
		bool pp=0;
		int cnt=0;
//		for(int i=1;i<=len;i++)cout<<a[i];
//		cout<<"a\n";
		for(int i=1;i<=len;i++){
			for(int j=i;j<=len;j++){
				t="";
				for(int k=i;k<=j;k++){
					if(a[k])t+='1';
					else t+='0';
				}
//				cout<<t<<"t\n";
				if(t==s)pp=1;
				if(t<s)cnt++;
			}
		}
//		cout<<pp<<" "<<cnt<<"\n";
		if(pp&&cnt==k){
			ok=1;
			for(int i=1;i<=len;i++)cout<<a[i];
			cout<<"\n";
		}
		return ;
	}
	a[u]=0;
	dfs(u+1);
	a[u]=1;
	dfs(u+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(c<=3){
			ok=0;
			for(len=n;len<=15;len++){
				dfs(1);
				if(ok)break;
			}
			if(!ok)cout<<"Impossible\n";
		} 
		else if(c>=4&&c<=6){
			if(n==1&&k==0){
				cout<<"0\n";
				continue;
			}
			if(k<n*(n+1)/2-1||n==1){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=k;i++)f[i]=0x7ffffff,fr[i]=0;
			for(int i=1;i<n;i++)num[i]=num[i-1]+i,f[num[i]]=i,fr[num[i]]=i;
			int up=3000;
			for(int i=n;i<=3000;i++){
				num[i]=num[i-1]+n-1;
				if(num[i]>3000){
					up=i-1;
					break;
				}
				f[num[i]]=i,fr[num[i]]=i;
			}
			for(int i=1;i<=k;i++){
				for(int j=1;num[j]<=i&&j<=up;j++){
					if(f[i-num[j]]+j+1<f[i])f[i]=f[i-num[j]]+j+1,fr[i]=j;
				}
			}
			while(k>0){
				for(int i=1;i<=fr[k];i++)cout<<0;
				k-=num[fr[k]];
				if(k>0)cout<<1;
			}
			cout<<"\n";
		}
		else if(c>=7&&c<=9){
			
		}
	}
	return 0;
}
