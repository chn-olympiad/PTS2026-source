#include<bits/stdc++.h>
using namespace std;
string s;
char t[25];
int cnt,fl;
int n,k;
void dfs(int p,int ml)
{
	if(p>ml)
	{
		int cnt=0;
		for(int i=1;i<=ml;i++)
		{
			string y="";
			for(int j=i;j<=ml;j++)
			{
				y+=t[j];
				if(y<s)	
					cnt++;
			}
		}
		if(cnt==k) 
		{
			string h=""; 
			for(int i=1;i<=ml;i++)
				h+=t[i];
			if(h.find(s)!=-1)
				fl=1;
			return ;
		}	
		return ;
	}
	t[p]='0';
	dfs(p+1,ml);
	if(fl)
		return ;
	t[p]='1';
	dfs(p+1,ml); 
	if(fl)
		return ;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0); 
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		int e;
		cin>>n>>k;
		cin>>s;
		for(int l=1;l<=15;l++)
		{
			fl=0;
			for(int i=1;i<=l;i++)
				t[i]=0;
			dfs(1,l);
			if(fl)
			{
				e=l;
				break;
			}
		}
		if(fl)
		{
			for(int i=1;i<=e;i++)
				cout<<t[i];
			cout<<"\n"; 
		}
		else
			cout<<"Impossible\n";
	}
	return 0;
 } 

