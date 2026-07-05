#include<bits/stdc++.h>
using namespace std;
#define int long long
#define R read()
int R{
	int flag=1;
	int re=0;
	char c;
	while (1){
		c=getchar();
		if ('-'==c or '0'<=c and c<='9')	break; 
	}
	if (c=='-')	flag=-1,c='0';
	while (1){
		re=re*10+c-'0';
		c=getchar();
		if ('-'==c or '0'<=c and c<='9')	; 
		else	return re*flag;
	}
}
int c=R,t=R;
int n,m;
int s[917813];
signed main(){
	//
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	while (t--){
		n=R,m=R;
		for (int i=1;i<=n+m;i++)	cin>>s[i];
		cout<<n-m<<"\n";
		for (int i=1;i<=n-m;i++)	cout<<"1 ";
		cout<<"\n";
	}
}
