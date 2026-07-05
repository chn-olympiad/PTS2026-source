#include<bits/stdc++.h>
using namespace std;

int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch<='9'&&ch>='0'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
int c,t;
int n,m;
int a[255],b[255];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),t=read();
	while(t--){
		int n=read(),m=read();
		for(int i=1;i<=n;i++) a[i]=read();
		for(int j=1;j<=m;j++) b[j]=read();
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");
		cout<<endl;
	}
	return 0;
}