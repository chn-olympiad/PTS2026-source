#include "perm.h"
//#include<queue>
#include<bits/stdc++.h>
using namespace std;

#ifdef _IO_FILE
freopen("perm.in","r",stdin);
freopen("perm.out","w",stdout);
#endif
int C;
void init(int c, int t) {
//	freopen("perm.out","w",stdout);
 	C=c;
    return;
}

std::vector<int> perm(int n)
{
	
	std::vector<int>ans(n);
	std::priority_queue<int>q;
	int L=0,R=0;
	int l=0,r=n-1,mid;
	if(C==9||C==10) L=R=0,ans[0]=0;
	else
	{
		while(l<r)
		{
			
			mid=(l+r)/2;
			if(query(l,mid)!=0)
			{
				r=mid;
				if(l==mid)
				{
					r=l;
					break;
				}
			}
			else l=mid+1;
		}
		L=R=l;
		ans[L]=0;		
	}

	int nw=1;
	bool s=1;
	int aa=0;
	while(nw<n)
	{
		if(s==1) aa=query(L,n-1),s=0;
		int a1=aa;
//		cout<<nw<<" "<<a1<<" "<<L<<" "<<R<<endl<<endl;
		if(a1>nw)
		{
			if(C==11||C==12)
			{
				R++;
				a1=query(L,R);
				while(a1==nw)
				{
					q.push(R);
					R++;
					a1=query(L,R);
				}				
			}
			else
			{
				int l=R+1,r=n-1,mid;
				int qqq=0;
				bool s=0;
				while(l<r)
				{
					mid=(l+r)/2;
					qqq=query(L,mid);
					if(qqq!=nw) r=mid,a1=qqq,s=1;
					else l=mid+1;
				}
				if(s==1) a1=query(L,r);
				for(int i=R+1;i<r;i++) q.push(i);
				R=r;		
//				cout<<l<<" "<<r<<" "<<nw<<" "<<L<<" "<<R<<" "<<a1<<endl<<endl;		
			}
			ans[R]=nw;
			
			if(a1!=nw+1)
			{
				int nww=nw+1;
				for(int i=nww;i<=a1-1;i++)
				{
					int u=q.top();
					ans[u]=i;
					q.pop();
				}
			}		
//				if(nw==29999) printf("%d %d %d\n",L,R,a1);	
			nw=a1;
		}
		else
		{
			L--;
			a1=query(L,R);
//			mp[L][R]=a1;
			while(a1==nw)
			{
				q.push(L); 
				L--;
				a1=query(L,R);
//				mp[L][R]=a1;
			}
			ans[L]=nw;
			if(a1!=nw+1)
			{
				int nww=nw+1;
				for(int i=nww;i<=a1-1;i++)
				{
					int u=q.top();
					ans[u]=i;
					q.pop();
				}
			}
			nw=a1;
			s=1;
		}
	}
//	for(int i=0;i<n;i++) std::cout<<ans[i]<<" ";
//	std::cout<<'\n';
//cout<<1<<endl<<endl;
	return ans;
}
