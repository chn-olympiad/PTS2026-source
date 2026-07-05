#include<bits/stdc++.h>
using namespace std;
int n,k,len;
char str[250];
char ans[10000];
char stay[10000];
bool check(int l,int r)
{
	int pt=strstr(ans+l,str)-ans;
	if(pt<l||pt+len-1>r)return false;

	int num=0;
	for(int i=l;i<=r;i++)
	{
		for(int j=i;j<=r;j++)
		{
			strncpy(stay,ans+i,j-i+1);
			stay[j+1]='\0';
			if(strcmp(stay,str)<0)
			num++;
			if(num>k)return false;
		}
	}
	if(num==k)return true;
	else return false;
}
bool bao(int k,int lim,int zhi)
{
	if(k==lim)
	{
		if(check(0,lim-1)){
			printf("%s\n",ans);
			return true;
		};
		return false;
	}
	ans[k]=zhi+'0';

	if(bao(k+1,lim,0))return true;
	if(bao(k+1,lim,1))return true;
	return false;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);


	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		ans[16]=0;
		scanf("%d%d",&n,&k);
		scanf("%s",str);
		len=strlen(str);
		bool chu=true;
		for(int i=len;i<=15;i++)
		{
			ans[i]='\0';
			if(bao(0,i,0)||bao(0,i,1))
			{
				chu=false;
				break;
			}
		}
		if(chu)printf("Impossible\n");
	}

	return 0;
}