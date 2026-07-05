#include<bits/stdc++.h>

#include "perm.h"
using namespace std;
const int N=3e4+10,INF=0x3f3f3f3f;
bool flag[N];
int st[N],ed[N];
int bel[N];
struct LIST
{
	int nxt[N];
	int lst[N];
	void init(int n)
	{
		for(int i=1;i<=n;i++) lst[i]=i-1;
		lst[0]=-1;
		for(int i=0;i<n;i++) nxt[i]=i+1;
		nxt[n]=-1;
	}
	void del(int x)
	{
		nxt[lst[x]]=nxt[x];
		lst[nxt[x]]=lst[x];
	}
}l1,l2;//l1:数列中谁还没有被赋值 l2:还有哪些数没有赋 
void init(int c,int t){}
vector<int> perm(int n)
{
	for(int i=0;i<=n;i++) flag[i]=false,bel[i]=0;
	std::vector<int> p(n);
	n--;
	
	int B=sqrt(n);
	for(int i=1;i<=B;i++)
	{
		st[i]=n/B*(i-1)+1;
		ed[i]=n/B*i;
	}
	st[1]=0;
	ed[B]=n;
	for(int i=1;i<=B;i++)
		for(int j=st[i];j<=ed[i];j++) bel[j]=i;	
	
	for(int i=0;i<=n;i++) p[i]=INF;
	int l=0,r=0;
	l1.init(n+1);
	l2.init(n+1);
//	for(int i=0;i<=n;i++)
//	{
//		int t=query(i,i);
//		if(t==1) 
//		{
//			l=i,r=i;
//			break;
//		}
//	}

	for(int i=1;i<=B;i++)
	{
		int t=query(st[i],ed[i]);
		if(t!=0)
		{
			for(int j=st[i];j<=ed[i];j++)
			{
				int t=query(j,j);
				if(t==1){l=j,r=j;break;}
			}
			break;
		} 
	}
	p[l]=0;
	flag[0]=true;
	l1.del(l);
	l2.del(0);
	int mex=1;
	while(l!=0||r!=n)
	{
		int nmex=INF;
		int tl;
//		if(0<l)
//		{
//			for(tl=l-1;tl>=0;tl--)
//			{
//				int x=query(tl,r);
//				if(x!=mex)
//				{
//					nmex=x;
//					break;	
//				}
//			}
//		}
		if(0<l)
		{
			for(int i=bel[l];i>=1;i--)
			{
				int t=query(st[i],r);
				if(t!=mex)
				{
					for(tl=min(ed[i],l-1);tl>=st[i];tl--)
					{
						int x=query(tl,r);
						if(x!=mex){nmex=x;break;} 
					}
					break;
				}
			}
		}
//		if(nmex!=INF)
//		{
//			p[tl]=mex;
//			flag[mex]=true;
//			int now=nmex-1;
//			for(int i=tl;i<=r;i++)
//			{
//				if(p[i]==INF)
//				{
//					while(flag[now]&&now>=0) now--;
//					if(now<0) break;
//					p[i]=now;
//					flag[now]=true;
//				}
//			}
//			l=tl;
//			mex=nmex;
//			continue;
//		}
		if(nmex!=INF)
		{
			p[tl]=mex;
			flag[mex]=true;
			l1.del(tl); 
			l2.del(mex);
			int now=l2.lst[nmex];
			int x=l1.nxt[tl];
			l1.del(tl);
			while(x<=r&&x!=-1&&now!=-1)
			{
				p[x]=now;
				flag[now]=true;
				l2.del(now);
				now=l2.lst[now];
				l1.del(x);
				x=l1.nxt[x];
			}
			l=tl;
			mex=nmex;
		}
		nmex=INF;
		int tr;
		if(r<n)
		{
//			for(tr=r;tr<=n;tr++)
//			{
//				int x=query(l,tr);
//				if(x!=mex)
//				{
//					nmex=x;
//					break;
//				}
//			}
			for(int i=bel[r];i<=B;i++)
			{
				int t=query(l,ed[i]);
				if(t!=mex)
				{
					for(tr=max(r+1,st[i]);tr<=ed[i];tr++)
					{
						int x=query(l,tr);
						if(x!=mex)
						{
							nmex=x;
							break;
						}
					}
					break;
				}
			}
		}
//		p[tr]=mex;
//		flag[mex]=true;
//		int now=nmex-1;
//		for(int i=l;i<=tr;i++)
//		{
//			if(p[i]==INF)
//			{
//				while(flag[now]&&now>=0) now--; 
//				if(now<0) break;
//				flag[now]=true;
//				p[i]=now;
//			}
//		}
//		r=tr;
//		mex=nmex;
		if(nmex!=INF)
		{
			p[tr]=mex;
			flag[mex]=true;
			l1.del(tr);
			l2.del(mex);
			int now=l2.lst[nmex];
			int x=l1.lst[tr];
			while(x>=l&&x!=-1&&now!=-1)
			{
				p[x]=now;
				flag[now]=true;
				l2.del(now);
				now=l2.lst[now];
				l1.del(x);
				x=l1.lst[x];
			}
			r=tr;
			mex=nmex;
		} 
	}
	return p;
}
