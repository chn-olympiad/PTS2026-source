#include<bits/stdc++.h>
#include"perm.h"
using namespace std;

int query(int l,int r);

int N;
int ll[30005],rr[30005];
int re[30005];
int pre[30005],nxt[30005];
int maxx[120005],minn[120005];
mt19937 kl(time(0));
void update(int p,int l,int r,int nl,int nr,int k)
{
	if(nl>nr) return;
	if(nl<=l&&nr>=r)
	{
		//cout<<"Updated:"<<p<<' '<<l<<' '<<r<<' '<<nl<<' '<<nr<<' '<<k<<endl;
		maxx[p]=max(maxx[p],k);
		return;
	}
	int mid=(l+r)>>1;
	if(nl<=mid) update(p<<1,l,mid,nl,nr,k);
	if(nr>=mid+1) update(p<<1|1,mid+1,r,nl,nr,k);
}
void update1(int p,int l,int r,int nl,int nr,int k)
{
	if(nl>nr) return;
	if(nl<=l&&nr>=r)
	{
		minn[p]=min(minn[p],k);
		return;
	}
	int mid=(l+r)>>1;
	if(nl<=mid) update1(p<<1,l,mid,nl,nr,k);
	if(nr>=mid+1) update1(p<<1|1,mid+1,r,nl,nr,k);
}
int query2(int p,int l,int r,int k)
{
	if(l==r)
	{
		//cout<<p<<' '<<maxx[p]<<endl;
		return maxx[p];
	}
	int ans=maxx[p];
	int mid=(l+r)>>1;
	if(k<=mid) ans=max(ans,query2(p<<1,l,mid,k));
	else ans=max(ans,query2(p<<1|1,mid+1,r,k));
	//cout<<"Query:"<<p<<' '<<l<<' '<<r<<' '<<ans<<endl;
	return ans;
}
int query3(int p,int l,int r,int k)
{
	if(l==r)
	{
		return minn[p];
	}
	int ans=minn[p];
	int mid=(l+r)>>1;
	if(k<=mid) ans=min(ans,query3(p<<1,l,mid,k));
	else ans=min(ans,query3(p<<1|1,mid+1,r,k));
	return ans;
}
int prel,prer;

int query1(int l,int r)
{
	if(l==1&&r==N) return N;
	if(l==1&&pre[r]>=0) return pre[r];
	if(r==N&&nxt[l]>=0) return nxt[l];
	int d=query(l-1,r-1);
	if(l==1)
	{
		pre[r]=d;
		if(d) nxt[r+1]=0;
	}
	if(r==N)
	{
		nxt[l]=d;
		if(d) pre[l-1]=0;
	}
	//cout<<l<<' '<<r<<' '<<d<<endl;
	return d;
}

vector<int> uo;

void Push(int l,int r,int d,int nw)
{
	update(1,0,N-1,nw+1,d-1,l);
	update1(1,0,N-1,nw+1,d-1,r);
	if(l==1) ll[d]=max(ll[d],r+1);
	else if(r==N) rr[d]=min(rr[d],l-1);
}

vector<int> perm(int n)
{
	N=n;
	uo.clear();
	prel=1,prer=0;
	memset(pre,-1,sizeof(pre));
	memset(nxt,-1,sizeof(nxt));
	pre[n]=n;
	nxt[1]=n;
	memset(maxx,0,sizeof(maxx));
	memset(minn,0x3f,sizeof(minn));
	for(int i=0;i<=n;i++)
	{
		ll[i]=1;
		rr[i]=n;
	}
	update(1,0,n-1,1,n,1);
	update1(1,0,n-1,1,n,n);
	memset(re,-1,sizeof(re));
	int l=1,r=n;
	int ans=n;
	int dl=1;
	if(query1(1,(n+1)/2)>0) dl=1;
	else dl=0;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(dl)
		{
			int d=query1(1,mid);
			if(d>0)
			{
				Push(1,mid,d,0);
				r=mid-1;
				ans=mid;
			}
			else
			{
				l=mid+1;
			}
		}
		else
		{
			int d=query1(mid,n);
			if(d>0)
			{
				Push(mid,n,d,0);
				l=mid+1;
				ans=mid;
			}
			else
			{
				r=mid-1;
			}
		}
	}
	//cerr<<ans<<endl;
	re[ans]=0;
	prel=ans;
	prer=ans;
	int nw=prel;
	for(int i=1;i<n;i++)
	{
		if(prer-prel+1==i&&(prer==N||prel==1))
		{
			 Push(prel,prer,i,i-1);
			 //cout<<"Pushed\n";
			 if(prer==N)
			 {
				 nxt[prel]=i;
				 pre[prel-1]=0;
			 }
			 if(prel==1)
			 {
				 pre[prer]=i;
				 nxt[prer+1]=0;
			 }
		}
		int okl=ll[i],okr=rr[i];
		okl=max(okl,query2(1,0,n-1,i));
		okr=min(okr,query3(1,0,n-1,i));
		if((okl<prel&&okr>=prel)||(okl<=prer&&okr>prer))
		{
			int u=query1(1,prer);
			Push(1,prer,u,i-1);
			okl=ll[i];
			okr=rr[i];
			okl=max(okl,query2(1,0,n-1,i));
			okr=min(okr,query3(1,0,n-1,i));
			if((okl<prel&&okr>=prel)||(okl<=prer&&okr>prer))
			{
				u=query1(prel,n);
				//cout<<prel<<' '<<n<<' '<<u<<endl;
				Push(prel,n,u,i-1);
				okl=ll[i];
				okr=rr[i];
				okl=max(okl,query2(1,0,n-1,i));
				okr=min(okr,query3(1,0,n-1,i));
				//cout<<ll[i]<<' '<<rr[i]<<' '<<query2(1,1,n,i)<<' '<<query3(1,1,n,i)<<endl;
			}
		}
		while(re[okl]!=-1) okl++;
		while(re[okr]!=-1) okr--;
		//cout<<i<<' '<<okl<<' '<<okr<<' '<<prel<<' '<<prer<<endl;
		if(okr<=prer&&okl>=prel)
		{
			while(nw<=prer&&re[nw]!=-1) nw++;
			if(nw>prer) nw=prel;
			while(nw<=prer&&re[nw]!=-1) nw++;
			re[nw]=i;
			//cout<<' '<<nw<<' '<<i<<endl;
			continue;
		}
		if(okr<prel)
		{
			int l=okl,r=okr;
			int ans=okl;
			if(l==r) l++;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				int u=query1(mid,n);
				if(u>i)
				{
					Push(mid,n,u,i);
					l=mid+1;
					ans=mid;
				}
				else
				{
					r=mid-1;
				}
			}
			re[ans]=i;
			prel=ans;
			continue;
		}
		if(okl>prer)
		{
			int l=okl,r=okr;
			int ans=okr;
			if(l==r) l++;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				int u=query1(1,mid);
				if(u>i)
				{
					Push(1,mid,u,i);
					r=mid-1;
					ans=mid;
				}
				else
				{
					l=mid+1;
				}
			}
			re[ans]=i;
			prer=ans;
			continue;
		}
	}
	for(int i=1;i<=n;i++)
	{
		uo.push_back(re[i]);
		//cout<<i<<' '<<re[i]<<endl;
	}
	//cerr<<"End!\n";
	return uo;
}

void init(int c,int t)
{
	return;
}
