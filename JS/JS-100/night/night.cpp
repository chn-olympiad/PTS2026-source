#include<bits/stdc++.h>
using namespace std;
int _c,T,n,m,a[251],c[1001],b[251],choice[251],sumxora[251],sumxorb[251];
bool checkBaoLi()
{
	int bgc=n+1,edc=2*n;
	for(int i=1;i<=n;i++)
	{
		c[i+n]=a[i];
	}
	for(int i=1;i<=n-m;i++)
	{
		if(choice[i]==1)
		{
			edc++;
			c[edc]=c[bgc]^c[bgc+1];
			bgc+=2;
		}
		else
		{
			bgc--;
			c[bgc]=c[edc]^c[edc-1];
			edc-=2;
		}
	}
	for(int i=bgc;i<=edc;i++)
	{
		if(c[i]!=b[i-bgc+1])
		{
			return false;
		}
	}
	return true;
}
void baoLi()
{
	int k=n-m;
	if(k==0)
	{
		if(checkBaoLi())
		{
			cout<<"Yes\n";
		}
		else
		{
			cout<<"No\n";
		}
		return;
	}
	for(int i=0;i<(1<<k);i++)
	{
		for(int j=0;j<k;j++)
		{
			if(i>>j&1)
			{
				choice[j+1]=1;
			}
			else
			{
				choice[j+1]=2;
			}
		}
		if(checkBaoLi())
		{
			cout<<"Yes\n";
			for(int i=1;i<=k;i++)
			{
				cout<<choice[i]<<' ';
			}
			cout<<endl;
			return;
		}
	}
	cout<<"No\n";
	return;
}
int chooseBigger(int lenLeft,int lenRight)
{
	int bigger;
	if(lenLeft>lenRight)
	{
		bigger=1;
	}
	else if(lenLeft<lenRight)
	{
		bigger=2;
	}
	else
	{
		bigger=-1;
	}
	return bigger;
}
bool check(int l,int r)
{
	int suma=sumxora[r]^sumxora[l-1];
	if(suma!=b[1]&&suma!=b[2])
	{
		return false;
	}
	int lenLeft=l,lenRight=n-r+1;
	if(lenLeft<2&&lenRight<2)
	{
		return false;
	}
	int pos=0;
	if(abs(lenLeft-lenRight)%3!=0)
	{
		return false;
	}
	while(lenLeft!=lenRight)
	{
		int bigger=chooseBigger(lenLeft,lenRight);
		choice[++pos]=bigger;
		if(bigger==1)
		{
			lenLeft-=2;
			lenRight++;
		}
		else
		{
			lenRight-=2;
			lenLeft++;
		}
	}
	for(int i=pos+1;i<=lenLeft;pos+=2)
	{
		choice[i]=1;
		choice[i+1]=2;
	}
	return true;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	sumxora[0]=sumxorb[0]=0;
	cin>>_c>>T;
	for(int _=1;_<=T;_++)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			sumxora[i]=sumxora[i-1]^a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			sumxorb[i]=sumxorb[i-1]^b[i];
		}
		if(sumxora[n]!=sumxorb[m])
		{
			cout<<"No\n";
			continue;
		}
		if(m==1)
		{
			if(sumxora[n]==b[1])
			{
				cout<<"Yes\n";
			}
			else
			{
				cout<<"No\n";
			}
			continue;
		}
		else if(n<=16)
		{
			baoLi();
		}
		else if(m==2)
		{
			bool flag=0;
			for(int l=1;l<=n;l++)
			{
				for(int r=l;r<=n;r++)
				{
					if(check(l,r))
					{
						cout<<"Yes\n";
						for(int i=1;i<=n-m;i++)
						{
							cout<<choice[i];
						}
						flag=1;
						break;
					}
				}
				if(flag)
				{
					break;
				}
			}
			if(!flag)
			{
				cout<<"No\n";
			}
		}
		else
		{
			cout<<"No\n";
		}
	}
	return 0;
}
