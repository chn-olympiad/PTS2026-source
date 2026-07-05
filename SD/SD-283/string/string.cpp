#include<iostream>
typedef long long ll;
ll read();
using namespace std;
string s;
string ans;
ll x,y;
ll fac[3005];
bool f=0;
int n,k,len;
string ss;
void dfs(int c)
{
	if(f==1)return ;
	int res=0;
	if(c>0)
	{
//		cout<<'#';
//		for(int i=0;i<c;i++)
//		{
//			cout<<ss[i];
//		}cout<<'\n';
		bool flag=0;
		for(int i=0;i<c;i++)
		{
			string t;
			for(int j=i;j<c;j++)
			{
				t+=ss[j];
				if(t==s)flag=1;
				//cout<<t<<'\n';
				///cout<<t<<' '<<s<<' '<<(int)(t<s)<<'\n'; 
				if(t<s)res++;
			}
		}
		//cout<<res<<'\n';
		if(res==k&&flag)
		{
			for(int i=0;i<c;i++)
			{
				ans[i]=ss[i];
			}
			len=c;
			f=1;
		}
		if(c==15)return ;
	}
	ss[c]='0';
	dfs(c+1);
	ss[c]='1';
	dfs(c+1);
	
	
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),T=read();
	for(int i=1;i<=3000;i++)
	{
		fac[i]=fac[i-1]+i;
	}
	while(T--)
	{
		n=read(),k=read();
		cin>>s;
		bool flag1=1,flag2=1;
		for(int i=0;i<n;i++)
		{
			if(s[i]!='0')flag1=0;
			if(s[i]!='1')flag2=0;
		}
		if(c<=3){
			
			f=0;
			dfs(0);
			if(!f){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;i<len;i++)
			{
				cout<<ans[i];
			}cout<<'\n';
		}
		if(c>=4&&c<=6){
			if(k<fac[n]){
				cout<<"Impossible\n";
				continue;
			}
			ans=s;
			k-=fac[n];
			for(int i=100;i>=1;i--)
			{
				while(k>=fac[i])
				{
					k-=fac[i];
					ans+='1';
					for(int j=1;j<=i;j++)
					{
						ans+='0';
					}
				} 
			}
			cout<<ans<<'\n';
		}
		if(c>=7&&c<=9){
			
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

