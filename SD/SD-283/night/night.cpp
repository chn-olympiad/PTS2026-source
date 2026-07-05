#include<iostream>
typedef long long ll;
ll read();
const int N=250;
bool bj[N];
int a[N],b[N];
int l,r;
using namespace std;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	c=read(),T=read();
	while(T--)
	{
		int n,m;
		cin>>n>>m;
		int xor1=0,xor2=0;
		for(int i=1;i<=n;i++)
		{
			bj[i]=0;
		}
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			xor1^=a[i];
			bj[a[i]]=1;
		}
		int cnt=0;
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			if(bj[b[i]])cnt++;
			xor2^=b[i];
		}
//		if(c>=5&&c<=6)
//		{
//			ll lst=0;
//			if(xor1!=xor2)
//			{
//				cout<<"No\n";
//				continue;
//			}
//			cout<<"Yes\n";
//			int p=0;
//			for(int i=1;i<=n-m;i++)
//			{
//				cout<<p+1<<' ';
//				p^=1;
//			}cout<<'\n';
//			continue;
//		}
		int ll,rr;
		if(xor1!=xor2||m>n||m-cnt>n-m){
			cout<<"No\n";	
		}
		else
		{
			cout<<"Yes\n";
			ll=a[1],rr=a[n];
			for(int i=1;i<=n-m;i++)
			{
				if(!bj[i])cout<<2<<' ';
				else cout<<1<<' ';
			}cout<<'\n';
		} 
	}
	return 0;
}
ll read(){
	ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}

