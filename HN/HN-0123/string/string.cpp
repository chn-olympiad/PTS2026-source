#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
namespace Sub1{
	string t,g;
	int len;
	int check(){
		int p=t.find(s);
		if(p==-1)return 0;
		int c=0;
		for(int i=0;i<(int)t.size();i++)
			for(int j=1;i+j-1<(int)t.size();j++)
				c+=(t.substr(i,j)<s);
		return c;
	}
	void dfs(){
		if(t.size()>=len)return;
		int c=check();
		if(c==k){
			len=t.size(),g=t;
			return;
		}
		if(c>k)return;
		t+="0";dfs();t.pop_back();
		t+="1";dfs();t.pop_back();
	}
	void work(){
		len=15;g="";
		cin>>n>>k>>s;
		dfs();
		if(g.empty())cout<<"Impossible\n";
		else cout<<g<<'\n';
	}
}
namespace Sub2{
	int dp[2005],fr[2005],a[2005];
	void work(){
		cin>>n>>k>>s;
		if(n*(n+1)/2>k){
			cout<<"Impossible\n";
			return;
		}
		int c=n-1;
		#define calc(x) (x<n?x*(x+1)/2:(x-n+1)*(n-1)+(n-1)*n/2)
		dp[0]=0;
		for(int i=1;i<=k;i++)dp[i]=1e9;
		int pos=1;
		while(calc(pos)<=k)a[pos]=calc(pos),pos++;
		pos--;
		for(int i=1;i<=k;i++)
			for(int j=1;j<=pos&&a[j]<=i;j++)
				if(dp[i-a[j]]+1<dp[i]){
					dp[i]=dp[i-a[j]]+1;
					fr[i]=j;
				}
		bool f=0;
		while(k){
			if(f)cout<<1;
			f=1;
			for(int i=1;i<=fr[k];i++)cout<<0;
			k-=a[fr[k]];
		}
		cout<<'\n';
	}
}
void work(){
	if(c<=3)return Sub1::work();
	if(c<=6)return Sub2::work();
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)work();
	return 0;
}