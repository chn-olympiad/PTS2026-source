#include<bits/stdc++.h>
#include"perm.h"
#define N 30005
using namespace std;
int sub,n,a[N];
vector<int>res;
set<int>p,num;
void init(int c,int t)
{
	sub=c;
	return;
}
vector<int> perm(int n)
{
	p.clear(),num.clear(),res.clear();
	for(int i=0;i<n;i++) a[i]=-1,p.insert(i),num.insert(i);
	int l=0,r=n-1,mid;
	if(sub==9||sub==10) r=0;
	else
	{
		while(l<r)
		{
			mid=l+r>>1;
			if(query(0,mid)) r=mid;
			else l=mid+1;
		}
	}
	// cerr<<clock()<<endl;
	a[r]=0;
	num.erase(0),p.erase(r);
	l=r;
	int mex=1,last,tmp;
	// cerr<<r<<endl;
	for(int i=1;i<n;i++)
	{
		bool check=0;
		if(l==0) check=1;
		else if(r==n-1) check=0;
		else if(query(0,r)==mex) check=1;
		else check=0;
		if(check)
		{
			tmp=r;
			while(1)
			{
				r++;
				last=query(l,r);
				if(last>mex) break;
			}
			a[r]=mex;
			num.erase(mex);
			p.erase(r);
			int x=0;
			vector<int>del;
			auto it=p.lower_bound(l);
			for(;it!=p.end()&&*it<=r;it++)
			{
				int x=*num.begin();
				if(x>=last) break;
				num.erase(num.begin());
				a[*it]=x;
				del.push_back(*it);
			}
			for(int now:del) p.erase(now);
			mex=last;
		}
		else
		{
			tmp=l;
			while(1)
			{
				l--;
				last=query(l,r);
				if(last>mex) break;
			}
			a[l]=mex;
			p.erase(l),num.erase(mex);
			vector<int>del;
			auto it=p.lower_bound(l);
			for(;it!=p.end()&&*it<=r;it++)
			{
				int x=*num.begin();
				if(x>=last) break;
				num.erase(num.begin());
				a[*it]=x;
				del.push_back(*it);
			}
			for(int now:del) p.erase(now);
			mex=last;
		}
		// for(int now:p) cout<<now<<" ";
		// cout<<endl;
		// for(int now:num) cout<<now<<" ";
		// cout<<endl;
		// cerr<<i<<" "<<mex<<" "<<n<<endl;
		if(mex==n) break;
	}
	// cerr<<"[fuck] "<<endl;
	// cerr<<clock()<<endl;
	for(int i=0;i<n;i++) res.push_back(a[i]);
	return res;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

*/