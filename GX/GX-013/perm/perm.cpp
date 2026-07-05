#include"perm.h"

void init(int c,int t)
{
	return;
}

std::vector<int> perm(int n)
{
	std::vector<bool> h,b;
	std::vector<int> p,cl,cr;
	h.resize(n),b.resize(n),p.resize(n),cl.resize(n),cr.resize(n);
	h.reserve(n),b.reserve(n),p.reserve(n),cl.reserve(n),cr.reserve(n);
	int ql,qr;
	{
		int l=0,r=n-1;
		while(l<=r)
		{
			int mid=(l+r)/2;
			if(query(l,mid)==0) l=mid+1;
			else { ql=mid,r=mid-1;}
		}
		qr=ql;
		b[0]=true;
		h[ql]=true;
		p[ql]=0;
		cl[0]=cr[0]=ql;
	}

	for(int i=1;i<n;++i)
	{
		if(query(ql,qr)>i)
		{
			cl[i]=ql+1;
			cr[i]=qr-1;
			continue;
		}
		if(query(ql,n-1)>i)
		{
			int l=qr+1,r=n-1;
			int ans;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				if(query(ql,mid)>i)
					ans=mid,r=mid-1;
				else l=mid+1;
			}
			b[i]=true;
			h[ans]=true;
			p[ans]=i;
			cl[i]=cr[i]=ans;
			qr=ans;
		}
		else
		{
			int l=0,r=ql-1;
			int ans;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				if(query(mid,qr)>i)
					ans=mid,l=mid+1;
				else r=mid-1;
			}

			b[i]=true;
			h[ans]=true;
			p[ans]=i;
			cl[i]=cr[i]=ans;
			ql=ans;
		}
	}

	for(int i=0;i<n;++i)
	{
		if(b[i]) continue;
		for(int j=cl[i];j<=cr[i];++j)
		{
			if(!h[j])
			{
				//b[i]=true;
				h[j]=true;
				p[j]=i;
				break;
			}
		}
	}

	return p;
}	

