#include "perm.h"

int bj[30005],l[30005],r[30005], cc,tt,nn;
void init(int c, int t) {
	cc=c,tt=t;
    return;
}
int qiu(int l, int r)
{
	if(l==0&&r==nn-1) return nn;
	return query(l,r);
}
bool bjj[30005];
int minn(int x,int y)
{
	if(x<y) return x;
	return y;
}
int maxx(int x,int y) //11:30 
{
	if(x<y) return y;
	return x;
}
std::vector<int> perm(int n) {
 	nn=n;
	for(int i=0;i<=n;i++) bj[i]=l[i]=-1,r[i]=1e9,bjj[i]=0;
	int now=-1;
	for(int i=n-1;i>=0;i--)
	{
		int u=qiu(0,i);
		if(u) r[u-1]=minn(r[u-1],i);
		if(u==0)
		{
			bj[i+1]=0,bjj[0]=1;
			now=qiu(i+1,n-1);
			l[now-1]=maxx(l[now-1],i+1);
			for(int j=i;j>=0;j--)
			{
				int u=qiu(j,n-1);
				if(u!=now) bj[j]=now,bjj[now]=1;
				now=u;
				l[u-1]=maxx(l[u-1],j);
			}
			break;
		}
		else
		{
			if(now!=-1&&now!=u) bj[i+1]=u,bjj[u]=1;	
			now=u;
		}
	}
	for(int i=n-1;i>=0;i--) 
	{
		if(r[i]==1e9) r[i]=r[i+1];
		else r[i]=minn(r[i],r[i+1]);
		if(l[i]==-1) l[i]=l[i+1];
		else l[i]=maxx(l[i],l[i+1]);
	//	cout<<bj[i]<<" "<<l[i]<<" "<<r[i]<<"\n";
	}
	for(int i=0;i<=n-1;i++)
	{
		if(bjj[i]) continue ;
		for(int j=l[i];j<=r[i];j++)
		{
			if(bj[j]==-1)
			{
				bj[j]=i;
				break;
			}
		}
	}
	vector<int> yu; 
	for(int i=0;i<=n-1;i++) yu.push_back(bj[i]);
    return yu;
}
