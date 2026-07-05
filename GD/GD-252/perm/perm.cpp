#include<bits/stdc++.h>
#include "perm.h"
//#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define pii pair<int,int>
#define pb push_back
#define debug() cout<<"come here\n"
using namespace std;
//int qpow(int a,int b,int p)
//{
//	int ret=1;
//	while(b)
//	{
//		if(b&1)ret=ret*a%p;
//		a=a*a%p;
//		b>>=1;
//	}
//	return ret;
//}
//int read()
//{
//	int x=0,f=1;
//	char ch=getchar();
//	while(ch<'0'||ch>'9')
//	{
//		f=(ch=='-'?-1:f);
//		ch=getchar();
//	}
//	while('0'<=ch&&ch<='9')
//	{
//		x=(x<<1)+(x<<3)+(ch^48);
//		ch=getchar();
//	}
//	return x*f;
//}
//void write(int x)
//{
//	if(x<0)
//	{
//		putchar('-');
//		x=-x;
//	}
//	if(x>9)write(x/10);
//	putchar('0'+x%10);
//}
//void writech(int x,char ch)
//{
//	write(x);
//	putchar(ch);
//}
//
//const int MAXN=1000;
//int cntM=0;
//vector<int> Cnt(30001);
//vector<int> P(30000);
//short mexP[MAXN][MAXN],mexans[MAXN][MAXN];
//int query(int l,int r)
//{
//	cntM++;
//	return mexP[l][r];
//}
//int Query(int l,int r)
//{
//	return mexans[l][r];
//}
//void iinit()
//{
//	for(int i=0;i<MAXN;i++)
//	{
////		if(i%1000==0)cout<<i<<'\n';
//		int now=0;
//		for(int j=i;j<MAXN;j++)
//		{
//			Cnt[P[j]]++;
//			while(Cnt[now]>0)now++;
//			mexP[i][j]=now;
//		}
//		for(int j=i;j<MAXN;j++)
//		{
//			Cnt[P[j]]--;
//		}
//	}
//}
//void Init(vector<int> ans)
//{
//	for(int i=0;i<MAXN;i++)
//	{
////		if(i%1000==0)cout<<i<<'\n';
//		int now=0;
//		for(int j=i;j<MAXN;j++)
//		{
//			Cnt[ans[j]]++;
//			while(Cnt[now]>0)now++;
//			mexans[i][j]=now;
//		}
//		for(int j=i;j<MAXN;j++)
//		{
//			Cnt[ans[j]]--;
//		}
//	}
//}
int C,T;
void init(int C_,int T_)
{
	C=C_,T=T_;
}
struct node{
	int val,l,r;
};
queue<int> qid,qnum;
int lastsid=0;
vector<node> lastask;
bool cmp0(node x,node y)
{
	return x.l>y.l;
}
bool cmp1(node x,node y)
{
	return x.r<y.r;
}
void dfs(int l,int r,int now,int end,vector<int>& ret,int op)
{
//	printf("%d %d %d\n",l,r,now);
//	cout<<l<<' '<<r<<' '<<now<<' '<<end<<' '<<op<<' '<<lastsid<<'\n';
//	lastask.clear();
	if(now==end)return ;
	if(op==1)
	{
		lastask.clear();
		int sid=lastsid^1;
		int hehehe=0;
		if(sid==0)
		{
			hehehe=query(0,r);
			lastask.pb({hehehe,0,r});
		}
		else
		{
			hehehe=query(l,end-1);
			lastask.pb({hehehe,l,end-1});
		}
		if(sid==0)
		{
			int L=0,R=l-1,i=1,xd=1;
			while(L<=R)
			{
				int mid=(L+R)/2;
	//			cout<<mid<<'\n';
				int xdd=query(mid,r);
				lastask.pb({xdd,mid,r});
				if(xdd>now)i=mid,xd=xdd,L=mid+1;
				else R=mid-1;
			}
	//		cout<<l<<' '<<r<<' '<<i<<' '<<xd<<' '<<query(0,5)<<'\n';
			for(int j=l-1;j>i;j--)
			{
				qid.push(j);
			}
			for(int j=now+1;j<xd;j++)
			{
				qnum.push(j);
			}
			ret[i]=now;
			lastsid=sid;
			dfs(i,r,xd,end,ret,(hehehe==xd));
	//		for(int i=l-1;i>=0;i--)
	//		{
	//			int xd=query(i,r);
	//			if(xd>now)
	//			{
	//				
	//				break;
	//			}
	//		}
		}
		else
		{
			int L=r+1,R=end-1,i=1,xd=1;
			while(L<=R)
			{
				int mid=(L+R)/2;
				int xdd=query(l,mid);
				lastask.pb({xdd,l,mid});
				if(xdd>now)i=mid,xd=xdd,R=mid-1;
				else L=mid+1;
			}
			for(int j=r+1;j<i;j++)
			{
				qid.push(j);
			}
			for(int j=now+1;j<xd;j++)
			{
				qnum.push(j);
			}
			ret[i]=now;
			lastsid=sid;
			dfs(l,i,xd,end,ret,(hehehe==xd));
	//		for(int i=r+1;i<end;i++)
	//		{
	//			int xd=query(l,i);
	//			if(xd>now)
	//			{
	//				
	//				break;
	//			}
	//		}
		}
		return ;
	}
	if(op==0)
	{
		int sid=lastsid;
		if(sid==1)sort(lastask.begin(),lastask.end(),cmp1);
		else sort(lastask.begin(),lastask.end(),cmp0);
		if(sid==0)
		{
			int L=0,R=l-1,i=1,xd=1,hehehe=lastask[lastask.size()-1].val;
			for(auto x:lastask)
			{
				if(x.val>now)
				{
					L=x.l;
					break;
				}
			}
			while(L<=R)
			{
				int mid=(L+R)/2;
	//			cout<<mid<<'\n';
				int xdd=query(mid,r);
				lastask.pb({xdd,mid,r});
				if(xdd>now)i=mid,xd=xdd,L=mid+1;
				else R=mid-1;
			}
	//		cout<<l<<' '<<r<<' '<<i<<' '<<xd<<' '<<query(0,5)<<'\n';
			for(int j=l-1;j>i;j--)
			{
				qid.push(j);
			}
			for(int j=now+1;j<xd;j++)
			{
				qnum.push(j);
			}
			ret[i]=now;
			dfs(i,r,xd,end,ret,(hehehe==xd));
	//		for(int i=l-1;i>=0;i--)
	//		{
	//			int xd=query(i,r);
	//			if(xd>now)
	//			{
	//				
	//				break;
	//			}
	//		}
		}
		else
		{
			int L=r+1,R=end-1,i=1,xd=1,hehehe=lastask[lastask.size()-1].val;
			for(auto x:lastask)
			{
				if(x.val>now)
				{
					R=x.r;
					break;
				}
			}
			while(L<=R)
			{
				int mid=(L+R)/2;
				int xdd=query(l,mid);
				lastask.pb({xdd,l,mid});
				if(xdd>now)i=mid,xd=xdd,R=mid-1;
				else L=mid+1;
			}
			for(int j=r+1;j<i;j++)
			{
				qid.push(j);
			}
			for(int j=now+1;j<xd;j++)
			{
				qnum.push(j);
			}
			ret[i]=now;
			dfs(l,i,xd,end,ret,(hehehe==xd));
	//		for(int i=r+1;i<end;i++)
	//		{
	//			int xd=query(l,i);
	//			if(xd>now)
	//			{
	//				
	//				break;
	//			}
	//		}
		}
		return ;
	}
	lastask.clear();
	int sid=-1;
	int hehehe=0;
	if(l-0>end-1-r)
	{
		if(l>0)
		{
			int xd=query(0,r);
			if(xd>now)
			{
				sid=0,hehehe=xd;
				lastask.pb({xd,0,r});
			}
		}
		if(r<end-1&&sid==-1)
		{
			int xd=query(l,end-1);
			if(xd>now)
			{
				sid=1,hehehe=xd;
				lastask.pb({xd,l,end-1});
			}
		}
	}
	else
	{
		if(r<end-1)
		{
			int xd=query(l,end-1);
			if(xd>now)
			{
				sid=1,hehehe=xd;
				lastask.pb({xd,l,end-1});
			}
		}
		if(l>0&&sid==-1)
		{
			int xd=query(0,r);
			if(xd>now)
			{
				sid=0,hehehe=xd;
				lastask.pb({xd,0,r});
			}
		}
	}
//	cout<<hehehe<<' '<<sid<<'\n';
//	cout<<sid<<'\n';
//	cout<<l<<' '<<r<<' '<<now<<' '<<sid<<' '<<query(0,r)<<' '<<query(l,end-1)<<' '<<query(0,end-1)<<'\n';
	lastsid=sid;
	if(sid==0)
	{
		int L=0,R=l-1,i=1,xd=1;
		while(L<=R)
		{
			int mid=(L+R)/2;
//			cout<<mid<<'\n';
			int xdd=query(mid,r);
			lastask.pb({xdd,mid,r});
			if(xdd>now)i=mid,xd=xdd,L=mid+1;
			else R=mid-1;
		}
//		cout<<l<<' '<<r<<' '<<i<<' '<<xd<<' '<<query(0,5)<<'\n';
		for(int j=l-1;j>i;j--)
		{
			qid.push(j);
		}
		for(int j=now+1;j<xd;j++)
		{
			qnum.push(j);
		}
		ret[i]=now;
		dfs(i,r,xd,end,ret,(hehehe==xd));
//		for(int i=l-1;i>=0;i--)
//		{
//			int xd=query(i,r);
//			if(xd>now)
//			{
//				
//				break;
//			}
//		}
	}
	else
	{
		int L=r+1,R=end-1,i=1,xd=1;
		while(L<=R)
		{
			int mid=(L+R)/2;
			int xdd=query(l,mid);
			lastask.pb({xdd,l,mid});
			if(xdd>now)i=mid,xd=xdd,R=mid-1;
			else L=mid+1;
		}
		for(int j=r+1;j<i;j++)
		{
			qid.push(j);
		}
		for(int j=now+1;j<xd;j++)
		{
			qnum.push(j);
		}
		ret[i]=now;
		dfs(l,i,xd,end,ret,(hehehe==xd));
//		for(int i=r+1;i<end;i++)
//		{
//			int xd=query(l,i);
//			if(xd>now)
//			{
//				
//				break;
//			}
//		}
	}
}
vector<int> perm(int n)
{
	if(C==9||C==10)
	{
		while(qid.size())qid.pop();
		while(qnum.size())qnum.pop();
		vector<int> ret(n);
		ret[0]=0;
		int now=1,last=1;
		for(int i=1;i<n;i++)
		{
			int xd=query(0,i);
			if(xd>now)
			{
				ret[i]=now;
				for(int j=last;j<i;j++)
				{
					qid.push(j); 
				}
				last=i+1;
				for(int j=now+1;j<xd;j++)
				{
					qnum.push(j);
				}
				now=xd;
			}
		}
		while(qid.size())
		{
			int id=qid.front(),num=qnum.front();
			ret[id]=num;
			qid.pop();
			qnum.pop();
		}
		return ret;
	}
	else if(C==11||C==12)
	{
		vector<int> ret(n);
		int l=0,r=n-1;
		while(l<r)
		{
			int mid=(l+r)/2;
			if(query(l,mid)>0)r=mid;
			else l=mid+1;
		}
		l=l,r=l;
		int now=1;
		while(l>0||r<n-1)
		{
			int L=l,R=r;
			
			if(l>0)L--;
			else R++;
			int xd=query(L,R);
//			cout<<l<<' '<<r<<' '<<xd<<' '<<now<<'\n';
			if(xd>now)
			{
				if(l>0)ret[L]=now,l=L;
				else ret[R]=now,r=R;
				now=xd;
			}
			else
			{
				if(l>0)ret[R+1]=now,r=R+1;
				else ret[L+1]=now,l=L-1;
				now++;
			}
		}
		return ret;
	}
	else
	{
		while(qid.size())qid.pop();
		while(qnum.size())qnum.pop();
		vector<int> ret(n);
		int id0=0;
		int l=0,r=n-1;
		while(l<r)
		{
			int mid=(l+r)/2;
			if(query(l,mid)>0)r=mid;
			else l=mid+1;
		}
		id0=l;
		dfs(id0,id0,1,n,ret,-1);
		while(qid.size())
		{
			int id=qid.front(),num=qnum.front();
			ret[id]=num;
			qid.pop();
			qnum.pop();
		}
		return ret;
	}
//	return {};
}
//signed main()
//{
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
////	debug();
//	int C_=read(),T_=read();
//	init(C_,T_);
////	debug();
//	int mx=0;
//	while(T_--)
//	{
//		cntM=0;
//		int n=read();
//		P.resize(n);
//		for(int i=0;i<n;i++)
//		{
//			P[i]=read();
//		}
////		debug();
//		iinit();
////		debug();
//		vector<int> ans=perm(n);
//		int hehe=cntM;
//		bool flag=1;
//		Init(ans);
//		for(int i=0;i<n;i++)
//		{
//			for(int j=i;j<n;j++)
//			{
//				if(query(i,j)!=Query(i,j))
//				{
//					flag=0;
//					break;
//				}
//			}
//		}
//		if(flag)
//		{
////			cout<<"Correct.\n";
////			cout<<hehe<<'\n';
//			mx=max(mx,hehe);
//		}
//		else
//		{
//			cout<<"Wrong answer.\n";
//			for(auto x:ans)
//			{
//				writech(x,' ');
//			}
//			puts("");
//			exit(0);
//		}
//	}
//	cout<<"Correct.\n";
//	cout<<mx<<'\n';
//	return 0;
//}
