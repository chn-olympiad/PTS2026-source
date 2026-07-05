#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,e;
string s,sh="";
//long long a[25]={1,2,4,8,16,32,64,128,256,512,1024,2048};
bool bj(int i,int k,string h)
{
	for(int j=0;j<min((int)s.size(),k-i+1);j++)
	{
		if(s[j]>h[i+j])return true;
		if(s[j]<h[i+j])return false;
	}
	if(s.size()>k-i+1)return true;
	return false;
}
void dfs(string h)
{
	if(h.size()>sh.size() && sh!="")return;
	long long ans=0,anss,l;
	for(int i=0;i<=(int)h.size();i++)
	{
		for(int k=i;k<h.size();k++)
		{
			if(bj(i,k,h))ans++;
		}
		
	}
//	cout<<h.size()<<"www"<<ans<<" "<<h<<endl;
	if(ans>k)return;
	if(ans==k)
	{
		if(sh=="" || (int)sh.size()>(int)h.size())sh=h;
		return;
	}
	dfs('0'+h);
	dfs(h+'0');
	dfs('1'+h);
	dfs(h+'1');
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
//		else cout<<"Unknow"<<endl;
		if((n+2)*(n-1)/2>k)
		{
			cout<<"Impossible"<<endl;
			continue;
		}
		if(s!="0")dfs(s);
		if(sh=="")sh="Impossible";
		cout<<sh<<endl;
//		cout<<er(s)<<endl;
		sh="";
	}
	return 0;
}
