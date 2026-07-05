#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
void init(int c, int t) {
    return;
}
int jl[200010][2];
int nn;
set<int> st1,st2;
int qry(int x,int y)
{
//	cout<<"ask :"<<x<<" "<<y<<endl;
	if(x==0)
	{
		st1.insert(y);
		if(jl[y][0]!=-1) return jl[y][0];
		return jl[y][0]=query(x,y);
	}
	else if(y==nn-1)
	{
		st2.insert(x);
		if(jl[x][1]!=-1) return jl[x][1];
		return jl[x][1]=query(x,y);
	}
	else return query(x,y);
}
std::vector<int> perm(int n) {
    //find zero
    nn=n;
    set<int> st;
    rep(i,0,n-1) st.insert(i);
    st1.clear();st2.clear();
    vector<int> ans(n);
    rep(i,0,n) rep(j,0,1) jl[i][j]=-1;
    int ppp=qry(0,n/2-1);
    int wz=0;
    int l=0,r=n-1;
    if(ppp!=0)
    {
		r=n/2-1;
		while(l<=r)
		{
			int mid=(l+r)/2;
			if(qry(mid,n-1)!=0) l=mid+1;
			else r=mid-1;
		}
		wz=r;
	}
	else
	{
		l=n/2;
		while(l<=r)
		{
			int mid=(l+r)/2;
			if(query(0,mid)!=0) r=mid-1;
			else l=mid+1;
		}
		wz=l;
	}
	//0 weizhi wei l
	ans[wz]=0;st.erase(wz);
	int nl=wz,nr=wz;
	rep(i,1,n-1)
	{
		//xianzai 0 dao i-1 zhong weizhi wei nl - nr
		int p,q;
		//p=qry(0,nr),q=qry(nl,n-1);
		auto it1=st1.lower_bound(nr);
		auto it2=st2.upper_bound(nl);
		if(it2!=st2.begin()) --it2;
		if(it1!=st1.end()&&jl[(*it1)][0]==i)
		{
			l=nr+1,r=n-1;
			while(l<=r)
			{
				int mid=(l+r)/2;
				//cout<<i<<" "<<l<<" "<<r<<" "<<mid<<endl;
				int p;//=qry(0,mid);
				auto it3=st1.lower_bound(mid);
				if(it3!=st1.end()&&jl[(*it3)][0]==i) l=mid+1;
				else
				{
					p=qry(0,mid);
					if(p==i) l=mid+1;
					else r=mid-1;
				}
			}//i weizhi wei l
			//cout<<i<<" "<<l<<endl;
			ans[l]=i;st.erase(l);
			nl=min(nl,l);nr=max(nr,l);
		}
		else if((*it2)<=nl&&jl[(*it2)][1]==i)
		{
			l=0,r=nl-1;
			while(l<=r)
			{
				int mid=(l+r)/2;
				int p;//=qry(mid,n-1);
				auto it4=st2.upper_bound(mid);
				if(it4!=st2.begin()) --it4;
				if((*it4)<=mid&&jl[(*it4)][1]==i) r=mid-1;
				else
				{
					p=qry(mid,n-1);
					if(p==i) r=mid-1;
					else l=mid+1;
				}
			}//i weizhi wei l
			//cout<<i<<" "<<r<<endl;
			ans[r]=i;st.erase(r);
			nl=min(nl,r);nr=max(nr,r);
		}
		else
		{
			p=qry(0,nr);
			if(p==i)
			{
				l=nr+1,r=n-1;
				while(l<=r)
				{
					int mid=(l+r)/2;
					//cout<<i<<" "<<l<<" "<<r<<" "<<mid<<endl;
					int p;//=qry(0,mid);
					auto it3=st1.lower_bound(mid);
					if(it3!=st1.end()&&jl[(*it3)][0]==i) l=mid+1;
					else
					{
						p=qry(0,mid);
						if(p==i) l=mid+1;
						else r=mid-1;
					}
				}//i weizhi wei l
				//cout<<i<<" "<<l<<endl;
				ans[l]=i;st.erase(l);
				nl=min(nl,l);nr=max(nr,l);
			}
			else
			{
				q=qry(nl,n-1);
				if(q==i)
				{
					l=0,r=nl-1;
					while(l<=r)
					{
						int mid=(l+r)/2;
						int p;//=qry(mid,n-1);
						auto it4=st2.upper_bound(mid);
						if(it4!=st2.begin()) --it4;
						if((*it4)<=mid&&jl[(*it4)][1]==i) r=mid-1;
						else
						{
							p=qry(mid,n-1);
							if(p==i) r=mid-1;
							else l=mid+1;
						}
					}//i weizhi wei l
					//cout<<i<<" "<<r<<endl;
					ans[r]=i;st.erase(r);
					nl=min(nl,r);nr=max(nr,r);
				}
				else
				{
					auto pp=st.lower_bound(nl);
					ans[(*pp)]=i;st.erase(pp);
				}
			}
		}
	}
	//rep(i,0,n-1) cout<<ans[i]<<" ";
	//cout<<endl;
    return ans;
}

