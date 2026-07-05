//SN-0015 YangRuibin TYZ
#include <bits/stdc++.h>
using namespace std;
#define ch(x,i) ('0'+((x>>(i))&1))
const int N=205;
int type,T,n,k,f[N*N],g[N*N];
char s[N];
void print_ans(int len,int x)
{
	for(int i=0;i<len;i++)
		putchar(ch(x,i));
	puts("");
}
int check(int len,int now,bool debug=0)
{
	int ret=0;
	bool flag=0;
	for(int i=0;i<=len-n;i++)
	{
		bool flg=1;
		for(int j=1;j<=n;j++)
		{
			if(s[j]!=ch(now,i+j-1))
			{
				flg=0;break;
			}
		}
		if(flg)
		{
			flag=1;break;
		}
	}
	if(!flag)return -1;
	for(int l=0;l<len;l++)
	{
		int r;
		for(r=l;r<len;r++)
		{
			if(r-l+1<=n&&s[r-l+1]>ch(now,r))
			{
				ret+=len-r;
				if(debug)for(int j=r;j<len;j++)cerr<<"("<<l<<","<<j<<") ";
				break;
			}
			if(r-l+1>n||s[r-l+1]<ch(now,r))
			{
				break;
			}
			if(r-l+1!=n)
			{
				++ret;
				if(debug)cerr<<"("<<l<<","<<r<<") ";
			}
		}
	}
	if(debug)cerr<<"\n";
	return ret;	
}
void solve_1_3()
{
	for(int len=1;len<=15;len++)
	{
		for(int now=0;now<(1<<len);now++)
		{
			if(check(len,now)==k)
			{
//				check(len,now,1);
				print_ans(len,now);
				return;
			}
	
		}
	}
	puts("Impossible");
}
string print(int i)
{
	if(i==0)return "";
	string ret=print(i-g[i]);
	return ret+"1";
}
void solve_4_6()
{
	if(n*(n+1)/2-1>k)
	{
		puts("Impossible");
		return;
	}
	if(n*(n+1)/2-1==k)
	{
		print_ans(n,0);
		return;
	}
	memset(f,0x3f,sizeof(f));
	f[0]=0,g[0]=0;
	for(int i=1;i<=n*n;i++)
	{
		for(int j=1;j<=n*n;j++)
		{
			int w=j*(j-1)/2-max(0,j-n);
			if(w<=i&&f[i-w]+j+1<=f[i])
				f[i]=f[i-w]+j+1,g[i]=j;
		}
	}
	string ans,len;
	for(int len=n;len*(len+1)/2-1<=k;len++)
	{
		int nowk=k-(len*(len+1)/2-1);
		if(nowk==0)
		{
			print_ans(len,0);
			return;
		}
		if(f[k-nowk]==0x3f3f3f3f)continue;
		string now=print(k-nowk);
		
	}
	cout<<ans<<"\n";
}
void solve()
{
	scanf("%d%d%s",&n,&k,s+1);
	if(type>=1&&type<=3)solve_1_3();
	else solve_4_6();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&type,&T);
	while(T--)solve();
}

