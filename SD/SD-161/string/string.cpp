#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,flag,tim;
string s,st,ans,tmp;
bool minn(string x,string y,int sizx,int sizy)
{
	for(int i=1;i<=min(sizx,sizy);i++)
	{
		if(x[i]<y[i])
		{
			return true;
		}
		else if(x[i]>y[i])
		{
			return false;
		}
	}
	return sizx<sizy;
}
bool check(int siz)
{
	if(siz<n)
	{
		return false;
	}
	int check_s=0,sid=0;
	for(int i=1;i<=siz-n+1;i++)
	{
		sid=0;
		for(int j=1;j<=n;j++)
		{
			if(s[j]==st[i+j-1])
			{
				sid++;
			}
			else
			{
				break;
			}
		}
		if(sid>=n)
		{
			check_s=1;
			break;
		}
	}
	if(check_s==0)
	{
		return false;
	}
	check_s=0;
	for(int i=1;i<=siz;i++)
	{
		tmp="+";
		for(int j=1;i+j-1<=siz;j++)
		{
			tmp=tmp+st[i+j-1];
			if(minn(tmp,s,j,n))
			{
				check_s++;
			}
			else
			{
				break;
			}
		}
	}
	if(check_s==k)
	{
		return true;
	}
	return false;
}
void dfs(int x,int siz)
{
	if(x>siz)
	{
	//	cout<<st<<'\n';
		if(check(siz))
		{
			ans=st;
			flag=1;
		}
		return ;
	}
	st[x]='1';
	dfs(x+1,siz);
	st[x]='0';
	dfs(x+1,siz);
	return ;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(true)
	{
		while(t--)
		{
			cin>>n>>k;
			cin>>s;
			s="+"+s;
			st="+"; 
			for(int i=1;i<=15;i++)
			{
				st=st+"0"; 
			}
			for(int i=n;i<=15;i++)
			{
				dfs(1,i);
				if(flag==1)
				{
					for(int j=1;j<=i;j++)
					{
						cout<<ans[j];
					}
					cout<<'\n';
					break;
				}
			}
			if(flag!=1)
			{
				cout<<"Impossible"<<'\n';
			}
			flag=0;
			s="",st="",ans="",tmp="";
		}
	}
	/* 
	else if(4<=c&&c<=6)
	{
		while(t--)
		{
			cin>>n>>k;
			cin>>s;
			int siz=0,anssiz=0x3f3f3f3f;
			for(int i=0;i<=n-1;i++)
			{
				k=k-i*(i+1)/2;
				tim=1;
				while((k-tim*n*(n-1)/2)%(n-1)!=0&&(k-tim*n*(n-1)/2)>=0)
				{
					tim++;
				}
				if(k-tim*n*(n-1)/2>=0)
				{
					siz=i+tim*(n-1)+tim+(k-tim*n*(n-1)/2)/(n-1);
					if(anssiz>siz)
					{
						ans="";
						for(int d=1;d<=tim;d++)
						{
							for(int j=1;j<=n-1;j++)
							{
								ans+="0";
							}
							if(i==1)
							{
								for(int j=1;j<=(k-tim*n*(n-1)/2)/(n-1);j++)
								{
									ans+="0"; 
								}
							}
							if(d<tim||i>0)
							{
								ans+="1";
							}
						}
						for(int d=1;d<=i;d++)
						{
							ans+="0";
						}
						anssiz=siz;
					} 
				}
			}
			if(anssiz>=0x3f3f3f3f)
			{
				cout<<"Impossible"<<'\n';
			}
			else
			{
				cout<<ans<<'\n';
			} 
			ans="";
		}
	}*/
	return 0;
}
