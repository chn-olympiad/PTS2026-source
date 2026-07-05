//SN-0015 YangRuibin TYZ
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

//环境变量配置不生效，没办法指令编译，只能这样了。 
//#define LOCAL_TEST//提交时一定一定一定要记得注释掉！！！ 

#ifdef LOCAL_TEST
#include "grader.cpp"
#endif

const int N=3e4+5;

int type,T,nn;
int p[N];
int gl_mex[N],gr_mex[N];

struct tree{
	#define lowbit(num) (num&(-num))
	int a[N];
	void add(int x)
	{
		++x;
		for(int i=x;i<=nn;i+=lowbit(i))a[i]++;
	}
	int ask(int x)
	{
		int ret=0;
		for(int i=x;i;i-=lowbit(i))ret+=a[i];
		return ret;
	}
	int askmex()
	{
		int ans=0;
		for(int i=1<<17;i;i>>=1)
			if(ans+i<=nn&&ask(ans+i)!=ans+i)ans+=i;
		return ans;
	}
	void clear()
	{
		for(int i=1;i<=nn;i++)a[i]=0;
	}
	#undef lowbit
}t;

void init(int c,int t)
{
	type=c,T=t;
}

int ask_lmex(int r)
{
	if(gl_mex[r]==-1)gl_mex[r]=query(0,r);
	return gl_mex[r];
}
int ask_rmex(int l)
{
	if(gr_mex[l]==-1)gr_mex[l]=query(l,nn-1);
	return gr_mex[l];
}
int ask_mex(int l,int r)
{
	if(l==0)return ask_lmex(r);
	if(r==nn-1)return ask_rmex(l);
	return query(l,r);
}

int get_0()
{
	int l=0,r=nn-1;
	while(l<r)
	{
		int mid=(l+r)/2;
		int now=ask_lmex(mid);
		if(!now)l=mid+1;
		else r=mid;
	}
	return l;
}

void clear()
{
	for(int i=0;i<nn;i++)p[i]=gl_mex[i]=gr_mex[i]=-1;
	t.clear();
}
vector<int> perm(int n)
{
	nn=n;clear();
	set<int>s;
	int pos_0=get_0();
	p[0]=pos_0;
	int l=pos_0,r=pos_0,num=1;
	while(num<n)
	{
		if(ask_lmex(r)<=num)
		{
			++r,s.insert(r);
			int now=ask_lmex(r);
			if(now>num)
			{
				p[num]=r;
				s.erase(r);
				if(now>num+1)now=ask_mex(l,r);
				#ifdef LOCAL_TEST
//				assert((int)s.size()>=now-num-1);
				#endif
				for(int i=num+1;i<now;i++)
					p[i]=*s.begin(),s.erase(p[i]);
				num=now;
			}
		}
		else
		{
			--l,s.insert(l);
			int now=ask_rmex(l);
			if(now>num)
			{
				p[num]=l;
				s.erase(l);
				if(now>num+1)now=ask_mex(l,r);
				#ifdef LOCAL_TEST
//				assert((int)s.size()>=now-num-1);
				#endif
				for(int i=num+1;i<now;i++)
					p[i]=*s.begin(),s.erase(p[i]);
				num=now;
			}
		}
		#ifdef LOCAL_TEST
//		cerr<<l<<' '<<r<<":"<<num<<"\n";
		#endif
	}
	vector<int>ret;
	for(int i=0;i<n;i++)ret.push_back(i);
	sort(ret.begin(),ret.end(),[](const int &x,const int &y){return p[x]<p[y];});
	#ifdef LOCAL_TEST
//	for(int i=0;i<n;i++)cerr<<ret[i]<<" ";
//	cerr<<"\n";
	#endif
	return ret;
}
