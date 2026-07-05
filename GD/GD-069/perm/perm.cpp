#include "perm.h"

int qwe;
void init(int c, int t) 
{
	qwe=c;
    return;
}
std::vector<int> perm(int n) 
{
	if(qwe>=9&&qwe<=10)
	{
		int a[30005],b[30005],x=1,l1[30005],q=1,w=0;
		std::vector<int> l;
		for(int i=1;i<n;i++)a[i]=query(0,i);
		l.clear(),l.push_back(0),a[0]=1;
		for(int i=1;i<n;i++)
			if(a[i]!=a[i-1])
			{
				b[i]=a[i-1];
				for(int j=x;j<i;j++)l1[++w]=j;
				x=i+1;
				for(int j=a[i-1]+1;j<a[i];j++)b[l1[q]]=j,q++;
			}
		for(int i=1;i<n;i++)l.push_back(b[i]); 
		return l;
	}
	if(qwe>=11&&qwe<=12)
	{
		std::vector<int> q;q.clear();
		int l1=0,r1=n-1,x,l,r,a[30005];
		while(l1<r1)
		{
			x=(l1+r1)>>1;
			if(query(l1,x)==0)l1=x+1;
			else r1=x;
		}
		l=r=l1,x=0,a[l1]=0;
		while(x<n-1)
		{
			if(l>1)
			{
				r1=query(l-2,r);
				if(r1==x+1)a[r+1]=x+1,x++,r++;
				else if(r1==x+2)a[l-1]=x+1,a[r+1]=x+2,x+=2,l--,r++;
				else if(r1==x+3)a[l-1]=x+1,a[l-2]=x+2,x+=2,l-=2;
			}
			else if(l==1)
			{
				r1=query(l-1,r);
				if(r1==x+1)a[r+1]=x+1,x++,r++;
				else a[l-1]=x+1,x++,l--;
			}
			else
			{
				while(x<n-1)
				{
					r++,x++;
					a[r]=x;
				}
				break;
			}
		}
		for(int i=0;i<n;i++)q.push_back(a[i]);
		return q;
	}
	int l1=0,r1=n-1,x,l,r,a[30005],y,s,d1[30005],q1=1,w1=0,d2[30005],q2=1,w2=0,t,w;
	while(l1<r1)
	{
		x=(l1+r1)>>1;
		if(query(l1,x)==0)l1=x+1;
		else r1=x;
	}
	a[l1]=0,l=r=l1,x=0;
	while(x<n-1)
	{
//		std::cout<<x<<' '<<l<<' '<<r<<'\n';
		if(l==0||query(0,r)<=x+1)
		{
//			std::cout<<"doge\n";
			l1=r,r1=1;
			while(l1+r1<n)
			{
				y=query(l,l1+r1);
				if(y>x+1){s=y;break;}
				l1+=r1,r1<<=1;
			}
			if(l1+r1>=n)l1++,r1=n-1;
			else r1+=l1,l1++;
//			std::cout<<l1<<' '<<r1<<'\n'; 
			while(l1<r1)
			{
				t=(l1+r1)>>1,y=query(l,t);
				if(y>x+1)r1=t,s=y;
				else l1=t+1;
			}
			a[l1]=x+1;
			for(int i=r+1;i<l1;i++)d1[++w1]=i;
			r=l1;
			for(int i=x+2;i<s;i++)a[d1[q1]]=i,q1++;
			x=s-1; 
		}
		else
		{
			l1=l,r1=1,s=0,w=0;
			while(l1-r1>=0)
			{
				y=query(l1-r1,r);
				if(y>x+1){s=y;break;}
				l1-=r1,r1<<=1;
			}
			if(l1-r1<0)r1=l1-1,l1=w=0;
			else t=l1-r1,r1=l1-1,l1=w=t;
//			std::cout<<l1<<' '<<r1<<'\n';
			while(l1<r1)
			{
				t=(l1+r1)>>1,y=query(t,r);
				if(y>x+1)l1=t+1,s=y,w=std::max(w,t);
				else r1=t;
			}
			l1=w;
			a[l1]=x+1;
			for(int i=l-1;i>l1;i--)d2[++w2]=i;
			l=l1;
			for(int i=x+2;i<s;i++)a[d2[q2]]=i,q2++;
			x=s-1;
		}
	}
	std::vector<int> f;f.clear();
	for(int i=0;i<n;i++)f.push_back(a[i]);
	return f;
	
}
