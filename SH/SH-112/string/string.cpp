#include <bits/stdc++.h>
using namespace std;
const int INF=1e9+7;
int c,t,a,k,l,r,f,len,tmp[60],ans[60];
string s;
int dfs(int deep,int am)
{
//	cout<<deep<<" "<<am<<endl;
	if(f==1)
		return 0;
	if(deep>am)
	{
		int sum=0,flag=1;
		for(int i=l;i<=r;i++)
		{
			flag=1;
			for(int j=i;j<=i+a-1;j++)
			{
//				cout<<j<<" "<<j-i+16<<" "<<tmp[j]<<"&"<<tmp[j-i+16]<<endl;
				if(tmp[j]<tmp[j-i+16])
					flag=0;
				if(tmp[j]<=tmp[j-i+16])
					sum++;
				else
					break;
			}
			sum-=flag;
			if(sum>k)
				return 0;
		}
//		cout<<l<<" "<<r<<endl;
//		for(int i=l;i<=r;i++)
//			cout<<tmp[i]<<" ";
//		cout<<endl;		
//		cout<<sum<<endl;
		if(sum==k)
		{
			f=1;
			len=r-l+1;
			for(int i=l;i<=r;i++)
				ans[i-l+1]=tmp[i];
		}
		return 0;
	}
	l--;
	tmp[l]=0;
	dfs(deep+1,am);
	tmp[l]=1;
	dfs(deep+1,am);
	l++;
	r++;
	tmp[r]=0;
	dfs(deep+1,am);
	tmp[r]=1;
	dfs(deep+1,am);
	r--;
	return 0;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c==1 || c==2 || c==3)
	{
		while(t--)
		{
			scanf("%d%d",&a,&k);
			cin>>s;
//			cout<<"\\"<<s<<"\\"<<endl;
			l=16,r=a+16-1;f=0;
			for(int i=16;i<=a+16-1;i++)
			{
				tmp[i]=s[i-16]-'0';
			}
//			for(int i=l;i<=r;i++)
//				printf("%d",tmp[i]);
//			cout<<endl;
			for(int i=a+1;i<=15;i++)
			{
//				cout<<"*"<<i<<endl;
//				for(int i=l;i<=r;i++)
//					printf("%d",tmp[i]);
//				cout<<endl;
				l=16,r=a+16-1;
				dfs(a+1,i);
				if(f==1)
					break;
			}
			if(f==0)
				printf("Impossible");
			else
				for(int i=1;i<=len;i++)
					printf("%d",ans[i]);
			printf("\n");
//			cout<<endl;
		}
	}
	return 0;
}

