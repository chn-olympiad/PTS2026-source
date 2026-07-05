#include<bits/stdc++.h>
using namespace std;
const int N=20005;
int c,t,n,k,pd;
string s,a[N],ans,ept;
bool check(string s1)
{
	int cnt=0;
	for(int i=0;i<s1.size();i++)
	{
		string dq=ept;
		for(int j=i;j<s1.size();j++) dq+=s1[j],a[++cnt]=dq;
	}	
	sort(a+1,a+cnt+1);
//	cout<<s1<<' '<<(a[k]!=a[k+1]&&a[k+1]==s)<<endl;
//	for(int i=1;i<=cnt;i++) cout<<a[i]<<endl;
	if(a[k]!=a[k+1]&&a[k+1]==s) return ans=s1,true;
	return false;
}
void dfs(int x,int top,string dq)
{
	if(x>top)
	{
		if(check(dq)) pd=1;
		return;
	} 
	dfs(x+1,top,dq+'0');
	if(pd) return;
	dfs(x+1,top,dq+'1');
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&k);
		cin>>s;
		if(c<=3)
		{
			pd=0;
			for(int i=s.size();i<=15;i++) 
			{
				dfs(1,i,"");
				if(pd) break;	
			}
			if(pd) cout<<ans<<endl;
			else puts("Impossible");
		}
		else if(c<=6)
		{
			int dq=s.size();
			if(dq*(dq+1)/2-1>k){puts("Impossible");continue;}
			cout<<s,k-=dq*(dq+1)/2-1;
			for(int i=1;i<=k/(dq-1)-1;i++) printf("0");
			k%=(dq-1),k+=dq-1;
			while(k)
			{
				while(dq*(dq+1)/2>k) dq--;
				k-=dq*(dq+1)/2;
				printf("1");
				for(int i=1;i<=dq;i++) printf("0");
			}
			puts("");
		} 
	}
	return 0;
}
