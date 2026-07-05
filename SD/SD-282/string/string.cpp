#include<bits/stdc++.h>
#define ll long long

using namespace std;
ll read(){
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
string s;
ll c,t,n,k;

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(),t=read();
	while(t--){
		n=read(),k=read();
		cin>>s;
		if(s[0]=='0')for(int i=1;i<=n-k+2;i++)cout<<0;
		else for(int i=1;i<=n-k+2;i++)cout<<1;
		cout<<"\n";
	}


	return 0;
}

