#include "perm.h"
#include<vector>
using namespace std;
int al[100005];
int ar[100005];
int an[100005];
vector<int> ans;
void init(int c,int t)
{ 
	return;
}
std::vector<int> perm(int n)
{
	ans.clear();
	for(int i=0;i<=n;i++)
		al[i]=ar[i]=0,an[i]=-1;
	int zer=0;
	al[n-2]=query(0,n-2);
	an[n-1]=al[n-2];
	al[n-1]=ar[0]=n;
	for(zer=n-3;1;zer--)
	{
		al[zer]=query(0,zer);
		if(al[zer]==0)
			break;
	}
	zer+=1;
	an[zer]=0;
	for(int i=zer;i>=1;i--)
		ar[i]=query(i,n-1);
	an[0]=ar[1];
	int L=zer,R=zer,ll=zer,rr=zer;
	for(int q=1;q<n;q++)
	{
		if(q==an[n-1])
		{
			R=n-1;
			continue;
		}
		if(q==an[0])
		{
			L=0;
			continue;
		}
		if(ar[L]>q&&al[R]>q)
		{
			while(ll>L&&an[ll]!=-1)
				ll--;
			while(rr<R&&an[rr]!=-1)
				rr++;
			if(an[ll]==-1)
				an[ll--]=q;
			else
				an[rr++]=q;
			continue;
		}
		if(ar[L]>q)
		{
			while(al[R]==al[R-1]||al[R-1]<q)
				R++;
			an[R]=q;
			continue;
		}
		if(al[R]>q)
		{
			while(ar[L]==ar[L+1]||ar[L+1]<q)
				L--;
			an[L]=q;
			continue;
		}
	}
	for(int i=0;i<n;i++)
		ans.push_back(an[i]);
	return ans;
}
